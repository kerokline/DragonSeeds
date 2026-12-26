#include "vs.h"

/* A PsyQ POLY_GT4 (libgpu.h layout). */
void Fx_MakeRingLevel(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

/* US 0x800AE380 */
void Fx_InitChargeAqua10(s32 arg0) {
    u8 *base;
    s16 i;
    s16 k;
    s32 j;
    s32 j2;
    s16 m;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    POLY_GT4 *g;
    PrimUv *src;
    PrimUv *src2;

    base = gFxPrimAlloc;
    gFxPrimAlloc = base + 0x2120;
    Fx_MakeRingLevel(gChargeAquaWallVerts, 600, 500, 400, 8);
    Fx_MakeRingLevel(gChargeAquaRingVerts, 600, 300, 0, 16);
    for (i = 0; i < 2; i++) {
        k = i + arg0 * 2;
        gChargeAquaUprightPrims[k] = (POLY_GT4 *)(base + i * 0x208);
        gChargeAquaRingPrims[k] = (POLY_FT4 *)(base + 0x820 + i * 0x500);
        gChargeAquaWallPrims[k] = (POLY_FT4 *)(base + 0x1C20 + i * 0x140);
        src = &gAquaRingUv;
        for (p = gChargeAquaWallPrims[k], j = 0; j < 8; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = gChargeAquaRingPrims[k];
        src2 = &gChargeAquaRingUv;
        for (j2 = 0; j2 < 32; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
        for (m = 0; m < 10; m++) {
            g = &gChargeAquaUprightPrims[k][m];
            g->tag = 0x0C000000;
            g->code = 0x3E;
            *(u32 *)&g->u0 = 0x3F9CE140;
            *(u32 *)&g->u1 = 0x27EF40;
            *(u16 *)&g->u2 = 0xE100;
            *(u16 *)&g->u3 = 0xEF00;
        }
    }
}
