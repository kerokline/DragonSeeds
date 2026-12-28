/*
 * CRT-SatPixie, the blur: one pass to the side, and one pass down.
 * NOTICE has the source and the license. crt.c gives the step.
 */
Texture2D<float4> picture : register(t0, space2);
SamplerState picture_sampler : register(s0, space2);
cbuffer Values : register(b0, space3) {
    float2 blur_step; /* from one sample to the next, as a part of the picture */
};

float4 main(float4 color : TEXCOORD0, float2 v_uv : TEXCOORD1) : SV_Target0
{
    float4 sum = picture.Sample(picture_sampler, v_uv) * 0.2270270270;

    sum += (picture.Sample(picture_sampler, v_uv - 1.0 * blur_step) + picture.Sample(picture_sampler, v_uv + 1.0 * blur_step)) * 0.1945945946;
    sum += (picture.Sample(picture_sampler, v_uv - 2.0 * blur_step) + picture.Sample(picture_sampler, v_uv + 2.0 * blur_step)) * 0.1216216216;
    sum += (picture.Sample(picture_sampler, v_uv - 3.0 * blur_step) + picture.Sample(picture_sampler, v_uv + 3.0 * blur_step)) * 0.0540540541;
    sum += (picture.Sample(picture_sampler, v_uv - 4.0 * blur_step) + picture.Sample(picture_sampler, v_uv + 4.0 * blur_step)) * 0.0162162162;
    return sum;
}
