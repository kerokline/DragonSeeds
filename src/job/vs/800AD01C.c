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
} Prim;

void Fx_ReadUvSingle(void);

/* US 0x800AD01C */
void Fx_InitChargeRings(s16 arg0, u8 *arg1) {
    s16 i;
    s16 j;
    Prim *p;

    gFxReadPtr = (u16 *)(arg1 + 0x8AC);
    D_800EDAFA = *gFxReadPtr++;
    Fx_ReadUvSingle();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++) {
            gChargeRingPrims[arg0 * 2 + i][j].tag = 0x09000000;
            p = (Prim *)&gChargeRingPrims[arg0 * 2 + i][j];
            p->rgbc = 0x2E808080;
            gFxCurPrim = p;
            p->uv0 = gFxUvSingle[2] + (gFxUvSingle[3] << 8) + (gFxUvSingle[0] << 16);
            p->uv1 = gFxUvSingle[4] + (gFxUvSingle[5] << 8) + ((gFxUvSingle[1] + 0x20) << 16);
            p->uv2 = gFxUvSingle[6] + (gFxUvSingle[7] << 8);
            p->uv3 = gFxUvSingle[8] + (gFxUvSingle[9] << 8);
            gChargeRingSteps[i][j] = 0;
        }
    }
}
