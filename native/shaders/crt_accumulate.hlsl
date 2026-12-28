/*
 * CRT-SatPixie, pass 1: the light that stays on the screen after the last picture.
 * NOTICE has the source and the license. crt.c has the values of the block.
 */
Texture2D<float4> last : register(t0, space2);    /* the result of this pass one frame before */
SamplerState last_sampler : register(s0, space2);
Texture2D<float4> picture : register(t1, space2);
SamplerState picture_sampler : register(s1, space2);
cbuffer Values : register(b0, space3) {
    float2 output_size;
    float frame, acc_modulate;
    float natural_vision, gamma, chroma_on, chroma_strength;
    float vignette_on, vignette_aspect, ghosting_on, wiggle;
    float scanroll, overscan_crop, shadow_mask, unused;
};

float4 main(float4 color : TEXCOORD0, float2 v_uv : TEXCOORD1) : SV_Target0
{
    return max(last.Sample(last_sampler, v_uv) * acc_modulate, picture.Sample(picture_sampler, v_uv) * 0.96);
}
