/*
 * Two small passes on the pictures of fine.hlsl (native/platform/fine_card.c). tools/native/shaders.py compiles this file with
 * VERTEX, one triangle over all of the target, with SHRINK and with MIX.
 */
#ifdef VERTEX
float4 main(uint number : SV_VertexID) : SV_Position
{
    return float4(number == 1u ? 3 : -1, number == 2u ? 3 : -1, 0, 1);
}
#else
Texture2D<float4> picture : register(t0, space2);
SamplerState picture_sampler : register(s0, space2); /* SDL binds a texture only with a sampler. Load does not use it */

#ifdef SHRINK
/* One pixel for each pixel of the PS1: the mean of its SCALE x SCALE pixels. The same as Display_Shrink. */
cbuffer Values : register(b0, space3) { int scale; int3 unused; };

float4 main(float4 position : SV_Position) : SV_Target0
{
    int2 first = int2(position.xy) * scale;
    float3 sum = 0;

    for (int y = 0; y < scale; y++) {
        for (int x = 0; x < scale; x++) {
            sum += picture.Load(int3(first + int2(x, y), 0)).rgb;
        }
    }
    return float4(sum / float(scale * scale), 1);
}
#else
/* Gpu_MixColumn: PICTURE has the column to mix with, and START is the place of its first pixel in the target. */
cbuffer Values : register(b0, space3) { int2 start; float part; float unused; };

float4 main(float4 position : SV_Position) : SV_Target0
{
    return float4(picture.Load(int3(int2(position.xy) - start, 0)).rgb * part, part);
}
#endif
#endif
