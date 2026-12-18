#include "common.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);

extern u8 D_800F1360[][4];
extern u8 D_800F1380[][2];

/* US 0x800BFD3C */
s32 func_800BFD3C(s32 arg0, s32 arg1) {
    s32 r;
    s32 v;
    s32 i = arg1 & 7;

    if (arg0 != 0) {
        v = func_800149F4(D_800F1380[i][1]);
        return (D_800F1380[i][0] + v) * 2;
    } else {
        r = func_800149F4(2);
        v = func_800149F4(D_800F1360[i][r * 2 + 1]);
        return (D_800F1360[i][r * 2] + v) * 2;
    }
}
