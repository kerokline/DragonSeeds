#include "common.h"

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);

/* US 0x800B9518 */
void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s32 step = 4096 / arg4;
    s32 i;
    s32 s;
    s32 c;

    for (i = 0; i < arg4; i++) {
        s = func_800340D0(i * step);
        c = func_800341A0(i * step);
        arg0[i * 2].vz = arg3;
        arg0[i * 2 + 1].vz = 0;
        arg0[i * 2].vx = arg1 * s / 4096;
        arg0[i * 2 + 1].vx = arg2 * s / 4096;
        arg0[i * 2].vy = arg1 * c / 4096;
        arg0[i * 2 + 1].vy = arg2 * c / 4096;
    }
}
