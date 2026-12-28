/*
 * The PS1 drawing commands on a graphics card, for gpu_bench.c. One file gives the shaders for Vulkan and for D3D12.
 *
 * DATA has the VRAM, then the sides and the kept sides (native/platform/gpu.h), with 16 bits for each pixel. The
 * shader reads the index and then the palette, as the PS1 does. The target has 8 bits for each color. A color of 5 bits is
 * in the high bits, so the mix keeps 3 bits more than the PS1.
 */
#ifdef VERTEX
cbuffer Values : register(b0, space1) { float2 target_size; float2 unused; };
#else
cbuffer Values : register(b0, space3) { uint scale; uint3 unused; };
ByteAddressBuffer data : register(t0, space2);
#endif

#define IS_TEXTURED 1u
#define IS_RAW 2u
#define IS_TRANSPARENT 4u
#define IS_DITHERED 8u
#define ONLY_FULL 16u   /* the texels that do not mix */
#define ONLY_MIXED 32u  /* the texels that mix */
#define IS_COPY 64u     /* the color is the pixel UV of the data: the page has the first pixel and the columns of a line */

struct Corner {
    float2 place : TEXCOORD0;
    float3 color : TEXCOORD1;
    float2 uv : TEXCOORD2;
    uint4 paint : TEXCOORD3; /* the mode, the palette, the texture window, the flags. The high halves of the
                                first two have the least and the most U and V */
};
struct Middle {
    float4 position : SV_Position;
    noperspective float3 color : TEXCOORD0;
    noperspective float2 uv : TEXCOORD1;
    nointerpolation uint4 paint : TEXCOORD2;
};

#ifdef VERTEX
Middle main(Corner corner)
{
    Middle result;

    result.position = float4(corner.place.x / target_size.x * 2 - 1, 1 - corner.place.y / target_size.y * 2, 0, 1);
    result.color = corner.color;
    result.uv = corner.uv;
    result.paint = corner.paint;
    return result;
}
#else
uint Pixel(uint number)
{
    uint pair = data.Load((number >> 1) * 4);

    return (number & 1u) != 0 ? pair >> 16 : pair & 0xFFFFu;
}

uint Vram(uint x, uint y)
{
    return Pixel((y & 511u) * 1024u + (x & 1023u));
}

uint Texel(uint u, uint v, uint mode, uint palette, uint window)
{
    uint maskU = (window & 31u) << 3, maskV = (window >> 5 & 31u) << 3;
    uint column = (u & 255u & ~maskU) | ((window >> 10 & 31u) << 3 & maskU);
    uint y = (mode >> 4 & 1u) * 256u + ((v & 255u & ~maskV) | ((window >> 15 & 31u) << 3 & maskV));
    uint x = (mode & 15u) * 64u, form = mode >> 7 & 3u, index;

    if (form >= 2u) {
        return Vram(x + column, y);
    }
    index = form == 0u ? Vram(x + (column >> 2), y) >> (column & 3u) * 4u & 15u
                       : Vram(x + (column >> 1), y) >> (column & 1u) * 8u & 255u;
    return Vram((palette & 63u) * 16u + index, palette >> 6 & 511u);
}

float4 main(Middle middle) : SV_Target0
{
    static const int dither[16] = { -4, 0, -3, 1, 2, -2, 3, -1, -3, 1, -4, 0, 3, -1, 2, -2 };
    uint mode = middle.paint.x, flags = middle.paint.w, texel = 0;
    int3 color = clamp(int3(floor(middle.color)), 0, 255);
    bool mixes;
    float3 result;

    if ((flags & IS_COPY) != 0) {
        uint2 place = uint2(floor(middle.uv));

        texel = Pixel(middle.paint.x + place.y * middle.paint.y + place.x);
        color = int3(texel & 31u, texel >> 5 & 31u, texel >> 10 & 31u) << 3;
        return float4(float3(color) / 255.0, 1);
    }
    if ((flags & IS_TEXTURED) != 0) {
        int2 uv = clamp(int2(floor(middle.uv)), int2(middle.paint.xy >> 16 & 255u), int2(middle.paint.xy >> 24));
        int3 own;

        texel = Texel(uint(uv.x), uint(uv.y), mode, middle.paint.y, middle.paint.z);
        if (texel == 0) {
            discard;
        }
        own = int3(texel & 31u, texel >> 5 & 31u, texel >> 10 & 31u);
        color = (flags & IS_RAW) != 0 ? own << 3 : (own * color) >> 4;
    }
    mixes = (flags & IS_TRANSPARENT) != 0 && ((flags & IS_TEXTURED) == 0 || (texel & 0x8000u) != 0);
    if ((mixes && (flags & ONLY_FULL) != 0) || (!mixes && (flags & ONLY_MIXED) != 0)) {
        discard;
    }
    if ((flags & IS_DITHERED) != 0) {
        uint2 place = uint2(middle.position.xy) / scale;

        color += dither[(place.y & 3u) * 4u + (place.x & 3u)];
    }
    color = clamp(color, 0, 255) >> 3;
    result = float3(color * 8) / 255.0;
    /* The target gets RESULT + the old color * (1 - alpha). So one state of the card does three of the four ways to mix. */
    if (!mixes) {
        return float4(result, 1);
    }
    switch (mode >> 5 & 3u) {
    case 0: return float4(result * 0.5, 0.5);
    case 3: return float4(result * 0.25, 0);
    default: return float4(result, 0);
    }
}
#endif
