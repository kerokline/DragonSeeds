#include "vs.h"

#ifdef VERSION_JP
void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);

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
void Fx_LoadMeshShaded(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

/* US 0x800AFB78 */
void Fx_InitShotStorm10(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 k;
    u8 *base;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    s32 j2;
    PrimUv *src;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        gShotHeadTriPrims[k] = base + i * 0x200;
        gShotHeadQuadPrims[k] = base + 0x400 + i * 0x780;
        gShotBeamTriPrims[k] = base + 0x1300 + i * 0x280;
        gShotBeamQuadPrims[k] = base + 0x1800 + i * 0x1040;
        gShotStormPrims[k] = (POLY_FT4 *)(base + 0x3880 + i * 0x438);
        gShotRingPrims[k] = (POLY_FT4 *)(base + 0x40F0 + i * 0x780);
        gShotGlowPrims[k] = (POLY_FT4 *)(base + 0x4FF0 + i * 0x28);
    }
    gFxPrimAlloc += 0x5040;
    Fx_InitShotRings(arg0);
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x9FA4, &gShotHeadVertCount, gShotHeadVerts, &gShotHeadTriCount, gShotHeadTris,
                      gShotHeadTriPrims[k], &gShotHeadQuadCount, gShotHeadQuads, gShotHeadQuadPrims[k]);
        Fx_LoadMeshShaded(arg1 + 0x8A94, &gShotBeamVertCount, gShotBeamVerts, &gShotBeamTriCount, gShotBeamTris,
                      gShotBeamTriPrims[k], &gShotBeamQuadCount, gShotBeamQuads, gShotBeamQuadPrims[k]);
        for (j = 0; j < 27; j++) {
            p = &gShotStormPrims[k][j];
            p->tag = 0x09000000;
            p->clut = 0x3CDE;
            p->code = 0x2E;
            p->tpage = 0x29;
        }
        p2 = gShotGlowPrims[k];
        src = &gShotGlowUvs[2];
        for (j2 = 0; j2 < 1; j2++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src->unk0;
            *(u32 *)&p2->u1 = src->unk4;
            *(u16 *)&p2->u2 = src->unk8;
            *(u16 *)&p2->u3 = src->unkA;
        }
    }
}
