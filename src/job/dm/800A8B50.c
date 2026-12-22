#include "common.h"
extern u32 D_800B13CC[];
extern u32 D_800B140C[];
extern u32 D_800B1450[];
/* US 0x800A8B50 (JOB/DM.X) */
u32 *Mdec_GetTables(u32 *arg0) {
    u32 *dst;
    u32 *src;
    s32 i;

    dst = arg0;
    src = D_800B13CC;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = D_800B140C;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = D_800B1450;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return arg0;
}
