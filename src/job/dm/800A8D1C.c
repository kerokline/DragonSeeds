#include "common.h"
s32 func_800A8FE8(void);
u32 func_800A9110(void);
/* US 0x800A8D1C (JOB/DM.X) */
s32 func_800A8D1C(s32 arg0) {
    s32 ret;

    if (arg0 == 0) {
        ret = func_800A8FE8();
    } else {
        ret = (func_800A9110() >> 29) & 1;
    }
    return ret;
}
