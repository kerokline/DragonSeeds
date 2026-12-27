#include "vs.h"
#include "gte.h"
#include "smooth.h"

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _link) (((P_TAG *)(_p0))->addr = (_link))
#define getaddr(_p) (((P_TAG *)(_p))->addr)

void RotMatrixZYX(SVECTOR *arg0, MATRIX *arg1);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsSetLsMatrix(MATRIX *arg0);

/* US 0x800B1B58 */
void Fx_DrawChargeFire10(s32 arg0) {
    SVECTOR sv;
    SVECTOR sv2;
    s32 scr[8];
    MATRIX m;
    MATRIX lw;
    s32 z;
    s32 col;
    s32 sc;
    s32 age;
    s32 n;
    s16 idx;
    s16 base;
    s16 last;
    s32 i;
    s32 j;
    s32 s;
    s16 *pk;
    GsDOBJ2 *obj;
    GsOT *ot;
    BeamPart *e;
    POLY_FT4 *p;
    s32 w;
    s32 h;
    s32 len;

    idx = gActiveBuffer + arg0 * 2;
    obj = gFighterModels[arg0];
    if (gFxChargeTimer[arg0] == 0) {
        for (i = 0; i < 5; i++) {
            gChargeFireRingAges[arg0][i] = -1;
        }
    }
    for (i = 0; i < 5; i++) {
        if (gChargeFireRingAges[arg0][i] != -1) {
#ifndef VERSION_JP
            if (gFxPaused == 0)
#endif
            {
                gChargeFireRingAges[arg0][i]++;
            }
            if (gChargeFireRingAges[arg0][i] >= 16) {
                gChargeFireRingAges[arg0][i] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (gChargeFireLastFrame[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (i = 0; i < 7; i++) {
            if (gFxChargeTimer[arg0] == gChargeFireRingFrames[i]) {
                for (s = 0; s < 5; s++) {
                    if (gChargeFireRingAges[arg0][s] == -1) {
                        gChargeFireRingAges[arg0][s] = 0;
                        gChargeFireRingStarts[arg0][s] = gFxChargeTimer[arg0];
                        break;
                    }
                }
            }
        }
    }
    for (s = 0; s < 5; s++) {
        if (gChargeFireRingAges[arg0][s] == -1) {
            continue;
        }
        age = gFxChargeTimer[arg0] - gChargeFireRingStarts[arg0][s];
        n = age * 75 + 200;
        if (age < 8) {
            sv.vy = age * 175;
            sc = age * 16;
        } else {
            sv.vy = (16 - age) * 175;
            sc = (16 - age) * 16;
        }
        sv.vy = (16 - age) * 175 * 8 / 16;
        sv.vx = 0;
        sv.vz = n + sv.vy / 4;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = n;
        col = 0x2E000000 | (sc << 16) | (sc << 8) | sc;
        base = s * 8;
        last = base | 7;
        for (i = 7; i >= 0; i--) {
            scr[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            gFxRot.vx = 0;
            gFxRot.vy = (i * 512 + age * 64 + gFxChargeTimer[arg0] * 32) & 0xFFF;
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
            gte_ldv0(&sv);
            gte_rtps();
            gte_stsxy(&gChargeFireRingPrims[idx][base + i].x0);
            gChargeFireRingPrims[idx][i == 0 ? last : base + (i - 1)].x1 = gChargeFireRingPrims[idx][base + i].x0;
            gChargeFireRingPrims[idx][i == 0 ? last : base + (i - 1)].y1 = gChargeFireRingPrims[idx][base + i].y0;
            gte_stsz(&z);
            scr[i] += z;
            scr[i == 0 ? 7 : i - 1] += z;
            gte_ldv0(&sv2);
            gte_rtps();
            gte_stsxy(&gChargeFireRingPrims[idx][base + i].x2);
            gChargeFireRingPrims[idx][i == 0 ? last : base + (i - 1)].x3 = gChargeFireRingPrims[idx][base + i].x2;
            gChargeFireRingPrims[idx][i == 0 ? last : base + (i - 1)].y3 = gChargeFireRingPrims[idx][base + i].y2;
            gte_stsz(&z);
            scr[i] += z;
            scr[i == 0 ? 7 : i - 1] += z;
            *(u32 *)&gChargeFireRingPrims[idx][base + i].r0 = col;
        }
        for (i = 0; i < 8; i++) {
            z = scr[i] >> 8;
            if ((u32)z < 0x400) {
                setaddr(&gChargeFireRingPrims[idx][i + base], getaddr(&gOt1[gActiveBuffer].org[z]));
                setaddr(&gOt1[gActiveBuffer].org[z], PS1_LINK(&gChargeFireRingPrims[idx][i + base]));
                SMOOTH_PART(&gChargeFireRingPrims[idx][i + base], i + base, age);
            }
        }
    }
    m = gIdentityMatrix;
    obj->coord2->coord = m;
    obj->coord2->flg = 0;
    obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
    obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
    obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
    GsGetLw(obj->coord2, &lw);
    GsGetLs(obj->coord2, &lw);
    GsSetLsMatrix(&lw);
    for (i = 0; i < 30; i++) {
        e = &gChargeFireBeamParts[i];
        age = gFxChargeTimer[arg0] - e->unk0;
        len = e->unk1;
        if (age > 0 && age < len) {
            sv.vx = e->unk2;
            sv.vy = 1000 + age * 1500 / len;
            sv.vz = e->unk4;
            gte_ldv0(&sv);
            gte_rtps();
            gte_stsxy(&gChargeFireBeamPrims[idx][i].x0);
            gte_stsz(&z);
            w = 8000 / (z / 4 + 500);
            h = 32000 / (z / 4 + 500);
            gChargeFireBeamPrims[idx][i].x1 = gChargeFireBeamPrims[idx][i].x0 + w;
            gChargeFireBeamPrims[idx][i].y1 = gChargeFireBeamPrims[idx][i].y0;
            gChargeFireBeamPrims[idx][i].x2 = gChargeFireBeamPrims[idx][i].x0;
            gChargeFireBeamPrims[idx][i].y2 = gChargeFireBeamPrims[idx][i].y0 + h;
            gChargeFireBeamPrims[idx][i].x3 = gChargeFireBeamPrims[idx][i].x0 + w;
            gChargeFireBeamPrims[idx][i].y3 = gChargeFireBeamPrims[idx][i].y0 + h;
            sc = (len - age) * 100 / len;
            *(u32 *)&gChargeFireBeamPrims[idx][i].r0 = 0x2E000000 | (sc << 16) | (sc << 8) | sc;
            z >>= 6;
            if ((u32)z < 0x400) {
                setaddr(&gChargeFireBeamPrims[idx][i], getaddr(&gOt1[gActiveBuffer].org[z]));
                setaddr(&gOt1[gActiveBuffer].org[z], PS1_LINK(&gChargeFireBeamPrims[idx][i]));
                SMOOTH_PART(&gChargeFireBeamPrims[idx][i], 100 + i, age);
            }
        }
    }
#ifndef VERSION_JP
    gChargeFireLastFrame[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0)
#endif
    {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 0x25) {
#ifndef VERSION_JP
        gChargeFireLastFrame[arg0] = -1;
#endif
        gFxOn[11][arg0] = 0;
        gFxDone[11][arg0] = 1;
    }
}
