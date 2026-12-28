/*
 * A pilot: the drawing of a fine picture with a graphics card, and its time with Vulkan and with D3D12
 * (docs/picture-pilots.md, "The graphics card").
 *
 *   gpu-bench CAPTURE --shaders FOLDER [--driver vulkan|direct3d12] [--scale N] [--step N] [--low-power] [--picture NAME]
 *
 * With --step 4, it takes each fourth picture of the file.
 *
 * CAPTURE is a file of "dragon-seeds --render-capture". FOLDER has fine.hlsl, and for Vulkan also fine.vert.spv and
 * fine.frag.spv (README.md has the commands). For each picture, the program draws the commands with the model of the
 * GPU (native/platform/gpu.c, all threads) and with the card, and compares the two. It writes a line for each picture.
 *
 * The time of the card is the time of many pictures, one after the other, divided by their number: SDL has no clock on
 * the card. "one_ms" is one picture alone, from the first command to the end on the card.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "gpu.h"
#include "hlsl.h"
#include "platform.h"
#include "renderer.h"
#include "workers.h"

#define REPEATS 60
#define CORNERS_MAX 0x80000
#define DRAWS_MAX 0x4000
#define SIDES_START (GPU_VRAM_WIDTH * GPU_VRAM_HEIGHT)
#define KEPT_START (SIDES_START + GPU_VRAM_HEIGHT * 2 * GPU_SIDE_MAX)
#define DATA_PIXELS (KEPT_START + GPU_KEPT_LINES * 2 * GPU_SIDE_MAX)

enum { IS_TEXTURED = 1, IS_RAW = 2, IS_TRANSPARENT = 4, IS_DITHERED = 8, ONLY_FULL = 16, ONLY_MIXED = 32, IS_COPY = 64 };

typedef struct {
    float x, y, color[3], uv[2];
    Uint32 paint[4];
} Corner;

typedef struct {
    int first, count, takesAway;
    SDL_Rect area;
} Draw;

static Corner *sCorners;
static int sCornerCount, sDrawCount, sScale = 9, sSides, sOther;
static Draw sDraws[DRAWS_MAX];
static Uint16 *sData;
static Uint32 *sWords;
static CaptureHeader sHeader;
static Uint32 sMode, sWindow, sStart, sEnd, sOffset, sMask;

void Renderer_Stop(const char *format, ...)
{
    (void)format;
    exit(1);
}

static void Check(bool ok, const char *work)
{
    if (!ok) {
        Platform_Stop("The program cannot %s: %s.", work, SDL_GetError());
    }
}

/* ---- From the commands to triangles ---- */

static int Signed11(Uint32 value)
{
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

static int Part(Uint32 half)
{
    return (int)((half >> 11 & 0x1F) ^ (half & 0x400 ? 0x1F : 0));
}

static int HasSides(void)
{
    return sSides != 0 && (sStart & 0x3FF) == 0 && (sEnd & 0x3FF) == GPU_PICTURE_WIDTH - 1;
}

/* The drawing area, in pixels of the PS1: left, top, and the ends after the last pixel. */
static void Area(int area[4])
{
    area[0] = (int)(sStart & 0x3FF) - (sSides != 0 && (sStart & GPU_AREA_LEFT) ? 1024 : 0);
    area[1] = (int)(sStart >> 10 & 0x1FF);
    area[2] = (int)(sEnd & 0x3FF) - (sSides != 0 && (sEnd & GPU_AREA_LEFT) ? 1024 : 0) + 1;
    area[3] = (int)(sEnd >> 10 & 0x1FF) + 1;
    if (HasSides()) {
        area[0] -= sSides;
        area[2] += sSides;
    }
}

/* The next COUNT corners. TAKES_AWAY is the second way to mix, which needs another state of the card. */
static Corner *Add(int count, int takesAway, int hasArea)
{
    Draw *draw = sDrawCount > 0 ? &sDraws[sDrawCount - 1] : NULL;
    int area[4] = { -sSides, sHeader.line, GPU_PICTURE_WIDTH + sSides, sHeader.line + GPU_PICTURE_HEIGHT };
    Corner *corners = &sCorners[sCornerCount];
    SDL_Rect rect;

    if (hasArea) {
        int own[4];

        Area(own);
        area[0] = SDL_max(area[0], own[0]);
        area[1] = SDL_max(area[1], own[1]);
        area[2] = SDL_min(area[2], own[2]);
        area[3] = SDL_min(area[3], own[3]);
    }
    rect.x = (area[0] + sSides) * sScale;
    rect.y = (area[1] - sHeader.line) * sScale;
    rect.w = SDL_max(area[2] - area[0], 0) * sScale;
    rect.h = SDL_max(area[3] - area[1], 0) * sScale;
    if (rect.w == 0 || rect.h == 0) {
        rect = (SDL_Rect){ 0, 0, 0, 0 };
    }
    if (draw == NULL || draw->takesAway != takesAway || memcmp(&draw->area, &rect, sizeof(rect)) != 0) {
        if (sDrawCount == DRAWS_MAX) {
            Platform_Stop("The picture has too many states.");
        }
        draw = &sDraws[sDrawCount++];
        draw->first = sCornerCount;
        draw->count = 0;
        draw->takesAway = takesAway;
        draw->area = rect;
    }
    if (sCornerCount + count > CORNERS_MAX) {
        Platform_Stop("The picture has too many corners.");
    }
    draw->count += count;
    sCornerCount += count;
    return corners;
}

/* A part with the second way to mix is drawn alone. With a texture, its texels that do not mix come first. */
static void AddTriangle(const Corner corner[3], int hasArea)
{
    Uint32 flags = corner[0].paint[3];
    int takesAway = (flags & IS_TRANSPARENT) && (corner[0].paint[0] >> 5 & 3) == 2 && !(flags & IS_COPY), pass, i;

    for (pass = takesAway && (flags & IS_TEXTURED) ? 0 : 1; pass < 2; pass++) {
        Corner *to = Add(3, takesAway && pass == 1, hasArea);

        for (i = 0; i < 3; i++) {
            to[i] = corner[i];
            to[i].paint[3] |= !takesAway ? 0 : pass == 0 ? ONLY_FULL : ONLY_MIXED;
        }
    }
}

/* A box in pixels of the fine picture. U and V go up by STEP for each of its pixels. */
static void AddBox(int left, int top, int width, int height, Corner corner, float step, int hasArea)
{
    Corner all[4];
    int i;

    for (i = 0; i < 4; i++) {
        int x = i & 1 ? width : 0, y = i & 2 ? height : 0;

        all[i] = corner;
        all[i].x = (float)(left + sSides * sScale + x);
        all[i].y = (float)(top - sHeader.line * sScale + y);
        all[i].uv[0] += (float)x * step;
        all[i].uv[1] += (float)y * step;
    }
    AddTriangle(all, hasArea);
    AddTriangle(&all[1], hasArea);
}

static void AddCopy(int left, int top, int width, int height, Uint32 first, Uint32 columns)
{
    Corner corner = { 0 };

    corner.paint[0] = first;
    corner.paint[1] = columns;
    corner.paint[3] = IS_COPY;
    AddBox(left * sScale, top * sScale, width * sScale, height * sScale, corner, 1.0f / (float)sScale, 0);
}

static void ReadColor(Uint32 word, float color[3])
{
    int i;

    for (i = 0; i < 3; i++) {
        color[i] = (float)(word >> i * 8 & 0xFF);
    }
}

static void Fill(const Uint32 *words)
{
    int x = (int)(words[1] & 0x3F0), y = (int)(words[1] >> 16 & 0x1FF);
    int width = (int)(((words[2] & 0x3FF) + 0xF) & ~0xFu), height = (int)(words[2] >> 16 & 0x1FF);
    int isFull = x == 0 && width == GPU_PICTURE_WIDTH;
    const GpuSettings *settings = &sHeader.settings;
    Corner corner = { 0 };

    width = SDL_min(width, GPU_PICTURE_WIDTH - x);
    if (width <= 0) {
        return;
    }
    ReadColor(words[0], corner.color);
    x -= isFull ? sSides : 0;
    width += isFull ? 2 * sSides : 0;
    AddBox(x * sScale, y * sScale, width * sScale, height * sScale, corner, 0, 0);
    if (isFull && sSides > 0 && settings->showsKept && settings->keptSides >= sSides) {
        Uint32 first = KEPT_START + (Uint32)(settings->keptSides - sSides);

        height = SDL_min(height, GPU_KEPT_LINES);
        AddCopy(-sSides, y, sSides, height, first, 2 * GPU_SIDE_MAX);
        AddCopy(GPU_PICTURE_WIDTH, y, sSides, height, first + (Uint32)sSides, 2 * GPU_SIDE_MAX);
    }
}

static void Rectangle(const Uint32 *words)
{
    static const int sizes[] = { 0, 1, 8, 16 };
    Uint32 command = words[0] >> 24;
    int hasTexture = (command & 4) != 0, size = sizes[command >> 3 & 3], area[4];
    int left = Signed11(words[1]) + Signed11(sOffset), top = Signed11(words[1] >> 16) + Signed11(sOffset >> 11);
    int fineLeft = left * sScale + (Part(words[1]) * sScale + 16) / 32;
    int fineTop = top * sScale + (Part(words[1] >> 16) * sScale + 16) / 32;
    int width = size, height = size;
    Corner corner = { 0 };

    if (size == 0) {
        width = (int)(words[hasTexture ? 3 : 2] & 0x3FF);
        height = (int)(words[hasTexture ? 3 : 2] >> 16 & 0x1FF);
    }
    Area(area);
    if (HasSides() && !hasTexture && left <= 0 && left + width >= GPU_PICTURE_WIDTH && top <= area[1] && top + height >= area[3]) {
        fineLeft = area[0] * sScale;
        width = area[2] - area[0];
    }
    ReadColor(words[0], corner.color);
    corner.paint[0] = sMode | 0xFF000000;
    corner.paint[1] = 0xFF000000;
    corner.paint[2] = sWindow;
    corner.paint[3] = (command & 2 ? IS_TRANSPARENT : 0);
    if (hasTexture) {
        corner.uv[0] = (float)(words[2] & 0xFF);
        corner.uv[1] = (float)(words[2] >> 8 & 0xFF);
        corner.paint[1] |= words[2] >> 16;
        corner.paint[3] |= IS_TEXTURED | (command & 1 ? IS_RAW : 0);
    }
    AddBox(fineLeft, fineTop, width * sScale, height * sScale, corner, 1.0f / (float)sScale, 1);
}

/* The model takes the values and the edges at the top left corner of a pixel, and the card takes them in its middle. */
static void Triangle(Corner a, Corner b, Corner c)
{
    Corner *all[3] = { &a, &b, &c }, out[3];
    double size = (double)(b.x - a.x) * (c.y - a.y) - (double)(c.x - a.x) * (b.y - a.y);
    Uint32 limits[2] = { 0xFF00, 0xFF00 };
    int i, k;

    for (i = 0; i < 3; i++) {
        const Corner *other = all[(i + 1) % 3];

        if (fabsf(all[i]->x - other->x) > 0x3FF * sScale || fabsf(all[i]->y - other->y) > 0x1FF * sScale) {
            return;
        }
    }
    if (size == 0) {
        return;
    }
    for (k = 0; k < 5; k++) {
        float *value[3];
        double ab, ac, moveX, moveY;

        for (i = 0; i < 3; i++) {
            value[i] = k < 3 ? &all[i]->color[k] : &all[i]->uv[k - 3];
        }
        ab = *value[1] - *value[0];
        ac = *value[2] - *value[0];
        moveX = (ab * (c.y - a.y) - ac * (b.y - a.y)) / size;
        moveY = (ac * (b.x - a.x) - ab * (c.x - a.x)) / size;
        if (k >= 3 && sScale > 1) {
            /* TexelLimits of gpu.c */
            int low = (int)SDL_min(SDL_min(*value[0], *value[1]), *value[2]), high = (int)SDL_max(SDL_max(*value[0], *value[1]), *value[2]);
            int isTurned = (moveX == 0 && moveY < 0) || (moveY == 0 && moveX < 0);

            limits[k - 3] = (Uint32)(low | (high > low && !isTurned ? high - 1 : high) << 8);
        }
        for (i = 0; i < 3; i++) {
            *value[i] += (float)(0.5 - (moveX + moveY) * (sScale - 1) / 2.0);
        }
    }
    for (i = 0; i < 3; i++) {
        out[i] = *all[i];
        out[i].x += 0.5f + (float)(sSides * sScale);
        out[i].y += 0.5f - (float)(sHeader.line * sScale);
        out[i].paint[0] |= limits[0] << 16;
        out[i].paint[1] |= limits[1] << 16;
    }
    AddTriangle(out, 1);
}

static void Polygon(const Uint32 *words)
{
    Uint32 command = words[0] >> 24, palette = 0, flags;
    int count = command & 8 ? 4 : 3, hasTexture = (command & 4) != 0, i;
    const Uint32 *word = &words[1];
    Corner corner[4];

    memset(corner, 0, sizeof(corner));
    for (i = 0; i < count; i++) {
        ReadColor(i > 0 && (command & 0x10) ? *word++ : words[0], corner[i].color);
        corner[i].x = (float)((Signed11(*word) + Signed11(sOffset)) * sScale + (Part(*word) * sScale + 16) / 32);
        corner[i].y = (float)((Signed11(*word >> 16) + Signed11(sOffset >> 11)) * sScale + (Part(*word >> 16) * sScale + 16) / 32);
        word++;
        if (hasTexture) {
            corner[i].uv[0] = (float)(*word & 0xFF);
            corner[i].uv[1] = (float)(*word >> 8 & 0xFF);
            palette = i == 0 ? *word >> 16 : palette;
            sMode = i == 1 ? (sMode & ~0x9FFu) | (*word >> 16 & 0x9FF) : sMode;
            word++;
        }
    }
    flags = (hasTexture ? IS_TEXTURED : 0) | (command & 1 ? IS_RAW : 0) | (command & 2 ? IS_TRANSPARENT : 0);
    flags |= (sMode & 0x200) != 0 && (hasTexture ? !(command & 1) : (command & 0x10) != 0) ? IS_DITHERED : 0;
    for (i = 0; i < count; i++) {
        corner[i].paint[0] = sMode;
        corner[i].paint[1] = palette;
        corner[i].paint[2] = sWindow;
        corner[i].paint[3] = flags;
    }
    if (count == 4) {
        Triangle(corner[1], corner[3], corner[2]);
    }
    Triangle(corner[0], corner[1], corner[2]);
}

static int Length(Uint32 command)
{
    int hasTexture = (command & 4) != 0;

    if (command >= 0x20 && command < 0x40) {
        int count = command & 8 ? 4 : 3;

        return 1 + count * (1 + hasTexture) + (command & 0x10 ? count - 1 : 0);
    }
    if (command >= 0x40 && command < 0x60) {
        return command & 0x10 ? 4 : 3;
    }
    if (command >= 0x60 && command < 0x80) {
        return 2 + hasTexture + ((command & 0x18) == 0);
    }
    return command == 0x80 ? 4 : command == 0x02 ? 3 : 1;
}

/* The result is 0 if the picture has a command that this pilot does not draw. */
static int MakeTriangles(void)
{
    const GpuSettings *settings = &sHeader.settings;
    Uint32 i, command;

    sCornerCount = sDrawCount = 0;
    sMode = settings->mode;
    sWindow = settings->textureWindow;
    sStart = settings->areaStart;
    sEnd = settings->areaEnd;
    sOffset = settings->offset;
    sMask = settings->mask;
    if (!sHeader.isBlack) {
        AddCopy(0, sHeader.line, GPU_PICTURE_WIDTH, GPU_PICTURE_HEIGHT, (Uint32)sHeader.line * GPU_VRAM_WIDTH, GPU_VRAM_WIDTH);
        if (sSides > 0) {
            Uint32 first = SIDES_START + (Uint32)sHeader.line * 2 * GPU_SIDE_MAX;

            AddCopy(-sSides, sHeader.line, sSides, GPU_PICTURE_HEIGHT, first, 2 * GPU_SIDE_MAX);
            AddCopy(GPU_PICTURE_WIDTH, sHeader.line, sSides, GPU_PICTURE_HEIGHT, first + (Uint32)sSides, 2 * GPU_SIDE_MAX);
        }
    }
    for (i = 0; i < sHeader.wordCount; i += (Uint32)Length(command)) {
        const Uint32 *words = &sWords[i];

        command = words[0] >> 24;
        switch (command >> 5) {
        case 1: Polygon(words); continue;
        case 2: sOther++; continue; /* a line: not in the pilot */
        case 3: Rectangle(words); continue;
        default: break;
        }
        switch (command) {
        case 0x00: case 0x01: break;
        case 0x02: Fill(words); break;
        case 0xE1: sMode = words[0] & 0x3FFF; break;
        case 0xE2: sWindow = words[0] & 0xFFFFF; break;
        case 0xE3: sStart = words[0] & 0xFFFFF; break;
        case 0xE4: sEnd = words[0] & 0xFFFFF; break;
        case 0xE5: sOffset = words[0] & 0x3FFFFF; break;
        case 0xE6: sMask = words[0] & 3; sOther += sMask != 0; break;
        case 0x80: /* the game ends each picture with copies of two pixels to their own place */
            if (words[1] != words[2]) {
                return 0;
            }
            break;
        default: return 0;
        }
    }
    return 1;
}

/* ---- The card ---- */

static SDL_GPUDevice *sDevice;
static SDL_GPUGraphicsPipeline *sPipelines[2];
static SDL_GPUTexture *sTarget;
static SDL_GPUBuffer *sCornerBuffer, *sDataBuffer;
static SDL_GPUTransferBuffer *sUpload, *sDownload;
static const char *sShaders;
static int sWidth, sHeight;

static void *ReadFile(const char *name, size_t *size)
{
    char path[1024];
    void *file;

    SDL_snprintf(path, sizeof(path), "%s/%s", sShaders, name);
    file = SDL_LoadFile(path, size);
    Check(file != NULL, "read a shader");
    return file;
}

static SDL_GPUShader *MakeShader(int isVertex)
{
    SDL_GPUShaderCreateInfo info;
    SDL_GPUShader *shader;
    size_t size;

    SDL_zero(info);
    info.entrypoint = "main";
    info.stage = isVertex ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
    info.num_uniform_buffers = 1;
    info.num_storage_buffers = isVertex ? 0 : 1;
    if (SDL_GetGPUShaderFormats(sDevice) & SDL_GPU_SHADERFORMAT_SPIRV) {
        info.format = SDL_GPU_SHADERFORMAT_SPIRV;
        info.code = ReadFile(isVertex ? "fine.vert.spv" : "fine.frag.spv", &size);
        info.code_size = size;
    } else {
#ifdef _WIN32
        void *source = ReadFile("fine.hlsl", &size);

        info.code = Hlsl_Compile(source, size, isVertex, &info.code_size);
        if (info.code == NULL) {
            Platform_Stop("The shader of D3D12 has an error.");
        }
        info.format = SDL_GPU_SHADERFORMAT_DXBC;
#endif
    }
    shader = SDL_CreateGPUShader(sDevice, &info);
    Check(shader != NULL, "make a shader");
    return shader;
}

static void MakePipelines(void)
{
    static const SDL_GPUVertexAttribute attributes[] = {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(Corner, x) },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(Corner, color) },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(Corner, uv) },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT4, offsetof(Corner, paint) },
    };
    SDL_GPUVertexBufferDescription buffer = { 0, sizeof(Corner), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
    SDL_GPUShader *vertex = MakeShader(1), *fragment = MakeShader(0);
    SDL_GPUColorTargetDescription target;
    SDL_GPUGraphicsPipelineCreateInfo info;
    int i;

    for (i = 0; i < 2; i++) {
        SDL_zero(target);
        target.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
        target.blend_state.enable_blend = true;
        target.blend_state.src_color_blendfactor = target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.dst_color_blendfactor = i ? SDL_GPU_BLENDFACTOR_ONE : SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
        target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
        target.blend_state.color_blend_op = i ? SDL_GPU_BLENDOP_REVERSE_SUBTRACT : SDL_GPU_BLENDOP_ADD;
        target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
        SDL_zero(info);
        info.vertex_shader = vertex;
        info.fragment_shader = fragment;
        info.vertex_input_state.vertex_buffer_descriptions = &buffer;
        info.vertex_input_state.num_vertex_buffers = 1;
        info.vertex_input_state.vertex_attributes = attributes;
        info.vertex_input_state.num_vertex_attributes = SDL_arraysize(attributes);
        info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        info.target_info.color_target_descriptions = &target;
        info.target_info.num_color_targets = 1;
        sPipelines[i] = SDL_CreateGPUGraphicsPipeline(sDevice, &info);
        Check(sPipelines[i] != NULL, "make the state of the card");
    }
}

static SDL_GPUBuffer *MakeBuffer(SDL_GPUBufferUsageFlags usage, size_t size)
{
    SDL_GPUBufferCreateInfo info = { usage, (Uint32)size, 0 };
    SDL_GPUBuffer *buffer = SDL_CreateGPUBuffer(sDevice, &info);

    Check(buffer != NULL, "make a buffer");
    return buffer;
}

static SDL_GPUTransferBuffer *MakeTransfer(SDL_GPUTransferBufferUsage usage, size_t size)
{
    SDL_GPUTransferBufferCreateInfo info = { usage, (Uint32)size, 0 };
    SDL_GPUTransferBuffer *buffer = SDL_CreateGPUTransferBuffer(sDevice, &info);

    Check(buffer != NULL, "make a buffer");
    return buffer;
}

static void OpenCard(const char *driver, int isLowPower)
{
    SDL_PropertiesID properties = SDL_CreateProperties();

    SDL_SetStringProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, driver);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXBC_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, false);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_PREFERLOWPOWER_BOOLEAN, isLowPower);
    sDevice = SDL_CreateGPUDeviceWithProperties(properties);
    Check(sDevice != NULL, "open the graphics card");
    MakePipelines();
    sCornerBuffer = MakeBuffer(SDL_GPU_BUFFERUSAGE_VERTEX, CORNERS_MAX * sizeof(Corner));
    sDataBuffer = MakeBuffer(SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, DATA_PIXELS * sizeof(Uint16));
    sUpload = MakeTransfer(SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, CORNERS_MAX * sizeof(Corner) + DATA_PIXELS * sizeof(Uint16));
}

static void MakeTarget(void)
{
    SDL_GPUTextureCreateInfo info;

    SDL_zero(info);
    info.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
    info.width = (Uint32)sWidth;
    info.height = (Uint32)sHeight;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    sTarget = SDL_CreateGPUTexture(sDevice, &info);
    Check(sTarget != NULL, "make the picture on the card");
    sDownload = MakeTransfer(SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, (size_t)sWidth * (size_t)sHeight * 4);
}

/* Send the data and the corners, and draw one picture. */
static void DrawOnCard(SDL_GPUCommandBuffer *commands)
{
    SDL_GPUTransferBufferLocation from = { sUpload, 0 };
    SDL_GPUBufferRegion to = { sDataBuffer, 0, DATA_PIXELS * sizeof(Uint16) };
    SDL_GPUBufferBinding corners = { sCornerBuffer, 0 };
    SDL_GPUColorTargetInfo target;
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
    SDL_GPURenderPass *pass;
    float size[4] = { (float)sWidth, (float)sHeight, 0, 0 };
    Uint32 scale[4] = { (Uint32)sScale, 0, 0, 0 };
    Uint8 *memory = SDL_MapGPUTransferBuffer(sDevice, sUpload, true);
    int i;

    Check(memory != NULL, "write to the card");
    memcpy(memory, sData, DATA_PIXELS * sizeof(Uint16));
    memcpy(memory + DATA_PIXELS * sizeof(Uint16), sCorners, (size_t)sCornerCount * sizeof(Corner));
    SDL_UnmapGPUTransferBuffer(sDevice, sUpload);
    SDL_UploadToGPUBuffer(copy, &from, &to, true);
    from.offset = to.size;
    to.buffer = sCornerBuffer;
    to.size = (Uint32)((size_t)sCornerCount * sizeof(Corner));
    SDL_UploadToGPUBuffer(copy, &from, &to, true);
    SDL_EndGPUCopyPass(copy);

    SDL_zero(target);
    target.texture = sTarget;
    target.load_op = SDL_GPU_LOADOP_CLEAR;
    target.store_op = SDL_GPU_STOREOP_STORE;
    target.clear_color.a = 1;
    SDL_PushGPUVertexUniformData(commands, 0, size, sizeof(size));
    SDL_PushGPUFragmentUniformData(commands, 0, scale, sizeof(scale));
    pass = SDL_BeginGPURenderPass(commands, &target, 1, NULL);
    for (i = 0; i < sDrawCount; i++) {
        if (sDraws[i].area.w == 0) {
            continue;
        }
        if (i == 0 || sDraws[i].takesAway != sDraws[i - 1].takesAway || sDraws[i - 1].area.w == 0) {
            SDL_BindGPUGraphicsPipeline(pass, sPipelines[sDraws[i].takesAway]);
            SDL_BindGPUVertexBuffers(pass, 0, &corners, 1);
            SDL_BindGPUFragmentStorageBuffers(pass, 0, &sDataBuffer, 1);
        }
        SDL_SetGPUScissor(pass, &sDraws[i].area);
        SDL_DrawGPUPrimitives(pass, (Uint32)sDraws[i].count, 1, (Uint32)sDraws[i].first, 0);
    }
    SDL_EndGPURenderPass(pass);
}

static double Milliseconds(Uint64 since)
{
    return (double)(SDL_GetTicksNS() - since) / 1e6;
}

/* Draw COUNT pictures, and wait for the last one. The result is the time of all. */
static double TimeCard(int count)
{
    Uint64 start = SDL_GetTicksNS();
    SDL_GPUFence *fences[2] = { NULL, NULL }; /* the card is at most two pictures behind, as in a game */
    int i;

    for (i = 0; i < count; i++) {
        SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(sDevice);

        Check(commands != NULL, "send commands to the card");
        if (fences[i & 1] != NULL) {
            SDL_WaitForGPUFences(sDevice, true, &fences[i & 1], 1);
            SDL_ReleaseGPUFence(sDevice, fences[i & 1]);
        }
        DrawOnCard(commands);
        fences[i & 1] = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
        Check(fences[i & 1] != NULL, "draw with the card");
    }
    for (i = 0; i < 2; i++) {
        if (fences[i] != NULL) {
            SDL_WaitForGPUFences(sDevice, true, &fences[i], 1);
            SDL_ReleaseGPUFence(sDevice, fences[i]);
        }
    }
    return Milliseconds(start);
}

/* The part of the pixels, in 100, with a color that is more than one step of the PS1 (of 32) from that of the model. */
static double Compare(const char *picture)
{
    SDL_GPUCommandBuffer *commands = SDL_AcquireGPUCommandBuffer(sDevice);
    SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
    SDL_GPUTextureRegion from;
    SDL_GPUTextureTransferInfo to = { sDownload, 0, (Uint32)sWidth, (Uint32)sHeight };
    SDL_GPUFence *fence;
    const Uint8 *pixels;
    size_t wrong = 0;
    int x, y, i;

    SDL_zero(from);
    from.texture = sTarget;
    from.w = (Uint32)sWidth;
    from.h = (Uint32)sHeight;
    from.d = 1;
    SDL_DownloadFromGPUTexture(copy, &from, &to);
    SDL_EndGPUCopyPass(copy);
    fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    SDL_WaitForGPUFences(sDevice, true, &fence, 1);
    SDL_ReleaseGPUFence(sDevice, fence);
    pixels = SDL_MapGPUTransferBuffer(sDevice, sDownload, false);
    Check(pixels != NULL, "read the picture from the card");
    for (y = 0; y < sHeight; y++) {
        const unsigned short *row = Gpu_FineRow(y) + (GPU_SIDE_MAX - sSides) * sScale;

        for (x = 0; x < sWidth; x++) {
            const Uint8 *pixel = &pixels[((size_t)y * (size_t)sWidth + (size_t)x) * 4];

            for (i = 0; i < 3; i++) {
                if (SDL_abs((pixel[i] >> 3) - (row[x] >> i * 5 & 0x1F)) > 1) {
                    wrong++;
                    break;
                }
            }
        }
    }
    if (picture != NULL) {
        SDL_Surface *surface = SDL_CreateSurfaceFrom(sWidth, sHeight, SDL_PIXELFORMAT_RGBX32, (void *)pixels, sWidth * 4);
        SDL_Surface *model = SDL_CreateSurface(sWidth, sHeight, SDL_PIXELFORMAT_XBGR1555);
        char path[1024];

        SDL_snprintf(path, sizeof(path), "%s-%u-card.bmp", picture, sHeader.number);
        SDL_SaveBMP(surface, path);
        for (y = 0; y < sHeight; y++) {
            memcpy((Uint8 *)model->pixels + y * model->pitch, Gpu_FineRow(y) + (GPU_SIDE_MAX - sSides) * sScale, (size_t)sWidth * 2);
        }
        SDL_snprintf(path, sizeof(path), "%s-%u-model.bmp", picture, sHeader.number);
        SDL_SaveBMP(model, path);
        SDL_DestroySurface(surface);
        SDL_DestroySurface(model);
    }
    SDL_UnmapGPUTransferBuffer(sDevice, sDownload);
    return (double)wrong * 100 / ((double)sWidth * sHeight);
}

/* ---- The model ---- */

static double TimeModel(void)
{
    double best = 1e9;
    int pass;
    Uint32 i;

    memcpy(gGpuVram, sData, sizeof(gGpuVram));
    memcpy(gGpuSides, &sData[SIDES_START], sizeof(gGpuSides));
    Gpu_SetFineScale(sScale);
    for (pass = 0; pass < 5; pass++) {
        Uint64 start;

        Gpu_SetKeptSides((unsigned short(*)[2 * GPU_SIDE_MAX])(void *)&sData[KEPT_START], sHeader.settings.keptSides);
        Gpu_SetSettings(&sHeader.settings);
        start = SDL_GetTicksNS();
        Gpu_StartFine(sHeader.line, 0, sHeader.isBlack ? GPU_FINE_BLACK : GPU_FINE_VRAM, sSides);
        for (i = 0; i < sHeader.wordCount; i++) {
            Gpu_Write(sWords[i]);
        }
        Gpu_EndFine();
        best = SDL_min(best, Milliseconds(start));
    }
    return best;
}

int main(int argc, char **argv)
{
    const char *driver = "vulkan", *picture = NULL, *capture = NULL;
    int isLowPower = 0, step = 1, count = 0, i;
    FILE *file;

    for (i = 1; i < argc; i++) {
        const char *next = i + 1 < argc ? argv[i + 1] : "";

        if (strcmp(argv[i], "--low-power") == 0) {
            isLowPower = 1;
        } else if (strcmp(argv[i], "--shaders") == 0) {
            sShaders = next, i++;
        } else if (strcmp(argv[i], "--driver") == 0) {
            driver = next, i++;
        } else if (strcmp(argv[i], "--picture") == 0) {
            picture = next, i++;
        } else if (strcmp(argv[i], "--step") == 0) {
            step = SDL_max(atoi(next), 1), i++;
        } else if (strcmp(argv[i], "--scale") == 0) {
            sScale = atoi(next), i++;
        } else {
            capture = argv[i];
        }
    }
    file = capture != NULL ? fopen(capture, "rb") : NULL;
    if (file == NULL || sShaders == NULL || sScale < 1 || sScale > GPU_SCALE_MAX) {
        fputs("gpu-bench CAPTURE --shaders FOLDER [--driver vulkan|direct3d12] [--scale N] [--step N]\n    [--low-power] [--picture NAME]\n", stderr);
        return 2;
    }
    SDL_SetMainReady();
    Check(SDL_Init(SDL_INIT_VIDEO), "start SDL");
    sCorners = malloc(CORNERS_MAX * sizeof(Corner));
    sData = malloc(DATA_PIXELS * sizeof(Uint16));
    sWords = malloc(CAPTURE_WORDS_MAX * sizeof(Uint32));
    Check(sCorners != NULL && sData != NULL && sWords != NULL, "get memory");
    OpenCard(driver, isLowPower);
    fprintf(stderr, "%s: %s\n", driver, SDL_GetStringProperty(SDL_GetGPUDeviceProperties(sDevice), SDL_PROP_GPU_DEVICE_NAME_STRING, "?"));
    Workers_Start();
    Gpu_SetRunner(Workers_Run);
    puts("record,scene,black,width,height,corners,draws,not_drawn,model_ms,make_ms,card_ms,one_ms,wrong_percent");
    while (fread(&sHeader, sizeof(sHeader), 1, file) == 1) {
        double model, make, card, one;
        Uint64 start;

        if (memcmp(sHeader.mark, CAPTURE_MARK, sizeof(sHeader.mark)) != 0 || sHeader.wordCount > CAPTURE_WORDS_MAX ||
            fread(sData, sizeof(Uint16), DATA_PIXELS, file) != DATA_PIXELS ||
            fread(sWords, sizeof(Uint32), sHeader.wordCount, file) != sHeader.wordCount) {
            Platform_Stop("The file is not a capture of this version.");
        }
        if (count++ % step != 0) {
            continue;
        }
        if (sTarget == NULL || sSides != sHeader.settings.sides) {
            sSides = sHeader.settings.sides;
            sWidth = (GPU_PICTURE_WIDTH + 2 * sSides) * sScale;
            sHeight = GPU_PICTURE_HEIGHT * sScale;
            SDL_ReleaseGPUTexture(sDevice, sTarget);
            SDL_ReleaseGPUTransferBuffer(sDevice, sDownload);
            MakeTarget();
        }
        sOther = 0;
        start = SDL_GetTicksNS();
        if (!MakeTriangles()) {
            fprintf(stderr, "The picture %u copies in the VRAM. The pilot does not draw it.\n", sHeader.number);
            continue;
        }
        make = Milliseconds(start);
        model = TimeModel();
        TimeCard(REPEATS / 2); /* the card goes to its full speed */
        card = TimeCard(REPEATS) / REPEATS;
        one = TimeCard(1);
        for (i = 0; i < 4; i++) {
            one = SDL_min(one, TimeCard(1));
        }
        printf("%u,%d,%d,%d,%d,%d,%d,%d,%.3f,%.3f,%.3f,%.3f,%.3f\n", sHeader.number, sHeader.isScene, sHeader.isBlack, sWidth, sHeight,
               sCornerCount, sDrawCount, sOther, model, make, card, one, Compare(picture));
        fflush(stdout);
    }
    return 0;
}
