#version 450
/*
 * CRT-SatPixie, pass 1: the light that stays on the screen after the last picture.
 * NOTICE has the source and the license. crt.c has the values of the block.
 */
layout(set = 2, binding = 0) uniform sampler2D last;    /* the result of this pass one frame before */
layout(set = 2, binding = 1) uniform sampler2D picture;
layout(set = 3, binding = 0) uniform Values {
    vec2 output_size;
    float frame, acc_modulate;
    float natural_vision, gamma, chroma_on, chroma_strength;
    float vignette_on, vignette_aspect, ghosting_on, wiggle;
    float scanroll, overscan_crop, shadow_mask, unused;
};
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

void main()
{
    o_color = max(texture(last, v_uv) * acc_modulate, texture(picture, v_uv) * 0.96);
}
