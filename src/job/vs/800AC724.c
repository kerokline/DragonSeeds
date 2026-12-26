#include "vs.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u32 uv2;
    u32 xy3;
    u32 uv3;
} PrimFT4;

void Fx_ReadUv(s16 arg0);

/* US 0x800AC724 */
void Fx_InitWaitParts(s32 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    s32 n;
    s32 m;
    PrimFT4 *p;

    gFxReadPtr = (u16 *)(arg1 + 0xAE);
    n = *gFxReadPtr++;
    gFxReadPtr++;
    for (j = 0; j < (s16)n; j++) {
        Fx_ReadUv(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 50; j++) {
            /* Set in the loop, as in Fx_InitShotPartsMedium. */
            m = (s16)n;
            gWaitPartPrims[(s16)arg0 * 2 + i][j].tag = 0x09000000;
            p = (PrimFT4 *)&gWaitPartPrims[(s16)arg0 * 2 + i][j];
            p->rgbc0 = 0x2E808080;
            k = j - j / m * n;
            gFxCurPrim = p;
            p->uv0 = gFxUvList[k].unk[2] + (gFxUvList[k].unk[3] << 8) + (gFxUvList[k].unk[0] << 16);
            p->uv1 = gFxUvList[k].unk[4] + (gFxUvList[k].unk[5] << 8) + ((gFxUvList[k].unk[1] + 0x20) << 16);
            p->uv2 = gFxUvList[k].unk[6] + (gFxUvList[k].unk[7] << 8);
            p->uv3 = gFxUvList[k].unk[8] + (gFxUvList[k].unk[9] << 8);
        }
    }
}
