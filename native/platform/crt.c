/* The CRT filter of the window (crt.h). The shaders are in native/shaders/. */
#include "crt.h"

#include "crt_shaders.h"

/* The shaders get the picture with more pixels, so that its pixels stay sharp. This is the most
   lines of that picture, and the most pixels for each pixel of the game. */
#define LINES_MAX 1024
#define SCALE_MAX 4
/* The two times of the shader come back to 0 together after this number of frames (849 x 640). */
#define FRAMES 543360

/* The block "Values" of the shaders crt_accumulate.hlsl and crt_picture.hlsl. */
typedef struct {
    float output_width, output_height;
    float frame, acc_modulate;
    float natural_vision, gamma, chroma_on, chroma_strength;
    float vignette_on, vignette_aspect, ghosting_on, wiggle;
    float scanroll, overscan_crop, shadow_mask, unused;
} Values;

static Values sValues;
static float sBlurAcross, sBlurDown; /* in pixels of the textures below */

static SDL_Renderer *sRenderer;
static SDL_GPUDevice *sDevice;
static SDL_GPUShader *sAccumulateShader, *sBlurShader, *sPictureShader;
static SDL_GPUSampler *sSampler;
static SDL_GPURenderState *sAccumulateState, *sBlurState, *sPictureState;
static SDL_Texture *sSharp;    /* the picture with more pixels */
static SDL_Texture *sLight[2]; /* the light on the screen: of this frame, and of the last one */
static SDL_Texture *sBlurred[2]; /* the picture before the two passes of the blur, and after them */
static int sWidth, sHeight;    /* of these textures */
static int sNow;               /* the place in sLight for this frame */
static int sFrame;

static void DropTextures(void)
{
    int i;

    SDL_DestroyGPURenderState(sAccumulateState); /* it holds sSharp */
    sAccumulateState = NULL;
    SDL_DestroyTexture(sSharp);
    sSharp = NULL;
    for (i = 0; i < 2; i++) {
        SDL_DestroyTexture(sLight[i]);
        sLight[i] = NULL;
        SDL_DestroyTexture(sBlurred[i]);
        sBlurred[i] = NULL;
    }
    sWidth = 0;
    sHeight = 0;
}

void Crt_Close(void)
{
    if (sRenderer == NULL) {
        return;
    }
    DropTextures();
    SDL_DestroyGPURenderState(sBlurState);
    sBlurState = NULL;
    SDL_DestroyGPURenderState(sPictureState);
    sPictureState = NULL;
    SDL_ReleaseGPUSampler(sDevice, sSampler);
    sSampler = NULL;
    SDL_ReleaseGPUShader(sDevice, sAccumulateShader);
    SDL_ReleaseGPUShader(sDevice, sBlurShader);
    SDL_ReleaseGPUShader(sDevice, sPictureShader);
    sAccumulateShader = NULL;
    sBlurShader = NULL;
    sPictureShader = NULL;
    sDevice = NULL;
    sRenderer = NULL;
}

#define MAKE_SHADER(name, samplers) \
    MakeShader(s##name##Spirv, sizeof s##name##Spirv, s##name##Dxil, sizeof s##name##Dxil, samplers)

static SDL_GPUShader *MakeShader(const Uint32 *spirv, size_t spirvSize, const Uint32 *dxil, size_t dxilSize, Uint32 samplers)
{
    bool isSpirv = (SDL_GetGPUShaderFormats(sDevice) & SDL_GPU_SHADERFORMAT_SPIRV) != 0;
    SDL_GPUShaderCreateInfo info;

    SDL_zero(info);
    info.code = (const Uint8 *)(isSpirv ? spirv : dxil);
    info.code_size = isSpirv ? spirvSize : dxilSize;
    info.entrypoint = "main";
    info.format = isSpirv ? SDL_GPU_SHADERFORMAT_SPIRV : SDL_GPU_SHADERFORMAT_DXIL;
    info.stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
    info.num_samplers = samplers;
    info.num_uniform_buffers = 1;
    return SDL_CreateGPUShader(sDevice, &info);
}

static bool MakeParts(void)
{
    SDL_GPUSamplerCreateInfo sampler;
    SDL_GPURenderStateCreateInfo state;

    SDL_zero(sampler);
    sampler.min_filter = SDL_GPU_FILTER_LINEAR;
    sampler.mag_filter = SDL_GPU_FILTER_LINEAR;
    sampler.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    sampler.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    sampler.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
    sSampler = SDL_CreateGPUSampler(sDevice, &sampler);
    sAccumulateShader = MAKE_SHADER(Accumulate, 2);
    sBlurShader = MAKE_SHADER(Blur, 1);
    sPictureShader = MAKE_SHADER(Picture, 1);
    if (sSampler == NULL || sAccumulateShader == NULL || sBlurShader == NULL || sPictureShader == NULL) {
        return false;
    }
    SDL_zero(state);
    state.fragment_shader = sPictureShader;
    sPictureState = SDL_CreateGPURenderState(sRenderer, &state);
    state.fragment_shader = sBlurShader;
    sBlurState = SDL_CreateGPURenderState(sRenderer, &state);
    return sPictureState != NULL && sBlurState != NULL;
}

static void UseOptions(const Settings *settings)
{
    const int *crt = settings->crt;

    sValues.acc_modulate = (float)crt[CRT_TRAIL] / 100;
    sValues.natural_vision = (float)crt[CRT_NATURAL_COLORS];
    sValues.gamma = (float)crt[CRT_GAMMA] / 100;
    sValues.chroma_on = 1; /* a strength of 0 is the same as off */
    sValues.chroma_strength = (float)crt[CRT_COLOR_EDGES] / 100;
    sValues.vignette_on = (float)crt[CRT_DARK_CORNERS];
    sValues.vignette_aspect = (float)crt[CRT_DARK_CORNERS_4_3];
    sValues.ghosting_on = (float)crt[CRT_GHOST];
    sValues.wiggle = (float)crt[CRT_WAVE];
    sValues.scanroll = (float)crt[CRT_ROLLING_LINES];
    sValues.overscan_crop = (float)crt[CRT_CUT_EDGES];
    sValues.shadow_mask = (float)settings->crt_mask;
    sBlurAcross = (float)crt[CRT_BLUR_ACROSS] / 100;
    sBlurDown = (float)crt[CRT_BLUR_DOWN] / 100;
}

/* The two passes of the blur are not necessary without it. */
static bool HasBlur(void)
{
    return sBlurAcross > 0 || sBlurDown > 0;
}

/* The form of the shaders selects the interface: SPIR-V is for Vulkan, and DXIL is for Direct3D 12. */
static SDL_Renderer *MakeRenderer(SDL_Window *window, const char *form)
{
    SDL_PropertiesID properties = SDL_CreateProperties();
    SDL_Renderer *renderer;

    SDL_SetStringProperty(properties, SDL_PROP_RENDERER_CREATE_NAME_STRING, SDL_GPU_RENDERER);
    SDL_SetPointerProperty(properties, SDL_PROP_RENDERER_CREATE_WINDOW_POINTER, window);
    SDL_SetBooleanProperty(properties, form, true);
    renderer = SDL_CreateRendererWithProperties(properties);
    SDL_DestroyProperties(properties);
    return renderer;
}

SDL_Renderer *Crt_CreateRenderer(SDL_Window *window, const Settings *settings, SDL_GPUDevice *device)
{
    static const char *const forms[] = { SDL_PROP_RENDERER_CREATE_GPU_SHADERS_SPIRV_BOOLEAN,
                                         SDL_PROP_RENDERER_CREATE_GPU_SHADERS_DXIL_BOOLEAN };
    int first = settings->graphics == GRAPHICS_DIRECT3D12;
    SDL_Renderer *renderer = device != NULL ? SDL_CreateGPURenderer(device, window) : MakeRenderer(window, forms[first]);

    if (renderer == NULL && device == NULL) {
        renderer = MakeRenderer(window, forms[!first]);
    }
    if (renderer == NULL) {
        return NULL;
    }
    UseOptions(settings);
    sRenderer = renderer;
    sDevice = SDL_GetGPURendererDevice(renderer);
    if (!MakeParts()) {
        char error[256];

        SDL_strlcpy(error, SDL_GetError(), sizeof error); /* the next calls can change it */
        Crt_Close();
        SDL_DestroyRenderer(renderer);
        SDL_SetError("%s", error);
        return NULL;
    }
    return renderer;
}

static SDL_Texture *MakeTarget(int width, int height)
{
    SDL_Texture *texture = SDL_CreateTexture(sRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, width, height);

    /* No blend: the shaders give the full color. The new texture is black. */
    if (texture == NULL || !SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE) ||
        !SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_LINEAR) || !SDL_SetRenderTarget(sRenderer, texture) ||
        !SDL_RenderClear(sRenderer)) {
        SDL_DestroyTexture(texture);
        return NULL;
    }
    return texture;
}

static bool MakeTextures(int width, int height)
{
    SDL_GPUTextureSamplerBinding binding;
    SDL_GPURenderStateCreateInfo state;

    DropTextures();
    sSharp = MakeTarget(width, height);
    sLight[0] = MakeTarget(width, height);
    sLight[1] = MakeTarget(width, height);
    if (sSharp == NULL || sLight[0] == NULL || sLight[1] == NULL) {
        return false;
    }
    if (HasBlur()) {
        sBlurred[0] = MakeTarget(width, height);
        sBlurred[1] = MakeTarget(width, height);
        if (sBlurred[0] == NULL || sBlurred[1] == NULL) {
            return false;
        }
    }
    SDL_zero(binding);
    binding.texture = SDL_GetPointerProperty(SDL_GetTextureProperties(sSharp), SDL_PROP_TEXTURE_GPU_TEXTURE_POINTER, NULL);
    binding.sampler = sSampler;
    SDL_zero(state);
    state.fragment_shader = sAccumulateShader;
    state.num_sampler_bindings = 1;
    state.sampler_bindings = &binding;
    sAccumulateState = SDL_CreateGPURenderState(sRenderer, &state);
    if (sAccumulateState == NULL) {
        return false;
    }
    sWidth = width;
    sHeight = height;
    return true;
}

/* One pass: FROM to all of TARGET, or to PLACE of the window if TARGET is null. VALUES has SIZE bytes. */
static bool Pass(SDL_Texture *from, SDL_Texture *target, const SDL_FRect *place, SDL_GPURenderState *state,
                 const void *values, Uint32 size)
{
    bool ok = SDL_SetRenderTarget(sRenderer, target) &&
              (state == NULL || SDL_SetGPURenderStateFragmentUniforms(state, 0, values, size)) &&
              SDL_SetGPURenderState(sRenderer, state) && SDL_RenderTexture(sRenderer, from, NULL, place);

    SDL_SetGPURenderState(sRenderer, NULL);
    return ok;
}

static bool Blur(SDL_Texture *from, SDL_Texture *target, float across, float down)
{
    const float values[4] = { across / (float)sWidth, down / (float)sHeight, 0, 0 };

    return Pass(from, target, NULL, sBlurState, values, sizeof values);
}

/* The light of the last frame and the new picture. The trail also gets the horizontal blur, as in the preset. */
static bool DrawLight(void)
{
    SDL_Texture *target = HasBlur() ? sBlurred[0] : sLight[sNow];

    return Pass(sLight[!sNow], target, NULL, sAccumulateState, &sValues, sizeof sValues) &&
           (!HasBlur() || (Blur(sBlurred[0], sLight[sNow], sBlurAcross, 0) && Blur(sLight[sNow], sBlurred[1], 0, sBlurDown)));
}

bool Crt_Draw(SDL_Texture *picture, int width, int height, const SDL_FRect *place, float screenWidth,
              float screenHeight)
{
    int scale = SDL_clamp(LINES_MAX / height, 1, SCALE_MAX);
    bool ok = (width * scale == sWidth && height * scale == sHeight) || MakeTextures(width * scale, height * scale);

    if (ok) {
        sFrame = (sFrame + 1) % FRAMES;
        sNow = !sNow;
        sValues.frame = (float)sFrame;
        sValues.output_width = screenWidth;
        sValues.output_height = screenHeight;
        ok = Pass(picture, sSharp, NULL, NULL, NULL, 0) && DrawLight() &&
             Pass(HasBlur() ? sBlurred[1] : sLight[sNow], NULL, place, sPictureState, &sValues, sizeof sValues);
    }
    SDL_SetRenderTarget(sRenderer, NULL); /* also after an error */
    return ok;
}
