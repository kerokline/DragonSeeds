#version 450
/*
 * CRT-SatPixie, the blur: one pass to the side, and one pass down.
 * NOTICE has the source and the license. crt.c gives the step.
 */
layout(set = 2, binding = 0) uniform sampler2D picture;
layout(set = 3, binding = 0) uniform Values {
    vec2 blur_step; /* from one sample to the next, as a part of the picture */
};
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

void main()
{
    vec4 sum = texture(picture, v_uv) * 0.2270270270;

    sum += (texture(picture, v_uv - 1.0 * blur_step) + texture(picture, v_uv + 1.0 * blur_step)) * 0.1945945946;
    sum += (texture(picture, v_uv - 2.0 * blur_step) + texture(picture, v_uv + 2.0 * blur_step)) * 0.1216216216;
    sum += (texture(picture, v_uv - 3.0 * blur_step) + texture(picture, v_uv + 3.0 * blur_step)) * 0.0540540541;
    sum += (texture(picture, v_uv - 4.0 * blur_step) + texture(picture, v_uv + 4.0 * blur_step)) * 0.0162162162;
    o_color = sum;
}
