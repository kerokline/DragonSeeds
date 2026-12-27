#version 450
/*
 * CRT-SatPixie, the last pass: the colors, the scan lines and the dark corners.
 * NOTICE has the source and the license. crt.c has the values of the block.
 */
layout(set = 2, binding = 0) uniform sampler2D light; /* the result of crt_accumulate.frag */
layout(set = 3, binding = 0) uniform Values {
    vec2 output_size;
    float frame, acc_modulate;
    float natural_vision, gamma, chroma_on, chroma_strength;
    float vignette_on, vignette_aspect, ghosting_on, wiggle;
    float scanroll, overscan_crop, shadow_mask, unused;
};
layout(location = 1) in vec2 v_uv;
layout(location = 0) out vec4 o_color;

vec3 tsample(vec2 tc)
{
    if (overscan_crop > 0.5) tc = tc * vec2(1.025, 0.92) + vec2(-0.0125, 0.04);
    return pow(abs(texture(light, vec2(tc.x, 1.0 - tc.y)).rgb), vec3(2.2)) * 1.25;
}

vec3 filmic(vec3 c)
{
    vec3 x = max(vec3(0.0), c - 0.004);
    return (x * (6.2 * x + 0.5)) / (x * (6.2 * x + 1.7) + 0.06);
}

float rand(vec2 co)
{
    return fract(sin(dot(co, vec2(12.9898, 78.233))) * 43758.5453);
}

void main()
{
    vec2 resolution = output_size;
    float time = mod(frame, 849.0) * 36.0;
    vec2 uv = v_uv;
    uv.y = 1.0 - uv.y;
    vec2 scuv = uv;
    vec3 col;
    float x = wiggle * sin(0.1 * time + uv.y * 13.0) * sin(0.23 * time + uv.y * 19.0) *
              sin(0.3 + 0.11 * time + uv.y * 23.0) * 0.0012;
    float o = sin(uv.y * 1.5) / resolution.x;
    x += o * 0.25;
    time = mod(frame, 640.0);
    if (chroma_on > 0.5) {
        float strength = chroma_strength * 0.0015;
        col.r = tsample(vec2(x + scuv.x + strength, scuv.y + strength * 0.7)).x + 0.02;
        col.g = tsample(vec2(x + scuv.x, scuv.y)).y + 0.02;
        col.b = tsample(vec2(x + scuv.x - strength, scuv.y - strength * 0.7)).z + 0.02;
    } else {
        col = tsample(vec2(x + scuv.x, scuv.y)) + 0.02;
    }
    float lum = clamp(col.r * 0.299 + col.g * 0.587 + col.b * 0.114, 0.0, 1.0);
    lum = pow(1.0 - pow(lum, 2.0), 1.0);
    lum = (1.0 - lum) * 0.85 + 0.15;
    float ghs = 0.15;
    if (ghosting_on > 0.5) {
        float ghost_chroma = chroma_on > 0.5 ? chroma_strength * 0.001 : 0.0;
        vec3 r = tsample(vec2(x - 0.014 + ghost_chroma, -0.027 + ghost_chroma * 0.7) * 0.85 +
                         0.007 * vec2(0.35 * sin(1.0 / 7.0 + 15.0 * uv.y + 0.9 * time),
                                      0.35 * sin(2.0 / 7.0 + 10.0 * uv.y + 1.37 * time)) +
                         vec2(scuv.x + 0.001, scuv.y + 0.001)) * vec3(0.5, 0.25, 0.25);
        vec3 g = tsample(vec2(x - 0.019, -0.020) * 0.85 +
                         0.007 * vec2(0.35 * cos(1.0 / 9.0 + 15.0 * uv.y + 0.5 * time),
                                      0.35 * sin(2.0 / 9.0 + 10.0 * uv.y + 1.50 * time)) +
                         vec2(scuv.x + 0.000, scuv.y - 0.002)) * vec3(0.25, 0.5, 0.25);
        vec3 b = tsample(vec2(x - 0.017 - ghost_chroma, -0.003 - ghost_chroma * 0.7) * 0.85 +
                         0.007 * vec2(0.35 * sin(2.0 / 3.0 + 15.0 * uv.y + 0.7 * time),
                                      0.35 * cos(2.0 / 3.0 + 10.0 * uv.y + 1.63 * time)) +
                         vec2(scuv.x - 0.002, scuv.y + 0.000)) * vec3(0.25, 0.25, 0.5);
        col += (ghs * (1.0 - 0.299)) * pow(clamp(3.0 * r, 0.0, 1.0), vec3(2.0)) * lum;
        col += (ghs * (1.0 - 0.587)) * pow(clamp(3.0 * g, 0.0, 1.0), vec3(2.0)) * lum;
        col += (ghs * (1.0 - 0.114)) * pow(clamp(3.0 * b, 0.0, 1.0), vec3(2.0)) * lum;
    }
    if (natural_vision > 0.5) col = pow(col, vec3(gamma / 2.2));
    else col *= vec3(0.95, 1.05, 0.95);
    col = clamp(col * 1.3 + 0.75 * col * col + 1.25 * col * col * col * col * col, 0.0, 10.0);
    if (vignette_on > 0.5) {
        float vignette = 1.0;
        vec2 vuv = scuv;
        if (vignette_aspect > 0.5) {
            float aspect = resolution.x / resolution.y;
            float targetAspect = 4.0 / 2.99;
            float scale = aspect / targetAspect;
            float border = (1.0 - (1.0 / scale)) * 0.5;
            if (vuv.x > border && vuv.x < (1.0 - border)) {
                float vx = (vuv.x - border) / (1.0 - 2.0 * border);
                float vy = vuv.y;
                float vig = 16.0 * vx * vy * (1.0 - vx) * (1.0 - vy);
                vignette = 1.3 * pow(0.1 + vig, 0.5);
            }
        } else {
            float vig = 16.0 * vuv.x * vuv.y * (1.0 - vuv.x) * (1.0 - vuv.y);
            vignette = 1.3 * pow(0.1 + vig, 0.5);
        }
        col *= vignette;
    }
    time *= scanroll;
    float scans = clamp(0.35 + 0.18 * sin(6.0 * time - scuv.y * resolution.y * 1.5), 0.0, 1.0);
    float s = pow(scans, 0.9);
    col = col * s;
    if (shadow_mask > 0.5) {
        float maskU = v_uv.x;
        float warpedPx = maskU * resolution.x;
        float stripeWidth = 3.0;
        float idx = warpedPx / stripeWidth;
        float center = fract(idx) - 0.5;
        float aa = fwidth(idx);
        float maskLine = clamp(1.0 - abs(center) / aa, 0.0, 1.0);
        if (shadow_mask < 1.5) {
            col *= mix(1.1, 0.8, maskLine);
        } else {
            float stripePhase = fract(idx);
            vec3 phaseOffsets = vec3(0.0, 1.0 / 3.0, 2.0 / 3.0);
            vec3 rawDistance = abs(stripePhase - phaseOffsets);
            vec3 circDistance = min(rawDistance, 1.0 - rawDistance);
            vec3 maskLineRGB = clamp(1.0 - circDistance / aa, 0.0, 1.0);
            col *= mix(vec3(0.75), vec3(1.5), maskLineRGB);
        }
    }
    col = filmic(col);
    vec2 seed = scuv * resolution;
    col -= 0.015 * pow(vec3(rand(seed + time), rand(seed + time * 2.0), rand(seed + time * 3.0)), vec3(1.5));
    col *= (1.0 - 0.004 * (sin(50.0 * time + uv.y * 2.0) * 0.5 + 0.5));
    o_color = vec4(col, 1.0);
}
