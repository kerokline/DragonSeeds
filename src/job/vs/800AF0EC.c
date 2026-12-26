#include "vs.h"

s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void Fx_MakeRingUpright(SVECTOR *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void Fx_LoadMeshFlat(u8 *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6, void *arg7, void *arg8);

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

/* US 0x800AF0EC */
void Fx_InitShotStormLarge(s32 arg0, u8 *arg1) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 *base;
    SVECTOR *v;
    SVECTOR *vt;
    s32 n;
    s32 t;
    POLY_FT3 *p3;
    POLY_FT4 *p;
    POLY_FT4 *p2;
    POLY_FT4 *p4;
    PrimUv *src;
    PrimUv *src2;

    base = gFxPrimAlloc;
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        gShotStormLargeTriPrims[k] = base + i * 0x200;
        gShotStormLargeQuadPrims[k] = base + 0x400 + i * 0x780;
        gShotStormBallTriPrims[k] = (POLY_FT3 *)(base + 0x1300 + i * 0x200);
        gShotStormBallQuadPrims[k] = (POLY_FT4 *)(base + 0x1700 + i * 0x780);
        gShotSmallRingPrims[k] = (POLY_FT4 *)(base + 0x2600 + i * 0x140);
        gShotRingPrims[k] = (POLY_FT4 *)(base + 0x2880 + i * 0x780);
        gShotStormPrims[k] = (POLY_FT4 *)(base + 0x3780 + i * 0x280);
    }
    gFxPrimAlloc += 0x4180;
    Fx_InitShotRings(arg0);
    Fx_MakeRingUpright(gShotSmallRingVerts, 40, 40, 0x1000, 8);
    vt = gShotStormBallVerts;
    vt->vx = 0;
    vt->vy = 0;
    vt->vz = 0x6C;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            t = gShotStormBallRadii[i] * rsin(j << 8);
            n = i * 16 + j + 1;
            v = &gShotStormBallVerts[n];
            v->vx = t / 4096;
            v->vy = gShotStormBallRadii[i] * rcos(j << 8) / 4096;
            v->vz = gShotStormBallDepths[i];
        }
    }
    gShotStormBallVertCount = 0x41;
    gShotStormBallTriCount = 0x10;
    gShotStormBallQuadCount = 0x30;
    for (i = 0; i < 16; i++) {
        gShotStormBallTris[i][2] = ((i + 1) & 0xF) + 1;
        gShotStormBallTris[i][0] = 0;
        gShotStormBallTris[i][1] = i + 1;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 16; j++) {
            gShotStormBallQuads[i * 16 + j][0] = i * 16 + j + 1;
            gShotStormBallQuads[i * 16 + j][1] = i * 16 + ((j + 1) & 0xF) + 1;
            gShotStormBallQuads[i * 16 + j][2] = (i + 1) * 16 + j + 1;
            gShotStormBallQuads[i * 16 + j][3] = (i + 1) * 16 + ((j + 1) & 0xF) + 1;
        }
    }
    for (i = 0; i < 2; i++) {
        k = arg0 * 2 + i;
        Fx_LoadMeshFlat(arg1 + 0x7CEE, &gShotStormLargeVertCount, gShotStormLargeVerts, &gShotStormLargeTriCount, gShotStormLargeTris,
                      gShotStormLargeTriPrims[k], &gShotStormLargeQuadCount, gShotStormLargeQuads, gShotStormLargeQuadPrims[k]);
        for (j = 0; j < 16; j++) {
            p3 = &((POLY_FT3 **)gShotStormBallTriPrims)[k][j]; /* REFACTOR(view): a typed read of the void table. */
            p3->tag = 0x07000000;
            p3->clut = 0x3FDD;
            p3->code = 0x26;
            p3->tpage = 0x2A;
            *(u16 *)&p3->u0 = 0xBEE0;
            *(u16 *)&p3->u1 = 0x88C8;
            *(u16 *)&p3->u2 = 0x88F7;
        }
        p = gShotStormBallQuadPrims[k];
        src = &gShotRingUv;
        for (m = 0; m < 48; m++, p++) {
            p->tag = 0x09000000;
            p->code = 0x2E;
            *(u32 *)&p->u0 = src->unk0;
            *(u32 *)&p->u1 = src->unk4;
            *(u16 *)&p->u2 = src->unk8;
            *(u16 *)&p->u3 = src->unkA;
        }
        p2 = gShotSmallRingPrims[k];
        src2 = gShotStormSmallRingUv;
        for (m = 0; m < 8; m++, p2++) {
            p2->tag = 0x09000000;
            p2->code = 0x2E;
            *(u32 *)&p2->u0 = src2->unk0;
            *(u32 *)&p2->u1 = src2->unk4;
            *(u16 *)&p2->u2 = src2->unk8;
            *(u16 *)&p2->u3 = src2->unkA;
        }
        for (j = 0; j < 16; j++) {
            p4 = &gShotStormPrims[k][j];
            p4->tag = 0x09000000;
            p4->clut = 0x3CDE;
            p4->code = 0x2E;
            p4->tpage = 0x29;
        }
    }
}
