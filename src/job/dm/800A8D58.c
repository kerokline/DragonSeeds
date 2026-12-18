#include "common.h"
s32 func_800A907C(void);
u32 func_800A9110(void);
/* US 0x800A8D58 (JOB/DM.X) */
s32 func_800A8D58(s32 arg0) {
    s32 ret;

    if (arg0 == 0) {
        ret = func_800A907C();
    } else {
        ret = (func_800A9110() >> 24) & 1;
    }
    return ret;
}
