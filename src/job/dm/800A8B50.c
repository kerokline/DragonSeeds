#include "common.h"
extern u32 gMdecLumaQuant[];
extern u32 gMdecChromaQuant[];
extern u32 gMdecScaleTable[];
/* US 0x800A8B50 (JOB/DM.X) */
u32 *Mdec_GetTables(u32 *arg0) {
    u32 *dst;
    u32 *src;
    s32 i;

    dst = arg0;
    src = gMdecLumaQuant;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = gMdecChromaQuant;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = gMdecScaleTable;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return arg0;
}
