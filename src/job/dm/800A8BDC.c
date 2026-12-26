#include "common.h"
extern u32 gMdecQuantPacket[];
extern u32 gMdecLumaQuant[];
extern u32 gMdecChromaQuant[];
extern u32 gMdecScalePacket[];
void Mdec_StartDmaIn(u32 *, u32);
/* US 0x800A8BDC (JOB/DM.X) */
u32 *Mdec_SetTables(u32 *arg0) {
    u32 *src;
    u32 *dst;
    s32 i;

    src = arg0;
    dst = gMdecLumaQuant;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = gMdecChromaQuant;
    src = arg0 + 16;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    Mdec_StartDmaIn(gMdecQuantPacket, 0x20);
    Mdec_StartDmaIn(gMdecScalePacket, 0x20);
    return arg0;
}
