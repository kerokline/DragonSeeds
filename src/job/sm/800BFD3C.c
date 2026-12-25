#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);

/* US 0x800BFD3C */
s32 Tournament_PickGear(s32 arg0, s32 arg1) {
    s32 r;
    s32 v;
    s32 i = arg1 & 7;

    if (arg0 != 0) {
        v = Rng_Range(gReflectorTiers[i][1]);
        return (gReflectorTiers[i][0] + v) * 2;
    } else {
        r = Rng_Range(2);
        v = Rng_Range(gWeaponTiers[i][r * 2 + 1]);
        return (gWeaponTiers[i][r * 2] + v) * 2;
    }
}
