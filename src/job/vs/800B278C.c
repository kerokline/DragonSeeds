#include "vs.h"
#include "gte.h"
#include "smooth.h"

/* The 10-word primitive of Fx_DrawRing8 and Fx_DrawRing16. */
typedef struct {
    u32 tag;
    s32 code;
    s32 xy0;
    s32 uv0;
    s32 xy1;
    s32 uv1;
    s32 xy2;
    s32 uv2;
    s32 xy3;
    s32 uv3;
} Prim10;

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _link) (((P_TAG *)(_p0))->addr = (_link))
#define getaddr(_p) (((P_TAG *)(_p))->addr)

void RotMatrixZYX(SVECTOR *arg0, MATRIX *arg1);
void ScaleMatrix(MATRIX *arg0, VECTOR *arg1);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsSetLsMatrix(MATRIX *arg0);
void Fx_DrawRing8(SVECTOR *arg0, Prim10 *arg1, s32 arg2);
void Fx_DrawRing16(SVECTOR *arg0, Prim10 *arg1, s32 arg2);

/* US 0x800B278C */
void Fx_DrawChargeAqua10(s32 arg0) {
    SVECTOR sv[4];
    MATRIX m;
    MATRIX lw;
    s32 sz[2];
    s16 idx;
    GsDOBJ2 *obj;
    s16 i;
    s16 found;
    s32 t;
    s16 tu;
    s16 a;
    s16 b;
    s16 j;
    s16 d16;
    s16 d5;
    s16 sc = 0x1000;
    s32 col;
    s16 c;
    s16 d;
    s16 len;
    s16 mid;
    s32 n;
    s32 h;
    s32 w;
    s32 q;
    s32 r;
    s32 z;
    s32 sum;

    idx = gActiveBuffer + arg0 * 2;
    obj = gFighterModels[arg0];
    if (gFxChargeTimer[arg0] == 0) {
        for (j = 0; j < 2; j++) {
            gChargeAquaRingAges[arg0][j] = 0;
        }
        D_800C92D0 = -1;
    }
#ifdef VERSION_JP
    /* JP moves the age at the start, and it has no pause and no last-frame
       array. */
    if (++gFxChargeTimer[arg0] >= 0x25) {
        gFxOn[12][arg0] = 0;
        gFxDone[12][arg0] = 1;
    }
#endif
    t = gFxChargeTimer[arg0];
    tu = gFxChargeTimer[arg0];
    if (t < 16) {
        d16 = 16;
        a = (t << 12) / d16;
        b = (t << 6) / d16;
    } else if (t < 32) {
        a = 0x1000;
        b = 0x40;
    } else {
        a = 0x1000;
        d5 = 5;
        b = ((s16)(0x25 - tu) << 6) / d5;
    }
    if (sc > 0) {
        gFxRot.vx = 0;
        gFxRot.vy = gFxChargeTimer[arg0] * 32 & 0xFFF;
        gFxRot.vz = 0;
        RotMatrixZYX(&gFxRot, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
        gModelScale.vy = a;
        gModelScale.vz = sc;
        gModelScale.vx = sc;
        ScaleMatrix(&obj->coord2->coord, &gModelScale);
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        c = b;
        col = 0x2E000000 | (c << 16) | (c << 8) | c;
        Fx_DrawRing8(gChargeAquaWallVerts, (Prim10 *)gChargeAquaWallPrims[idx], col);
    }
    found = 0;
#ifndef VERSION_JP
    if (gChargeAquaLastFrame[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (i = 0; i < 3; i++) {
            if (gFxChargeTimer[arg0] == gChargeAquaRingFrames[i]) {
                found = 1;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        s32 kk;
        s16 ku;
        s16 fade;

        if (gChargeAquaRingAges[arg0][i] >= 16) {
            gChargeAquaRingAges[arg0][i] = 0;
        }
        if (gChargeAquaRingAges[arg0][i] == 0) {
            if (found == 0) {
                continue;
            }
            found = 0;
            D_800EBCE0[arg0][i] = gFxChargeTimer[arg0];
        }
#ifndef VERSION_JP
        if (gFxPaused == 0)
#endif
        {
            gChargeAquaRingAges[arg0][i]++;
        }
        ku = gChargeAquaRingAges[arg0][i];
        kk = gChargeAquaRingAges[arg0][i];
        if (kk < 6) {
            fade = kk * 8;
        } else {
            fade = ((16 - kk) << 7) / 10;
        }
        col = 0x2E000000 | (fade << 16) | (fade << 8) | fade;
        gFxRot.vx = 0;
        gFxRot.vy = (i * 256 + gFxChargeTimer[arg0] * 8) & 0xFFF;
        gFxRot.vz = 0;
        RotMatrixZYX(&gFxRot, &m);
        gModelScale.vy = 0x1000;
        gModelScale.vz = (ku << 9) + 0x1000;
        gModelScale.vx = (ku << 9) + 0x1000;
        ScaleMatrix(&m, &gModelScale);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        SMOOTH_PLACE(31 + i, arg0, ku);
        Fx_DrawRing16(gChargeAquaRingVerts, (Prim10 *)&gChargeAquaRingPrims[idx][i * 16], col);
    }
    SMOOTH_PLACE(33, arg0, 0);
    for (i = 0; i < 10; i++) {
        n = i;
        d = gFxChargeTimer[arg0] - gChargeAquaUprightParts[i].unk0;
        len = gChargeAquaUprightParts[i].unk1;
        mid = gChargeAquaUprightParts[i].unk2;
        if (d > 0 && d < len) {
            h = d * 200;
            if (h > 3000) {
                h = 3000;
            }
            if (d < mid) {
                w = 200;
                c = (d << 7) / len;
            } else {
                r = len - d;
                q = len - mid;
                c = (r << 7) / q;
                w = r * 200 / q;
            }
            sv[0].vx = -w;
            sv[0].vy = h;
            sv[0].vz = gChargeAquaUprightParts[i].unk4;
            sv[1].vx = w;
            sv[1].vy = h;
            sv[1].vz = gChargeAquaUprightParts[i].unk4;
            sv[2].vx = -w;
            sv[2].vy = 0;
            sv[2].vz = gChargeAquaUprightParts[i].unk4;
            sv[3].vx = w;
            sv[3].vy = 0;
            sv[3].vz = gChargeAquaUprightParts[i].unk4;
            col = 0x3E000000 | (c << 16) | (c << 8) | c;
            gFxRot.vx = 0;
            gFxRot.vy = (gChargeAquaUprightParts[i].unk6 + gFxChargeTimer[arg0] * 64) & 0xFFF;
            gFxRot.vz = 0;
            RotMatrixZYX(&gFxRot, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
            obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
            obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
            GsGetLw(obj->coord2, &lw);
            GsGetLs(obj->coord2, &lw);
            GsSetLsMatrix(&lw);
            gte_ldv3c(sv);
            gte_rtpt();
            gte_stsxy3_gt3(&gChargeAquaUprightPrims[idx][n]);
            gte_avsz3();
            gte_stsz(&sz[0]);
            gte_ldv0(&sv[3]);
            gte_rtps();
            gte_stsxy(&gChargeAquaUprightPrims[idx][n].x3);
            gte_stsz(&sz[1]);
            sum = sz[0] * 3 + sz[1];
            gFxCurPrim = &gChargeAquaUprightPrims[idx][n];
            *(u32 *)&((POLY_GT4 *)gFxCurPrim)->r0 = *(u32 *)&((POLY_GT4 *)gFxCurPrim)->r1 = *(u32 *)&((POLY_GT4 *)gFxCurPrim)->r2 =
                *(u32 *)&((POLY_GT4 *)gFxCurPrim)->r3 = col;
            z = sum / 256;
            if ((u32)z < 0x400) {
                setaddr(&gChargeAquaUprightPrims[idx][n], getaddr(&gOt1[gActiveBuffer].org[z]));
                setaddr(&gOt1[gActiveBuffer].org[z], PS1_LINK(&gChargeAquaUprightPrims[idx][n]));
                SMOOTH_PART(&gChargeAquaUprightPrims[idx][n], n, d);
            }
        }
    }
#ifndef VERSION_JP
    gChargeAquaLastFrame[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0) {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 37) {
        gChargeAquaLastFrame[arg0] = -1;
        gFxOn[12][arg0] = 0;
        gFxDone[12][arg0] = 1;
    }
#endif
}
