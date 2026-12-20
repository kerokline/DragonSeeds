#include "common.h"

extern u32 gRngSeed;
extern u32 D_8008A774;
extern u32 D_8008A89C;
extern u32 gPadPressed;

/* US 0x800149F4 */
s32 Rng_Range(s32 arg0) {
    u32 r;
    u32 x, y;

    if (arg0 <= 0) {
        return 0;
    }
    r = gRngSeed % arg0;
    gRngSeed += D_8008A89C;
    gRngSeed = gRngSeed + gPadPressed + 0x33333333;
    x = gRngSeed + D_8008A774 * 3;
    y = x << 16;
    gRngSeed = (x >> 16) | y;
    return r;
}
