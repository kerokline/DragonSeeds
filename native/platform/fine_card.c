/*
 * The fine pictures on the graphics card (fine_card.h).
 *
 * The drawer keeps the commands of a picture until its end. Then it makes a list of steps from them: triangles with their
 * state, new data, and mixed columns. After that, it sends all of it to the card in one go and waits for the card. So a
 * slow card makes the renderer late, and it does not stop the game.
 *
 * The target has the columns that the screen shows, with sScale pixels for each pixel of the PS1. It has no place for the
 * mask bit. If a picture tests that bit, a stencil holds it, and a part with a texture is drawn in two steps: the texels
 * with no mask bit, and the texels with it. The scenes of the game do not do this, so this path can be slow.
 */
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "fine_card.h"
#include "fine_shaders.h"
#include "renderer.h"

#define PICTURES_MAX 24
#define SIDES_START (GPU_VRAM_WIDTH * GPU_VRAM_HEIGHT)
#define KEPT_START (SIDES_START + GPU_VRAM_HEIGHT * 2 * GPU_SIDE_MAX)
#define DATA_PIXELS (KEPT_START + GPU_KEPT_LINES * 2 * GPU_SIDE_MAX)
#define DATA_BYTES (DATA_PIXELS * sizeof(Uint16))
#define KEPT_BUFFERS 2 /* the whole pictures. No picture starts from the buffer for a picture between two others */

/* The numbers are those of fine.hlsl. */
enum {
    IS_TEXTURED = 1,
    IS_RAW = 2,
    IS_TRANSPARENT = 4,
    IS_DITHERED = 8,
    ONLY_CLEAR = 16,
    ONLY_SET = 32,
    IS_COPY = 64,
    IS_LIMITED = 128
};

struct FineTexture {
    SDL_GPUTexture *texture;
    int width, height, scale;
    int users;
};

/* ---- The errors ---- */

static SDL_GPUDevice *sDevice;
static Graphics sGraphics;
static SDL_AtomicInt sHasFailed;
static SDL_Mutex *sLock; /* for sPictures */
static SDL_Mutex *sWork; /* the thread that has it draws a picture */
static bool sHasStopped;

bool FineCard_HasFailed(void)
{
    return SDL_GetAtomicInt(&sHasFailed) != 0;
}

void FineCard_Fail(const char *reason)
{
    if (sDevice != NULL && SDL_CompareAndSwapAtomicInt(&sHasFailed, 0, 1)) {
        fprintf(stderr, "The graphics card had an error: %s. The processor draws the pictures now.\n", reason);
    }
}

static bool Check(bool ok)
{
    if (!ok) {
        FineCard_Fail(SDL_GetError());
    }
    return ok;
}

static int IsReady(void)
{
    return sDevice != NULL && !FineCard_HasFailed();
}

/* ---- The pictures on the card ---- */

static FineTexture sPictures[PICTURES_MAX];

static SDL_GPUTexture *MakeTexture(int width, int height, SDL_GPUTextureFormat format, SDL_GPUTextureUsageFlags usage)
{
    SDL_GPUTextureCreateInfo info;

    SDL_zero(info);
    info.format = format;
    info.usage = usage;
    info.width = (Uint32)width;
    info.height = (Uint32)height;
    info.layer_count_or_depth = 1;
    info.num_levels = 1;
    return SDL_CreateGPUTexture(sDevice, &info);
}

/* A picture with no user, and now with one. Its pixels are old. Take one of the same size first, because a new one is slow. */
static FineTexture *NewPicture(int width, int height, int scale)
{
    FineTexture *found = NULL;
    int i;

    SDL_LockMutex(sLock);
    for (i = 0; i < PICTURES_MAX; i++) {
        FineTexture *picture = &sPictures[i];

        if (picture->users != 0) {
            continue;
        }
        if (picture->texture != NULL && picture->width == width && picture->height == height) {
            found = picture;
            break;
        }
        if (found == NULL) {
            found = picture;
        }
    }
    if (found == NULL) {
        SDL_UnlockMutex(sLock);
        SDL_SetError("the program has no free picture");
        Check(false);
        return NULL;
    }
    if (found->texture == NULL || found->width != width || found->height != height) {
        SDL_ReleaseGPUTexture(sDevice, found->texture);
        found->texture = MakeTexture(width, height, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
                                     SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER);
        found->width = width;
        found->height = height;
    }
    found->scale = scale;
    if (found->texture != NULL) {
        found->users = 1;
    } else {
        found = NULL;
    }
    SDL_UnlockMutex(sLock);
    Check(found != NULL);
    return found;
}

void FineCard_Keep(FineTexture *texture)
{
    SDL_LockMutex(sLock);
    texture->users++;
    SDL_UnlockMutex(sLock);
}

void FineCard_Release(FineTexture *texture)
{
    if (texture != NULL) {
        SDL_LockMutex(sLock);
        texture->users--;
        SDL_UnlockMutex(sLock);
    }
}

SDL_GPUTexture *FineCard_Texture(const FineTexture *texture)
{
    return texture->texture;
}

/* ---- Lists that grow ---- */

typedef struct {
    void *items;
    int count, room;
    size_t size; /* of one item */
} List;

/* The place of COUNT new items. A later call can move it. */
static void *Grow(List *list, int count)
{
    if (list->count + count > list->room) {
        list->room = (list->count + count) * 2;
        list->items = realloc(list->items, (size_t)list->room * list->size);
        if (list->items == NULL) {
            Renderer_Stop("There is not sufficient memory for the pictures of the graphics card.");
        }
    }
    list->count += count;
    return (char *)list->items + (size_t)(list->count - count) * list->size;
}

/* ---- The commands of a picture ---- */

typedef struct {
    int isMix;
    int version;           /* of the data */
    int first, count;      /* the words */
    GpuSettings settings;  /* at the first word */
    int x, y, height, from; /* Gpu_MixColumn */
    float part;
} Item;

static GpuFineStart sStart;
static List sItems = { NULL, 0, 0, sizeof(Item) };
static List sWords = { NULL, 0, 0, sizeof(unsigned int) };
/* The data before each change of the VRAM. The number after the last one is the data of now. */
static List sVersions = { NULL, 0, 0, DATA_BYTES };
static int sVersion;
static int sIsVersionUsed;
static FineTexture *sBuffers[KEPT_BUFFERS];

static void CopyData(void *to)
{
    Uint16 *pixels = to;

    memcpy(pixels, sStart.vram, SIDES_START * sizeof(Uint16));
    memcpy(&pixels[SIDES_START], sStart.sides, (KEPT_START - SIDES_START) * sizeof(Uint16));
    memcpy(&pixels[KEPT_START], sStart.kept, (DATA_PIXELS - KEPT_START) * sizeof(Uint16));
}

static void StartPicture(const GpuFineStart *start)
{
    sStart = *start;
    sItems.count = 0;
    sWords.count = 0;
    sVersions.count = 0;
    sVersion = 0;
    sIsVersionUsed = start->from != GPU_FINE_BLACK;
}

static void KeepWords(const unsigned int *words, int count, const GpuSettings *settings)
{
    Item *item = Grow(&sItems, 1);

    memset(item, 0, sizeof(*item));
    item->version = sVersion;
    item->first = sWords.count;
    item->count = count;
    item->settings = *settings;
    memcpy(Grow(&sWords, count), words, (size_t)count * sizeof(*words));
    sIsVersionUsed = 1;
}

static void KeepVersion(void)
{
    if (sIsVersionUsed) {
        CopyData(Grow(&sVersions, 1));
        sVersion++;
        sIsVersionUsed = 0;
    }
}

static void KeepMix(int x, int y, int height, int from, double part)
{
    Item *item = Grow(&sItems, 1);

    memset(item, 0, sizeof(*item));
    item->isMix = 1;
    item->version = sVersion;
    item->x = x;
    item->y = y;
    item->height = height;
    item->from = from;
    item->part = (float)part;
}

/* ---- From the commands to triangles ---- */

typedef struct {
    float x, y, color[3], uv[2];
    Uint32 paint[4];
} Corner;

/* How a step uses the mask bit in the stencil. The last two test the bit, and they write the new one. */
enum { MASK_WRITE, MASK_TEST_AND_SET, MASK_TEST_AND_CLEAR, MASK_COUNT };

typedef enum { STEP_DRAW, STEP_DATA, STEP_OLD_PICTURE, STEP_MIX } StepKind;
typedef struct {
    StepKind kind;
    int first, count;     /* the corners */
    int takesAway;        /* the second way to mix, which needs another state of the card */
    int mask, bit;
    SDL_Rect area;        /* of a draw, and the place of a mixed column */
    int version;
    int from;             /* the column to mix with, in pixels of the target */
    float part;
} Step;

static List sCorners = { NULL, 0, 0, sizeof(Corner) };
static List sSteps = { NULL, 0, 0, sizeof(Step) };
static GpuSettings sNow; /* the settings at the present command */
static int sScale, sColumns, sSides; /* the sides are not wider than the columns that the screen shows */
static int sHasMask;    /* a command of this picture tests the mask bit */
static FineTexture *sOld; /* the picture that this one starts from, or null */

static int Signed11(Uint32 value)
{
    return (int)((value & 0x7FF) ^ 0x400) - 0x400;
}

/* A number of a place with its part (Gpu_FinePlace), in pixels of the fine picture. */
static int FinePlace(Uint32 half, Uint32 offset)
{
    int part = (int)((half >> 11 & 0x1F) ^ (half & 0x400 ? 0x1F : 0));

    return (Signed11(half) + Signed11(offset)) * sScale + (part * sScale + 16) / 32;
}

static int HasSides(void)
{
    return sNow.sides != 0 && (sNow.areaStart & 0x3FF) == 0 && (sNow.areaEnd & 0x3FF) == GPU_PICTURE_WIDTH - 1;
}

static int AreaColumn(Uint32 word)
{
    return (int)(word & 0x3FF) - (sNow.sides != 0 && (word & GPU_AREA_LEFT) ? 1024 : 0);
}

/* A box in pixels of the PS1. The right and the bottom are after the last pixel. */
typedef struct {
    int left, top, right, bottom;
} Box;

static Box DrawingArea(void)
{
    Box box = { AreaColumn(sNow.areaStart), (int)(sNow.areaStart >> 10 & 0x1FF), AreaColumn(sNow.areaEnd) + 1,
                (int)(sNow.areaEnd >> 10 & 0x1FF) + 1 };

    if (HasSides()) {
        box.left -= sNow.sides;
        box.right += sNow.sides;
    }
    return box;
}

/* The part of BOX in the picture, in pixels of the target. */
static SDL_Rect TargetRect(Box box)
{
    SDL_Rect rect;

    box.left = SDL_max(box.left, -sSides);
    box.right = SDL_min(box.right, GPU_PICTURE_WIDTH + sSides);
    box.top = SDL_max(box.top, sStart.line);
    box.bottom = SDL_min(box.bottom, sStart.line + GPU_PICTURE_HEIGHT);
    if (box.left >= box.right || box.top >= box.bottom) {
        return (SDL_Rect){ 0, 0, 0, 0 };
    }
    rect.x = (box.left + sColumns) * sScale;
    rect.y = (box.top - sStart.line) * sScale;
    rect.w = (box.right - box.left) * sScale;
    rect.h = (box.bottom - box.top) * sScale;
    return rect;
}

static Step *AddStep(StepKind kind)
{
    Step *step = Grow(&sSteps, 1);

    memset(step, 0, sizeof(*step));
    step->kind = kind;
    return step;
}

/* A step for three corners. If the state is that of the last step, that step gets them. */
static void AddCorners(const Corner corner[3], Uint32 flags, int takesAway, int mask, int bit, const SDL_Rect *area)
{
    Step *step = sSteps.count > 0 ? (Step *)sSteps.items + sSteps.count - 1 : NULL;
    Corner *to;
    int i;

    if (step == NULL || step->kind != STEP_DRAW || step->takesAway != takesAway || step->mask != mask || step->bit != bit ||
        !SDL_RectsEqual(&step->area, area)) {
        step = AddStep(STEP_DRAW);
        step->first = sCorners.count;
        step->takesAway = takesAway;
        step->mask = mask;
        step->bit = bit;
        step->area = *area;
    }
    step->count += 3;
    to = Grow(&sCorners, 3);
    for (i = 0; i < 3; i++) {
        to[i] = corner[i];
        to[i].paint[3] |= flags;
    }
}

/* A fill and a copy have no area, and they do not use the settings of the mask bit. */
static void AddTriangle(const Corner corner[3], int hasSettings)
{
    static const Box all = { -GPU_SIDE_MAX, 0, GPU_PICTURE_WIDTH + GPU_SIDE_MAX, GPU_VRAM_HEIGHT };
    const Uint32 flags = corner[0].paint[3];
    SDL_Rect area = TargetRect(hasSettings ? DrawingArea() : all);
    int takesAway = (flags & IS_TRANSPARENT) && (corner[0].paint[0] >> 5 & 3) == 2;
    int sets = hasSettings && (sNow.mask & 1), tests = hasSettings && (sNow.mask & 2);
    int isTwo = (flags & (IS_TEXTURED | IS_COPY)) && (takesAway || (sHasMask && !sets)), pass;

    if (area.w == 0) {
        return;
    }
    if (!isTwo) {
        AddCorners(corner, 0, takesAway, !tests ? MASK_WRITE : sets ? MASK_TEST_AND_SET : MASK_TEST_AND_CLEAR, sets, &area);
        return;
    }
    /* First the texels with no mask bit. They do not mix, and they leave the bit 0. */
    for (pass = 0; pass < 2; pass++) {
        int bit = pass || sets;

        AddCorners(corner, pass ? ONLY_SET : ONLY_CLEAR, pass && takesAway,
                   !tests ? MASK_WRITE : bit ? MASK_TEST_AND_SET : MASK_TEST_AND_CLEAR, bit, &area);
    }
}

/* A box in pixels of the fine picture, with its line 0 at the line 0 of the VRAM. U and V go up by STEP for each pixel. */
static void AddBox(int left, int top, int width, int height, Corner corner, float step, int hasSettings)
{
    Corner all[4];
    int i;

    for (i = 0; i < 4; i++) {
        int x = i & 1 ? width : 0, y = i & 2 ? height : 0;

        all[i] = corner;
        all[i].x = (float)(left + sColumns * sScale + x);
        all[i].y = (float)(top - sStart.line * sScale + y);
        all[i].uv[0] += (float)x * step;
        all[i].uv[1] += (float)y * step;
    }
    AddTriangle(all, hasSettings);
    AddTriangle(&all[1], hasSettings);
}

/* Pixels of the data: FIRST is the first one, and a line of the data has COLUMNS. */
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

/* Fill of gpu.c */
static void Fill(const Uint32 *words)
{
    int x = (int)(words[1] & 0x3F0), y = (int)(words[1] >> 16 & 0x1FF);
    int width = (int)(((words[2] & 0x3FF) + 0xF) & ~0xFu), height = (int)(words[2] >> 16 & 0x1FF);
    int isFull = x == 0 && width == GPU_PICTURE_WIDTH, sides = sNow.sides;
    Corner corner = { 0 };

    width = SDL_min(width, GPU_PICTURE_WIDTH - x);
    if (width <= 0 || height == 0) {
        return;
    }
    ReadColor(words[0], corner.color);
    x -= isFull ? sides : 0;
    width += isFull ? 2 * sides : 0;
    AddBox(x * sScale, y * sScale, width * sScale, height * sScale, corner, 0, 0);
    if (isFull && sides > 0 && sNow.showsKept && sNow.keptSides >= sides) {
        Uint32 first = KEPT_START + (Uint32)(sNow.keptSides - sides);

        height = SDL_min(height, GPU_KEPT_LINES);
        AddCopy(-sides, y, sides, height, first, 2 * GPU_SIDE_MAX);
        AddCopy(GPU_PICTURE_WIDTH, y, sides, height, first + (Uint32)sides, 2 * GPU_SIDE_MAX);
    }
}

/* Rectangle and FineRectangle of gpu.c */
static void Rectangle(const Uint32 *words)
{
    static const int sizes[] = { 0, 1, 8, 16 };
    Uint32 command = words[0] >> 24;
    int hasTexture = (command & 4) != 0, size = sizes[command >> 3 & 3];
    int left = Signed11(words[1]) + Signed11(sNow.offset), top = Signed11(words[1] >> 16) + Signed11(sNow.offset >> 11);
    int fineLeft = FinePlace(words[1], sNow.offset), fineTop = FinePlace(words[1] >> 16, sNow.offset >> 11);
    int width = size, height = size;
    Box area = DrawingArea();
    Corner corner = { 0 };

    if (hasTexture && (sNow.mode & 0x3000)) {
        Renderer_Stop("The game drew a sprite that is reversed by the GPU. The native build does not have this.");
    }
    if (size == 0) {
        width = (int)(words[hasTexture ? 3 : 2] & 0x3FF);
        height = (int)(words[hasTexture ? 3 : 2] >> 16 & 0x1FF);
    }
    if (HasSides() && !hasTexture && left <= 0 && left + width >= GPU_PICTURE_WIDTH && top <= area.top &&
        top + height >= area.bottom) {
        fineLeft = area.left * sScale;
        width = area.right - area.left;
    }
    if (width == 0 || height == 0) {
        return;
    }
    ReadColor(words[0], corner.color);
    corner.paint[0] = sNow.mode;
    corner.paint[2] = sNow.textureWindow;
    corner.paint[3] = command & 2 ? IS_TRANSPARENT : 0;
    if (hasTexture) {
        corner.uv[0] = (float)(words[2] & 0xFF);
        corner.uv[1] = (float)(words[2] >> 8 & 0xFF);
        corner.paint[1] = words[2] >> 16;
        corner.paint[3] |= IS_TEXTURED | (command & 1 ? IS_RAW : 0);
    }
    AddBox(fineLeft, fineTop, width * sScale, height * sScale, corner, hasTexture ? 1.0f / (float)sScale : 0, 1);
}

/*
 * FineTriangle of gpu.c. The CPU takes the edges at the top left corner of a pixel, and the card takes them in its
 * middle. So the corners move by half a pixel. The values are those of the CPU in the middle of a pixel of the PS1.
 */
static void Triangle(Corner a, Corner b, Corner c)
{
    Corner *all[3] = { &a, &b, &c }, out[3];
    double size = (double)(b.x - a.x) * (c.y - a.y) - (double)(c.x - a.x) * (b.y - a.y);
    Uint32 limits[2];
    int i, k;

    for (i = 0; i < 3; i++) {
        const Corner *other = all[(i + 1) % 3];

        if (fabsf(all[i]->x - other->x) > (float)(0x3FF * sScale) || fabsf(all[i]->y - other->y) > (float)(0x1FF * sScale)) {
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
        if (k >= 3) { /* TexelLimits of gpu.c */
            int low = (int)SDL_min(SDL_min(*value[0], *value[1]), *value[2]);
            int high = (int)SDL_max(SDL_max(*value[0], *value[1]), *value[2]);
            int isTurned = (moveX == 0 && moveY < 0) || (moveY == 0 && moveX < 0);

            limits[k - 3] = (Uint32)(low | (high > low && !isTurned ? high - 1 : high) << 8);
        }
        for (i = 0; i < 3; i++) {
            *value[i] += (float)(0.5 - (moveX + moveY) * (sScale - 1) / 2.0);
        }
    }
    for (i = 0; i < 3; i++) {
        out[i] = *all[i];
        out[i].x += 0.5f + (float)(sColumns * sScale);
        out[i].y += 0.5f - (float)(sStart.line * sScale);
        out[i].paint[0] |= limits[0] << 16;
        out[i].paint[1] |= limits[1] << 16;
        out[i].paint[3] |= IS_LIMITED;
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
        corner[i].x = (float)FinePlace(*word & 0xFFFF, sNow.offset);
        corner[i].y = (float)FinePlace(*word >> 16, sNow.offset >> 11);
        word++;
        if (hasTexture) {
            corner[i].uv[0] = (float)(*word & 0xFF);
            corner[i].uv[1] = (float)(*word >> 8 & 0xFF);
            palette = i == 0 ? *word >> 16 : palette;
            sNow.mode = i == 1 ? (sNow.mode & ~0x9FFu) | (*word >> 16 & 0x9FF) : sNow.mode;
            word++;
        }
    }
    flags = (hasTexture ? IS_TEXTURED : 0) | (command & 1 ? IS_RAW : 0) | (command & 2 ? IS_TRANSPARENT : 0);
    flags |= (sNow.mode & 0x200) && (hasTexture ? !(command & 1) : (command & 0x10) != 0) ? IS_DITHERED : 0;
    for (i = 0; i < count; i++) {
        corner[i].paint[0] = sNow.mode;
        corner[i].paint[1] = palette;
        corner[i].paint[2] = sNow.textureWindow;
        corner[i].paint[3] = flags;
    }
    if (count == 4) {
        Triangle(corner[1], corner[3], corner[2]);
    }
    Triangle(corner[0], corner[1], corner[2]);
}

/* A / B, to the next number up. B is more than 0. */
static int DivideUp(int a, int b)
{
    return a >= 0 ? (a + b - 1) / b : -(-a / b);
}

/* Line of gpu.c: its pixels are as large as on the PS1, and each one has its own color. */
static void Line(const Uint32 *words)
{
    Uint32 command = words[0] >> 24;
    int isShaded = (command & 0x10) != 0, width, height, down, isHigh, steps, i, k;
    int place[2][2], color[2][3], first;
    Corner corner = { 0 };

    for (i = 0; i < 2; i++) {
        Uint32 word = words[i == 0 ? 1 : isShaded ? 3 : 2], own = words[i == 1 && isShaded ? 2 : 0];

        place[i][0] = Signed11(word) + Signed11(sNow.offset);
        place[i][1] = Signed11(word >> 16) + Signed11(sNow.offset >> 11);
        for (k = 0; k < 3; k++) {
            color[i][k] = (int)(own >> k * 8 & 0xFF);
        }
    }
    if (abs(place[0][0] - place[1][0]) > 0x3FF || abs(place[0][1] - place[1][1]) > 0x1FF) {
        return;
    }
    first = place[1][0] < place[0][0] || (place[1][0] == place[0][0] && place[1][1] < place[0][1]);
    width = place[!first][0] - place[first][0];
    down = place[!first][1] < place[first][1] ? -1 : 1;
    height = (place[!first][1] - place[first][1]) * down;
    isHigh = height > width;
    steps = isHigh ? height : width;
    corner.paint[0] = sNow.mode;
    corner.paint[3] = (command & 2 ? IS_TRANSPARENT : 0) | (sNow.mode & 0x200 ? IS_DITHERED : 0);
    for (k = 0; k <= steps; k++) {
        int side = steps == 0 ? 0
                   : isHigh   ? DivideUp(2 * k * width - height, 2 * height)
                              : DivideUp((2 * k + 1) * height - width, 2 * width);
        int x = place[first][0] + (isHigh ? side : k), y = place[first][1] + (isHigh ? k : side) * down;

        for (i = 0; i < 3; i++) {
            int change = (color[!first][i] - color[first][i]) * 0x10000;

            corner.color[i] = (float)(steps == 0 ? color[first][i]
                                                 : (color[first][i] * 0x10000 + (int)((long long)change * k / steps)) >> 16);
        }
        AddBox(x * sScale, y * sScale, sScale, sScale, corner, 0, 1);
    }
}

static int CommandLength(Uint32 command)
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
    return command == 0x02 ? 3 : 1;
}

/* gpu.c sends only commands that it knows, and it does the copies itself. */
static void AddWords(const Uint32 *words, int count)
{
    int i;

    for (i = 0; i < count; i += CommandLength(words[i] >> 24)) {
        const Uint32 *command = &words[i], value = command[0] & 0xFFFFFF;

        switch (command[0] >> 29) {
        case 1: Polygon(command); continue;
        case 2: Line(command); continue;
        case 3: Rectangle(command); continue;
        default: break;
        }
        switch (command[0] >> 24) {
        case 0x02: Fill(command); break;
        case 0xE1: sNow.mode = value & 0x3FFF; break;
        case 0xE2: sNow.textureWindow = value & 0xFFFFF; break;
        case 0xE3: sNow.areaStart = value & 0xFFFFF; break;
        case 0xE4: sNow.areaEnd = value & 0xFFFFF; break;
        case 0xE5: sNow.offset = value & 0x3FFFFF; break;
        case 0xE6: sNow.mask = value & 3; break;
        default: break;
        }
        sHasMask |= (sNow.mask & 2) != 0;
    }
}

/* The pixels of the game, with large pixels. */
static void AddVram(void)
{
    AddCopy(0, sStart.line, GPU_PICTURE_WIDTH, GPU_PICTURE_HEIGHT, (Uint32)sStart.line * GPU_VRAM_WIDTH, GPU_VRAM_WIDTH);
    if (sNow.sides > 0) {
        Uint32 first = SIDES_START + (Uint32)sStart.line * 2 * GPU_SIDE_MAX;

        AddCopy(-sNow.sides, sStart.line, sNow.sides, GPU_PICTURE_HEIGHT, first, 2 * GPU_SIDE_MAX);
        AddCopy(GPU_PICTURE_WIDTH, sStart.line, sNow.sides, GPU_PICTURE_HEIGHT, first + (Uint32)sNow.sides, 2 * GPU_SIDE_MAX);
    }
}

static void AddMix(const Item *item)
{
    Box to = { item->x, item->y, item->x + 1, item->y + item->height };
    Box from = { item->from, item->y, item->from + 1, item->y + item->height };
    SDL_Rect place = TargetRect(to), source = TargetRect(from);
    Step *step;

    if (place.w != 0 && source.w != 0) {
        step = AddStep(STEP_MIX);
        step->area = place;
        step->from = source.x;
        step->part = item->part;
    }
}

static void MakeSteps(void)
{
    const Item *items = sItems.items;
    int version = -1, i;

    sCorners.count = 0;
    sSteps.count = 0;
    for (i = 0; i < sItems.count; i++) {
        if (!items[i].isMix) {
            sNow = items[i].settings; /* also for the start */
            break;
        }
    }
    sHasMask |= i < sItems.count && (sNow.mask & 2) != 0;
    sSides = SDL_min(sNow.sides, sColumns);
    if (sStart.from != GPU_FINE_BLACK && (sOld == NULL || sHasMask)) {
        AddStep(STEP_DATA)->version = version = 0;
        AddVram(); /* with an old picture, this is only for the mask bits */
    }
    if (sOld != NULL) {
        AddStep(STEP_OLD_PICTURE);
    }
    for (i = 0; i < sItems.count; i++) {
        if (items[i].isMix) {
            AddMix(&items[i]);
            continue;
        }
        if (items[i].version != version) {
            version = items[i].version;
            AddStep(STEP_DATA)->version = version;
        }
        sNow = items[i].settings;
        AddWords((const Uint32 *)sWords.items + items[i].first, items[i].count);
    }
}

/* ---- The card ---- */

static struct {
    SDL_GPUShader *vertex, *fragment, *screen, *shrink, *mix;
    SDL_GPUGraphicsPipeline *draw[2];                  /* add, and take away */
    SDL_GPUGraphicsPipeline *drawMask[2][MASK_COUNT];  /* the same with a stencil. The first use makes them */
    SDL_GPUGraphicsPipeline *shrinkDown, *mixColumn;
    SDL_GPUSampler *sampler;
    SDL_GPUBuffer *data, *corners;
    SDL_GPUTransferBuffer *dataUpload, *cornersUpload;
    int cornerRoom;
    SDL_GPUTexture *stencil, *column; /* the stencil, and a copy of the column to mix with */
    int stencilWidth, stencilHeight, columnWidth, columnHeight;
} sCard;

#define STENCIL_FORMAT SDL_GPU_TEXTUREFORMAT_D32_FLOAT_S8_UINT /* each computer has this one or the one below */
#define OTHER_STENCIL_FORMAT SDL_GPU_TEXTUREFORMAT_D24_UNORM_S8_UINT

static SDL_GPUTextureFormat StencilFormat(void)
{
    return SDL_GPUTextureSupportsFormat(sDevice, STENCIL_FORMAT, SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)
               ? STENCIL_FORMAT : OTHER_STENCIL_FORMAT;
}

#define MAKE_SHADER(name, isVertex, samplers, storage, uniforms) \
    MakeShader(s##name##Spirv, sizeof(s##name##Spirv), s##name##Dxil, sizeof(s##name##Dxil), isVertex, samplers, storage, uniforms)

static SDL_GPUShader *MakeShader(const Uint32 *spirv, size_t spirvSize, const Uint32 *dxil, size_t dxilSize, int isVertex,
                                 Uint32 samplers, Uint32 storage, Uint32 uniforms)
{
    bool isSpirv = (SDL_GetGPUShaderFormats(sDevice) & SDL_GPU_SHADERFORMAT_SPIRV) != 0;
    SDL_GPUShaderCreateInfo info;

    SDL_zero(info);
    info.code = (const Uint8 *)(isSpirv ? spirv : dxil);
    info.code_size = isSpirv ? spirvSize : dxilSize;
    info.format = isSpirv ? SDL_GPU_SHADERFORMAT_SPIRV : SDL_GPU_SHADERFORMAT_DXIL;
    info.entrypoint = "main";
    info.stage = isVertex ? SDL_GPU_SHADERSTAGE_VERTEX : SDL_GPU_SHADERSTAGE_FRAGMENT;
    info.num_samplers = samplers;
    info.num_storage_buffers = storage;
    info.num_uniform_buffers = uniforms;
    return SDL_CreateGPUShader(sDevice, &info);
}

/* The color of the shader + the old color * (1 - alpha), or the old color - the color of the shader. */
static SDL_GPUColorTargetDescription Mixing(int takesAway)
{
    SDL_GPUColorTargetDescription target;

    SDL_zero(target);
    target.format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
    target.blend_state.enable_blend = true;
    target.blend_state.src_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    target.blend_state.src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    target.blend_state.dst_color_blendfactor = takesAway ? SDL_GPU_BLENDFACTOR_ONE : SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA;
    target.blend_state.dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE;
    target.blend_state.color_blend_op = takesAway ? SDL_GPU_BLENDOP_REVERSE_SUBTRACT : SDL_GPU_BLENDOP_ADD;
    target.blend_state.alpha_blend_op = SDL_GPU_BLENDOP_ADD;
    return target;
}

/* MASK is -1 for a picture with no stencil. */
static SDL_GPUGraphicsPipeline *MakeDrawPipeline(int takesAway, int mask)
{
    static const SDL_GPUVertexAttribute attributes[] = {
        { 0, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(Corner, x) },
        { 1, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3, offsetof(Corner, color) },
        { 2, 0, SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, offsetof(Corner, uv) },
        { 3, 0, SDL_GPU_VERTEXELEMENTFORMAT_UINT4, offsetof(Corner, paint) },
    };
    /* The test: the reference is the new bit, and the old bit must be 0. */
    static const SDL_GPUCompareOp tests[MASK_COUNT] = { SDL_GPU_COMPAREOP_ALWAYS, SDL_GPU_COMPAREOP_NOT_EQUAL,
                                                        SDL_GPU_COMPAREOP_EQUAL };
    SDL_GPUVertexBufferDescription buffer = { 0, sizeof(Corner), SDL_GPU_VERTEXINPUTRATE_VERTEX, 0 };
    SDL_GPUColorTargetDescription target = Mixing(takesAway);
    SDL_GPUGraphicsPipelineCreateInfo info;

    SDL_zero(info);
    info.vertex_shader = sCard.vertex;
    info.fragment_shader = sCard.fragment;
    info.vertex_input_state.vertex_buffer_descriptions = &buffer;
    info.vertex_input_state.num_vertex_buffers = 1;
    info.vertex_input_state.vertex_attributes = attributes;
    info.vertex_input_state.num_vertex_attributes = SDL_arraysize(attributes);
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.enable_depth_clip = true; /* without the feature DEPTH_CLAMPING, SDL has no other value */
    info.target_info.color_target_descriptions = &target;
    info.target_info.num_color_targets = 1;
    if (mask >= 0) {
        SDL_GPUStencilOpState *front = &info.depth_stencil_state.front_stencil_state;

        front->compare_op = tests[mask];
        front->pass_op = SDL_GPU_STENCILOP_REPLACE;
        front->fail_op = front->depth_fail_op = SDL_GPU_STENCILOP_KEEP;
        info.depth_stencil_state.back_stencil_state = *front;
        info.depth_stencil_state.enable_stencil_test = true;
        info.depth_stencil_state.compare_mask = 1;
        info.depth_stencil_state.write_mask = 1;
        info.target_info.has_depth_stencil_target = true;
        info.target_info.depth_stencil_format = StencilFormat();
    }
    return SDL_CreateGPUGraphicsPipeline(sDevice, &info);
}

static SDL_GPUGraphicsPipeline *MakeScreenPipeline(SDL_GPUShader *fragment)
{
    SDL_GPUColorTargetDescription target = Mixing(0);
    SDL_GPUGraphicsPipelineCreateInfo info;

    SDL_zero(info);
    info.vertex_shader = sCard.screen;
    info.fragment_shader = fragment;
    info.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
    info.rasterizer_state.enable_depth_clip = true; /* without the feature DEPTH_CLAMPING, SDL has no other value */
    info.target_info.color_target_descriptions = &target;
    info.target_info.num_color_targets = 1;
    return SDL_CreateGPUGraphicsPipeline(sDevice, &info);
}

static SDL_GPUBuffer *MakeBuffer(SDL_GPUBufferUsageFlags usage, size_t size)
{
    SDL_GPUBufferCreateInfo info = { usage, (Uint32)size, 0 };

    return SDL_CreateGPUBuffer(sDevice, &info);
}

static SDL_GPUTransferBuffer *MakeTransfer(SDL_GPUTransferBufferUsage usage, size_t size)
{
    SDL_GPUTransferBufferCreateInfo info = { usage, (Uint32)size, 0 };

    return SDL_CreateGPUTransferBuffer(sDevice, &info);
}

static bool MakeParts(void)
{
    SDL_GPUSamplerCreateInfo sampler;

    SDL_zero(sampler);
    sCard.sampler = SDL_CreateGPUSampler(sDevice, &sampler);
    sCard.vertex = MAKE_SHADER(FineVertex, 1, 0, 0, 1);
    sCard.fragment = MAKE_SHADER(FineFragment, 0, 0, 1, 1);
    sCard.screen = MAKE_SHADER(ScreenVertex, 1, 0, 0, 0);
    sCard.shrink = MAKE_SHADER(ShrinkFragment, 0, 1, 0, 1);
    sCard.mix = MAKE_SHADER(MixFragment, 0, 1, 0, 1);
    if (sCard.sampler == NULL || sCard.vertex == NULL || sCard.fragment == NULL || sCard.screen == NULL || sCard.shrink == NULL ||
        sCard.mix == NULL) {
        return false;
    }
    sCard.draw[0] = MakeDrawPipeline(0, -1);
    sCard.draw[1] = MakeDrawPipeline(1, -1);
    sCard.shrinkDown = MakeScreenPipeline(sCard.shrink);
    sCard.mixColumn = MakeScreenPipeline(sCard.mix);
    sCard.data = MakeBuffer(SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, DATA_BYTES);
    sCard.dataUpload = MakeTransfer(SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, DATA_BYTES);
    return sCard.draw[0] != NULL && sCard.draw[1] != NULL && sCard.shrinkDown != NULL && sCard.mixColumn != NULL &&
           sCard.data != NULL && sCard.dataUpload != NULL;
}

/* ---- To send a picture to the card ---- */

static SDL_GPUCommandBuffer *sCommands;
static SDL_GPURenderPass *sPass;
static FineTexture *sTarget;
static bool sIsCleared, sIsStencilCleared;

static void EndPass(void)
{
    if (sPass != NULL) {
        SDL_EndGPURenderPass(sPass);
        sPass = NULL;
    }
}

/* The first pass makes the target black, if it has no picture yet. */
static bool StartPass(bool hasStencil)
{
    SDL_GPUColorTargetInfo target;
    SDL_GPUDepthStencilTargetInfo stencil;

    EndPass();
    SDL_zero(target);
    target.texture = sTarget->texture;
    target.load_op = sIsCleared ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    target.store_op = SDL_GPU_STOREOP_STORE;
    target.clear_color.a = 1;
    sIsCleared = true;
    SDL_zero(stencil);
    stencil.texture = sCard.stencil;
    stencil.load_op = SDL_GPU_LOADOP_DONT_CARE;
    stencil.store_op = SDL_GPU_STOREOP_DONT_CARE;
    stencil.stencil_load_op = sIsStencilCleared ? SDL_GPU_LOADOP_LOAD : SDL_GPU_LOADOP_CLEAR;
    stencil.stencil_store_op = SDL_GPU_STOREOP_STORE;
    sIsStencilCleared |= hasStencil;
    sPass = SDL_BeginGPURenderPass(sCommands, &target, 1, hasStencil ? &stencil : NULL);
    return sPass != NULL;
}

/* Send SIZE bytes. With cycle, SDL gives a new memory if the card still reads the old one. */
static bool Upload(SDL_GPUTransferBuffer *transfer, SDL_GPUBuffer *buffer, const void *bytes, size_t size)
{
    SDL_GPUTransferBufferLocation from = { transfer, 0 };
    SDL_GPUBufferRegion to = { buffer, 0, (Uint32)size };
    void *memory = SDL_MapGPUTransferBuffer(sDevice, transfer, true);
    SDL_GPUCopyPass *copy;

    if (memory == NULL) {
        return false;
    }
    if (bytes != NULL) {
        memcpy(memory, bytes, size);
    } else {
        CopyData(memory);
    }
    SDL_UnmapGPUTransferBuffer(sDevice, transfer);
    copy = SDL_BeginGPUCopyPass(sCommands);
    SDL_UploadToGPUBuffer(copy, &from, &to, true);
    SDL_EndGPUCopyPass(copy);
    return true;
}

static bool SendCorners(void)
{
    if (sCorners.count > sCard.cornerRoom) {
        SDL_ReleaseGPUBuffer(sDevice, sCard.corners);
        SDL_ReleaseGPUTransferBuffer(sDevice, sCard.cornersUpload);
        sCard.cornerRoom = sCorners.count * 2;
        sCard.corners = MakeBuffer(SDL_GPU_BUFFERUSAGE_VERTEX, (size_t)sCard.cornerRoom * sizeof(Corner));
        sCard.cornersUpload = MakeTransfer(SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, (size_t)sCard.cornerRoom * sizeof(Corner));
        if (sCard.corners == NULL || sCard.cornersUpload == NULL) {
            sCard.cornerRoom = 0;
            return false;
        }
    }
    return sCorners.count == 0 ||
           Upload(sCard.cornersUpload, sCard.corners, sCorners.items, (size_t)sCorners.count * sizeof(Corner));
}

static bool MakeStencil(void)
{
    if (sCard.stencil != NULL && sCard.stencilWidth == sTarget->width && sCard.stencilHeight == sTarget->height) {
        return true;
    }
    SDL_ReleaseGPUTexture(sDevice, sCard.stencil);
    sCard.stencil = MakeTexture(sTarget->width, sTarget->height, StencilFormat(), SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET);
    sCard.stencilWidth = sTarget->width;
    sCard.stencilHeight = sTarget->height;
    return sCard.stencil != NULL;
}

static void CopyRect(SDL_GPUTexture *from, int x, int y, SDL_GPUTexture *to, int width, int height)
{
    SDL_GPUCopyPass *copy;
    SDL_GPUTextureLocation source, target;

    SDL_zero(source);
    source.texture = from;
    source.x = (Uint32)x;
    source.y = (Uint32)y;
    SDL_zero(target);
    target.texture = to;
    copy = SDL_BeginGPUCopyPass(sCommands);
    SDL_CopyGPUTextureToTexture(copy, &source, &target, (Uint32)width, (Uint32)height, 1, false);
    SDL_EndGPUCopyPass(copy);
}

static bool MixOnCard(const Step *step)
{
    struct {
        Sint32 start[2];
        float part, unused;
    } values = { { step->area.x, step->area.y }, step->part, 0 };
    SDL_GPUTextureSamplerBinding column;

    EndPass();
    if (!sIsCleared && !StartPass(false)) {
        return false;
    }
    EndPass();
    if (sCard.column == NULL || sCard.columnWidth != sScale || sCard.columnHeight != sTarget->height) {
        SDL_ReleaseGPUTexture(sDevice, sCard.column);
        sCard.column = MakeTexture(sScale, sTarget->height, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, SDL_GPU_TEXTUREUSAGE_SAMPLER);
        sCard.columnWidth = sScale;
        sCard.columnHeight = sTarget->height;
        if (sCard.column == NULL) {
            return false;
        }
    }
    CopyRect(sTarget->texture, step->from, step->area.y, sCard.column, step->area.w, step->area.h);
    if (!StartPass(false)) {
        return false;
    }
    column.texture = sCard.column;
    column.sampler = sCard.sampler;
    SDL_BindGPUGraphicsPipeline(sPass, sCard.mixColumn);
    SDL_BindGPUFragmentSamplers(sPass, 0, &column, 1);
    SDL_PushGPUFragmentUniformData(sCommands, 0, &values, sizeof(values));
    SDL_SetGPUScissor(sPass, &step->area);
    SDL_DrawGPUPrimitives(sPass, 3, 1, 0, 0);
    EndPass();
    return true;
}

static bool SendSteps(void)
{
    const Step *steps = sSteps.items;
    const float size[4] = { (float)sTarget->width, (float)sTarget->height, 0, 0 };
    const Uint32 values[4] = { (Uint32)sScale, (Uint32)sColumns, 0, 0 };
    SDL_GPUBufferBinding corners;
    SDL_GPUGraphicsPipeline *bound = NULL;
    int i;

    sIsCleared = false;
    sIsStencilCleared = false;
    if (!SendCorners() || (sHasMask && !MakeStencil())) {
        return false;
    }
    corners.buffer = sCard.corners;
    corners.offset = 0;
    for (i = 0; i < sSteps.count; i++) {
        const Step *step = &steps[i];
        SDL_GPUGraphicsPipeline **pipeline;

        if (step->kind == STEP_DATA) {
            EndPass();
            if (!Upload(sCard.dataUpload, sCard.data,
                        step->version < sVersions.count ? (char *)sVersions.items + (size_t)step->version * DATA_BYTES : NULL,
                        DATA_BYTES)) {
                return false;
            }
            continue;
        }
        if (step->kind == STEP_OLD_PICTURE) {
            EndPass();
            CopyRect(sOld->texture, 0, 0, sTarget->texture, sTarget->width, sTarget->height);
            sIsCleared = true;
            continue;
        }
        if (step->kind == STEP_MIX) {
            if (!MixOnCard(step)) {
                return false;
            }
            continue;
        }
        pipeline = sHasMask ? &sCard.drawMask[step->takesAway][step->mask] : &sCard.draw[step->takesAway];
        if (*pipeline == NULL) {
            *pipeline = MakeDrawPipeline(step->takesAway, step->mask);
            if (*pipeline == NULL) {
                return false;
            }
        }
        if (sPass == NULL) {
            if (!StartPass(sHasMask)) {
                return false;
            }
            SDL_PushGPUVertexUniformData(sCommands, 0, size, sizeof(size));
            SDL_PushGPUFragmentUniformData(sCommands, 0, values, sizeof(values));
            bound = NULL;
        }
        if (*pipeline != bound) {
            bound = *pipeline;
            SDL_BindGPUGraphicsPipeline(sPass, bound);
            SDL_BindGPUVertexBuffers(sPass, 0, &corners, 1);
            SDL_BindGPUFragmentStorageBuffers(sPass, 0, &sCard.data, 1);
        }
        if (sHasMask) {
            SDL_SetGPUStencilReference(sPass, (Uint8)step->bit);
        }
        SDL_SetGPUScissor(sPass, &step->area);
        SDL_DrawGPUPrimitives(sPass, (Uint32)step->count, 1, (Uint32)step->first, 0);
    }
    if (!sIsCleared && !StartPass(false)) { /* a picture with no command is black */
        return false;
    }
    EndPass();
    return true;
}

static bool SubmitAndWait(SDL_GPUCommandBuffer *commands)
{
    SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(commands);
    bool ok;

    if (fence == NULL) {
        return false;
    }
    ok = SDL_WaitForGPUFences(sDevice, true, &fence, 1);
    SDL_ReleaseGPUFence(sDevice, fence);
    return ok;
}

static FineTexture *DrawPicture(void)
{
    int width, height, hadMask;
    bool ok;

    if (!IsReady()) {
        return NULL;
    }
    sScale = sStart.scale;
    sColumns = sStart.columns;
    width = (GPU_PICTURE_WIDTH + 2 * sColumns) * sScale;
    height = GPU_PICTURE_HEIGHT * sScale;
    sOld = sStart.from >= 0 && sStart.from < KEPT_BUFFERS ? sBuffers[sStart.from] : NULL;
    if (sOld != NULL && (sOld->width != width || sOld->height != height)) {
        sOld = NULL;
    }
    sHasMask = 0;
    do { /* one more time if a command in the middle is the first one that tests the mask bit */
        hadMask = sHasMask;
        MakeSteps();
    } while (sHasMask != hadMask);

    sTarget = NewPicture(width, height, sScale);
    if (sTarget == NULL) {
        return NULL;
    }
    sCommands = SDL_AcquireGPUCommandBuffer(sDevice);
    ok = sCommands != NULL && SendSteps();
    EndPass();
    if (sCommands != NULL && !ok) {
        Check(false); /* the next call can change the error */
        SDL_CancelGPUCommandBuffer(sCommands);
    }
    if (!Check(ok && SubmitAndWait(sCommands))) {
        FineCard_Release(sTarget);
        return NULL;
    }
    if (sStart.buffer < KEPT_BUFFERS) {
        FineCard_Release(sBuffers[sStart.buffer]);
        sBuffers[sStart.buffer] = sTarget;
        FineCard_Keep(sTarget);
    }
    return sTarget;
}

static FineTexture *EndPicture(void)
{
    FineTexture *picture;

    SDL_LockMutex(sWork);
    picture = DrawPicture();
    SDL_UnlockMutex(sWork);
    return picture;
}

/* ---- The work for the window ---- */

FineTexture *FineCard_Shrink(FineTexture *texture)
{
    FineTexture *small = IsReady() ? NewPicture(texture->width / texture->scale, texture->height / texture->scale, 1) : NULL;
    const Sint32 values[4] = { texture->scale, 0, 0, 0 };
    SDL_GPUCommandBuffer *commands = small != NULL ? SDL_AcquireGPUCommandBuffer(sDevice) : NULL;
    SDL_GPUTextureSamplerBinding picture = { texture->texture, sCard.sampler };
    SDL_GPUColorTargetInfo target;
    SDL_GPURenderPass *pass;

    if (small == NULL || !Check(commands != NULL)) {
        FineCard_Release(small);
        return NULL;
    }
    SDL_zero(target);
    target.texture = small->texture;
    target.load_op = SDL_GPU_LOADOP_DONT_CARE;
    target.store_op = SDL_GPU_STOREOP_STORE;
    pass = SDL_BeginGPURenderPass(commands, &target, 1, NULL);
    SDL_BindGPUGraphicsPipeline(pass, sCard.shrinkDown);
    SDL_BindGPUFragmentSamplers(pass, 0, &picture, 1);
    SDL_PushGPUFragmentUniformData(commands, 0, values, sizeof(values));
    SDL_DrawGPUPrimitives(pass, 3, 1, 0, 0);
    SDL_EndGPURenderPass(pass);
    /* The window sends its commands later, so the card does them after these. */
    if (!Check(SDL_SubmitGPUCommandBuffer(commands))) {
        FineCard_Release(small);
        return NULL;
    }
    return small;
}

bool FineCard_Read(const FineTexture *texture, unsigned int *pixels)
{
    const size_t count = (size_t)texture->width * (size_t)texture->height;
    SDL_GPUTransferBuffer *transfer = MakeTransfer(SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, count * 4);
    SDL_GPUCommandBuffer *commands = transfer != NULL ? SDL_AcquireGPUCommandBuffer(sDevice) : NULL;
    const Uint8 *from = NULL;
    size_t i;

    if (commands != NULL) {
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(commands);
        SDL_GPUTextureTransferInfo to = { transfer, 0, (Uint32)texture->width, (Uint32)texture->height };
        SDL_GPUTextureRegion region;

        SDL_zero(region);
        region.texture = texture->texture;
        region.w = (Uint32)texture->width;
        region.h = (Uint32)texture->height;
        region.d = 1;
        SDL_DownloadFromGPUTexture(copy, &region, &to);
        SDL_EndGPUCopyPass(copy);
        from = SubmitAndWait(commands) ? SDL_MapGPUTransferBuffer(sDevice, transfer, false) : NULL;
    }
    if (Check(from != NULL)) {
        for (i = 0; i < count; i++) {
            pixels[i] = (unsigned int)from[i * 4] << 16 | (unsigned int)from[i * 4 + 1] << 8 | from[i * 4 + 2];
        }
        SDL_UnmapGPUTransferBuffer(sDevice, transfer);
    }
    SDL_ReleaseGPUTransferBuffer(sDevice, transfer);
    return from != NULL;
}

/* ---- The start and the end ---- */

static const char *const sDriverNames[GRAPHICS_COUNT] = { NULL, NULL, "vulkan", "direct3d12" };

static bool Open(Graphics graphics, bool needsHardware)
{
    SDL_PropertiesID properties = SDL_CreateProperties();

    SDL_SetStringProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_NAME_STRING, sDriverNames[graphics]);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXIL_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_DEBUGMODE_BOOLEAN, SDL_getenv("DRAGON_SEEDS_GPU_DEBUG") != NULL);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_VULKAN_REQUIRE_HARDWARE_ACCELERATION_BOOLEAN, needsHardware);
    /* The program needs none of these, and an old card can be without them. SDL_Renderer does the same. */
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_D3D12_ALLOW_FEWER_RESOURCE_SLOTS_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_CLIP_DISTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_DEPTH_CLAMPING_BOOLEAN, false);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_INDIRECT_DRAW_FIRST_INSTANCE_BOOLEAN, false);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_FEATURE_ANISOTROPY_BOOLEAN, false);
    sDevice = SDL_CreateGPUDeviceWithProperties(properties);
    SDL_DestroyProperties(properties);
    if (sDevice == NULL) {
        return false;
    }
    sGraphics = graphics;
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
        sWork = SDL_CreateMutex();
        atexit(FineCard_Stop);
    }
    if (sLock == NULL || sWork == NULL || !MakeParts()) {
        char error[256];

        SDL_strlcpy(error, SDL_GetError(), sizeof(error)); /* the next calls can change it */
        FineCard_Close();
        SDL_SetError("%s", error);
        return false;
    }
    return true;
}

bool FineCard_Start(Graphics graphics, bool hasWindow)
{
    if (graphics == GRAPHICS_PROCESSOR) {
        return false;
    }
    SDL_SetMainReady();
    if (!SDL_WasInit(SDL_INIT_VIDEO) && !SDL_Init(SDL_INIT_VIDEO)) {
        if (hasWindow || !SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen") || !SDL_Init(SDL_INIT_VIDEO)) {
            return false;
        }
    }
    SDL_SetAtomicInt(&sHasFailed, 0);
    if (graphics == GRAPHICS_AUTOMATIC) {
        /* A Vulkan of the processor is slower than gpu.c. */
        return Open(GRAPHICS_VULKAN, true) || Open(GRAPHICS_DIRECT3D12, true);
    }
    return Open(graphics, false);
}

/* The other thread cannot go on after this, so it does not use a device that the host closes. */
void FineCard_Stop(void)
{
    if (sDevice != NULL && !sHasStopped) {
        sHasStopped = true;
        SDL_LockMutex(sWork);
    }
}

void FineCard_Close(void)
{
    SDL_GPUGraphicsPipeline *pipelines[] = { sCard.draw[0], sCard.draw[1], sCard.shrinkDown, sCard.mixColumn };
    SDL_GPUShader *shaders[] = { sCard.vertex, sCard.fragment, sCard.screen, sCard.shrink, sCard.mix };
    size_t i;

    if (sDevice == NULL) {
        return;
    }
    SDL_WaitForGPUIdle(sDevice);
    for (i = 0; i < SDL_arraysize(pipelines); i++) {
        SDL_ReleaseGPUGraphicsPipeline(sDevice, pipelines[i]);
    }
    for (i = 0; i < 2 * MASK_COUNT; i++) {
        SDL_ReleaseGPUGraphicsPipeline(sDevice, sCard.drawMask[i / MASK_COUNT][i % MASK_COUNT]);
    }
    for (i = 0; i < SDL_arraysize(shaders); i++) {
        SDL_ReleaseGPUShader(sDevice, shaders[i]);
    }
    for (i = 0; i < PICTURES_MAX; i++) {
        SDL_ReleaseGPUTexture(sDevice, sPictures[i].texture);
    }
    SDL_ReleaseGPUTexture(sDevice, sCard.stencil);
    SDL_ReleaseGPUTexture(sDevice, sCard.column);
    SDL_ReleaseGPUSampler(sDevice, sCard.sampler);
    SDL_ReleaseGPUBuffer(sDevice, sCard.data);
    SDL_ReleaseGPUBuffer(sDevice, sCard.corners);
    SDL_ReleaseGPUTransferBuffer(sDevice, sCard.dataUpload);
    SDL_ReleaseGPUTransferBuffer(sDevice, sCard.cornersUpload);
    SDL_DestroyGPUDevice(sDevice);
    memset(&sCard, 0, sizeof(sCard));
    memset(sPictures, 0, sizeof(sPictures));
    memset(sBuffers, 0, sizeof(sBuffers));
    sDevice = NULL;
}

SDL_GPUDevice *FineCard_Device(void)
{
    return sDevice;
}

const char *FineCard_Interface(void)
{
    return sDevice == NULL ? NULL : sGraphics == GRAPHICS_VULKAN ? "Vulkan" : "Direct3D 12";
}

const char *FineCard_Name(void)
{
    return sDevice == NULL ? NULL
                           : SDL_GetStringProperty(SDL_GetGPUDeviceProperties(sDevice), SDL_PROP_GPU_DEVICE_NAME_STRING, "?");
}

const GpuFineDrawer *FineCard_Drawer(void)
{
    static const GpuFineDrawer drawer = { IsReady, StartPicture, KeepWords, KeepVersion, KeepMix, EndPicture, FineCard_Release };

    return sDevice != NULL ? &drawer : NULL;
}
