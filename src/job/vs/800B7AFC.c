#include "common.h"

/* US 0x800B7AFC */
s32 func_800B7AFC(s32 arg0) {
    s16 r;
    s16 b;
    s16 g;
    s32 h;

    r = 40;
    g = 40;
    b = 40;
    h = arg0 & 0xFFF;

    if ((u32)h < 0x555) {
        b = (0x555 - h) * 14 / 1365 + 40;
        g = h * 20 / 1365 + 40;
    } else if ((u32)h < 0xAAB) {
        g = (0xAAB - h) * 20 / 1365 + 40;
        r = h * 20 / 1365 + 40;
    } else {
        r = (0xFFF - h) * 20 / 1365 + 40;
        b = h * 14 / 1365 + 40;
    }
    return (r << 16) | (g << 8) | b;
}
