#include "vs.h"

void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
#ifdef VERSION_JP

/* JP: US 0x800AE9E0 has no JP twin. Its body is inlined here. */
static inline void Fx_InitShotRings(s32 arg0) {
    POLY_FT4 *p;
    POLY_FT4 *p2;
    PrimUv *src;
    PrimUv *src2;
    s32 i;

    Fx_MakeRingUpright(gShotRingVerts, 400, 300, -200, 16);
    src = &gShotRingUv;
    for (i = 0, p = (POLY_FT4 *)gShotRingPrims[arg0 * 2]; i < 48; i++, p++) {
        p->tag = 0x09000000;
        p->code = 0x2E;
        *(u32 *)&p->u0 = src->unk0;
        *(u32 *)&p->u1 = src->unk4;
        *(u16 *)&p->u2 = src->unk8;
        *(u16 *)&p->u3 = src->unkA;
    }
    p2 = (POLY_FT4 *)gShotRingPrims[arg0 * 2 + 1];
    src2 = &gShotRingUv;
    for (i = 0; i < 48; i++, p2++) {
        p2->tag = 0x09000000;
        p2->code = 0x2E;
        *(u32 *)&p2->u0 = src2->unk0;
        *(u32 *)&p2->u1 = src2->unk4;
        *(u16 *)&p2->u2 = src2->unk8;
        *(u16 *)&p2->u3 = src2->unkA;
    }
}
#else
void Fx_InitShotRings(s32 arg0);
#endif
void Fx_LoadMeshFlat(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

/* US 0x800AEB04 */
void Fx_InitShotFireLarge(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 j2;
    s32 k;
    u8 *base;
    u8 *q;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    PrimUv *src;
    PrimUv *src2;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        gShotFireLargeTriPrims[k] = base + i * 0x200;
        gShotFireLargeQuadPrims[k] = base + 0x400 + i * 0x780;
        q = base + 0x1300 + i * 0x500;
        gShotLargeRingPrims1[k] = (POLY_FT4 *)q;
        gShotLargeRingPrims2[k] = q + 0x280;
        gShotLargeRingPrims3[k] = q + 0x3C0;
        gShotSmallRingPrims[k] = (POLY_FT4 *)(base + 0x1D00 + i * 0x140);
        gShotRingPrims[k] = (POLY_FT4 *)(base + 0x1F80 + i * 0x780);
    }
    gFxPrimAlloc += 0x2E80;
    Fx_MakeRingUpright(gShotFireLargeRingVerts1, 502, 192, -250, 16);
    Fx_MakeRingUpright(gShotFireLargeRingVerts2, 360, 180, -400, 8);
    Fx_MakeRingUpright(gShotFireLargeRingVerts3, 240, 140, -540, 8);
    Fx_MakeRingUpright(gShotSmallRingVerts, 40, 40, 0x1000, 8);
    Fx_InitShotRings(arg0);
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x2CAC, &gShotFireLargeVertCount, gShotFireLargeVerts, &gShotFireLargeTriCount, gShotFireLargeTris,
                      gShotFireLargeTriPrims[k], &gShotFireLargeQuadCount, gShotFireLargeQuads, gShotFireLargeQuadPrims[k]);
        src = &gFireRingUv;
        for (j = 0, p = gShotLargeRingPrims1[k]; j < 32; j++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = gShotSmallRingPrims[k];
        src2 = &gShotFireSmallRingUv;
        for (j2 = 0; j2 < 8; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
    }
}
