#include "vs.h"

/* A POLY_FT4-sized primitive, written as 32-bit words. */
typedef struct {
    u32 tag;
    u32 rgbc;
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

/* US 0x800AD4AC */
void Fx_InitStormShotArcs(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    PrimFT4 *p;

    gFxReadPtr = (u16 *)(arg1 + 0x980);
    for (j = 0; j < 5; j++) {
        gFxReadPtr += 2;
        Fx_ReadUv(j);
    }
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 5; k++) {
            for (j = 0; j < 15; j++) {
                gStormArcPrims[arg0 * 2 + i][k][j].tag = 0x09000000;
                p = (PrimFT4 *)&gStormArcPrims[arg0 * 2 + i][k][j];
                p->rgbc = 0x2E44E4E4;
                p->uv0 = gFxUvList[k].unk[2] + (gFxUvList[k].unk[3] << 8) + (gFxUvList[k].unk[0] << 16);
                gFxCurPrim = p;
                p->uv1 = gFxUvList[k].unk[4] + (gFxUvList[k].unk[5] << 8) + ((gFxUvList[k].unk[1] + 0x20) << 16);
                p->uv2 = gFxUvList[k].unk[6] + (gFxUvList[k].unk[7] << 8);
                p->uv3 = gFxUvList[k].unk[8] + (gFxUvList[k].unk[9] << 8);
            }
        }
    }
    for (j = 0; j < 15; j++) {
        k = j;
        while (k >= 5) {
            k -= 5;
        }
        gStormArcAngles[arg0][j] = (j << 12) / 5;
        gStormArcPhases[arg0][j] = k;
    }
    gFxChargeTimer[arg0] = 0;
}
