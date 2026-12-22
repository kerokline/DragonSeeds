#include "common.h"

extern u32 gRngSeed;
extern u32 gFrameCount;
extern u32 gPadHeld;
extern u32 gPadPressed;

/* US 0x80014B58 */
void Rng_Step(void) {
    u32 x, y;

    gRngSeed += gPadHeld;
    gRngSeed = gRngSeed + gPadPressed + 0x33333333;
    x = gRngSeed + gFrameCount;
    y = x << 16;
    gRngSeed = (x >> 16) | y;
}
