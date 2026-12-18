#include "common.h"

extern s32 *D_800B150C;

/* US 0x800A9110 (JOB/DM.X) */
s32 func_800A9110(void) {
    return *D_800B150C;
}
