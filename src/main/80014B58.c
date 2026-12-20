#include "common.h"

extern u32 gRngSeed;
extern u32 D_8008A774;
extern u32 D_8008A89C;
extern u32 gPadPressed;

/* US 0x80014B58 */
void Rng_Step(void) {
    u32 x, y;

    gRngSeed += D_8008A89C;
    gRngSeed = gRngSeed + gPadPressed + 0x33333333;
    x = gRngSeed + D_8008A774;
    y = x << 16;
    gRngSeed = (x >> 16) | y;
}
