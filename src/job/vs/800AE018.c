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

/* US 0x800AE018 */
void Fx_InitHitBurst(s32 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    s16 k;
    u32 c;
    PrimFT4 *p;

    gFxReadPtr = (u16 *)(arg1 + 0xA);
    gHitBurstPictureCount = *gFxReadPtr++;
    gFxReadPtr++;
    for (j = 0; j < gHitBurstPictureCount; j++) {
        Fx_ReadUv(j);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            for (k = 0; k < 6; k++) {
                gHitBurstPrims[arg0 * 2 + i][j][k].tag = 0x09000000;
                c = 0x2E808080;
                if (j < 4) {
                    c = 0x2C808080;
                }
                p = (PrimFT4 *)&gHitBurstPrims[arg0 * 2 + i][j][k];
                p->rgbc0 = c;
                gFxCurPrim = p;
                p->uv0 = gFxUvList[j].unk[2] + (gFxUvList[j].unk[3] << 8) + (gFxUvList[j].unk[0] << 16);
                p->uv1 = gFxUvList[j].unk[4] + (gFxUvList[j].unk[5] << 8) + ((gFxUvList[j].unk[1] + 0x60) << 16);
                p->uv2 = gFxUvList[j].unk[6] + (gFxUvList[j].unk[7] << 8);
                p->uv3 = gFxUvList[j].unk[8] + (gFxUvList[j].unk[9] << 8);
            }
            D_800EBCE0[i][j] = j * 2;
            D_800EC328[i][j] = 0;
        }
    }
}
