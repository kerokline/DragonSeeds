#include "common.h"

/* US 0x800D701C */
s16 func_800D701C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp[2];
    s16 ret;
    s32 t;

    sp[0] = -1;
    sp[1] = 1;
    ret = 0;
    if (arg2 <= 16) {
        t = arg2 + arg0 * 16 - 16;
        ret = sp[arg1] * t * t + arg3;
    }
    return ret;
}
