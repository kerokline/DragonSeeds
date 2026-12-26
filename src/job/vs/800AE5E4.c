#include "vs.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
void Fx_MakeRingLevel(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 rcos(s32 arg0);
s32 rsin(s32 arg0);

/* US 0x800AE5E4 */
void Fx_InitChargeStorm10(s32 arg0) {
    s16 i;
    s16 j;
    s16 k;
    s16 idx;
    s32 n;
    s32 h;
    s32 r0;
    s32 r1;
    s32 y;
    u8 *base;
    POLY_FT4 *p;
    PrimUv *q;
    POLY_FT4 *r;

    base = gFxPrimAlloc;
    gFxPrimAlloc = base + 0x3700;
    Fx_MakeRingLevel(gChargeStormRingVerts, 0x960, 0x7D0, 0x190, 8);
    /* The scales live in variables: retail multiplies by a register and
       does not fold h / 4. */
    r0 = 1000;
    r1 = 1100;
    j = 0;
    h = 600;
    for (; j < 8; j++) {
        gChargeStormArcVerts[j * 2].vx = r0 * rcos(j << 8) / 4096;
        gChargeStormArcVerts[j * 2].vz = r0 * rsin(j << 8) / 4096;
        y = (9 - j) * h / 9;
        gChargeStormArcVerts[j * 2].vy = y;
        gChargeStormArcVerts[j * 2 | 1].vx = r1 * rcos(j << 8) / 4096;
        gChargeStormArcVerts[j * 2 | 1].vz = r1 * rsin(j << 8) / 4096;
        gChargeStormArcVerts[j * 2 | 1].vy = j * h / 9 + h / 4 + y;
    }
    for (i = 0; i < 2; i++) {
        idx = arg0 * 2 + i;
        gChargeStormRingPrims[idx] = (POLY_FT4 *)(base + (i * 0x280 + 0x2D00));
        gChargeStormUprightPrims[idx] = (POLY_FT4 *)(base + (i * 0x140 + 0x2800));
        gChargeStormArcPrims[idx] = (POLY_FT4 *)(base + i * 0xA00);
        for (k = 0; k < 8; k++) {
            for (j = 0; j < 7; j++) {
                p = &gChargeStormArcPrims[idx][j + k * 8];
                p->clut = 0x3C5E;
                p->tpage = 0x2A;
                p->tag = 0x09000000;
                p->code = 0x2E;
                p->u0 = j * 8 + 0x40;
                p->v0 = 0x84;
                p->u1 = j * 8 + 0x48;
                p->v1 = 0x84;
                p->u2 = j * 8 + 0x40;
                p->v2 = 0xBF;
                p->u3 = j * 8 + 0x48;
                p->v3 = 0xBF;
            }
        }
        for (j = 0; j < 8; j++) {
            p = &gChargeStormUprightPrims[idx][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        r = gChargeStormRingPrims[idx];
        q = &gStormRingUv;
        for (n = 0; n < 16; n++, r++) {
            r->tag = 0x09000000;
            r->code = 0x2E;
            *(u32 *)&r->u0 = q->unk0;
            *(u32 *)&r->u1 = q->unk4;
            *(u16 *)&r->u2 = q->unk8;
            *(u16 *)&r->u3 = q->unkA;
        }
    }
}
