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
void ScaleMatrix(MATRIX *arg0, VECTOR *arg1);
void TransMatrix(MATRIX *arg0, VECTOR *arg1);
s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsSetLsMatrix(MATRIX *arg0);
void Fx_DrawRing8(SVECTOR *arg0, POLY_FT4 *arg1, s32 arg2);

/* US 0x800B31A0 */
void Fx_DrawChargeStorm10(s32 arg0) {
    VECTOR vec;
    MATRIX m;
    MATRIX lw;
    s32 z;
    s32 sz0;
    s32 sz1;
    s16 len;
    s16 idx;
    s16 base;
    SVECTOR *q;
    GsDOBJ2 *obj;
    s16 i;
    s16 j;
    s16 k;
    s16 w;
    s16 d;
    s16 fade;
    s32 t;
    s32 col;
    s32 ang;
    s16 sc2;
    s16 sc3;
    POLY_FT4 *p;
    s32 *scr;
    s16 fout;
    s16 fin;
    s16 peak;
    s16 tail;

    idx = gActiveBuffer + arg0 * 2;
    obj = gFighterModels[arg0];
    q = (SVECTOR *)PS1_ADDR(0x1F800020);
    scr = (s32 *)PS1_ADDR(0x1F800000);
    if (gFxChargeTimer[arg0] == 0) {
        for (i = 0; i < 8; i++) {
            gChargeStormArcSlots[arg0][i] = -1;
        }
        for (i = 0; i < 8; i++) {
            gChargeStormUprightSlots[arg0][i] = -1;
        }
    }
#ifdef VERSION_JP
    /* JP moves the age at the start, and it has no pause and no last-frame
       array. */
    if (++gFxChargeTimer[arg0] >= 0x25) {
        gFxOn[13][arg0] = 0;
        gFxDone[13][arg0] = 1;
    }
#endif
    for (j = 0; j < 8; j++) {
        if (gChargeStormArcSlots[arg0][j] != -1) {
            if ((s16)(gFxChargeTimer[arg0] - gChargeStormArcs[gChargeStormArcSlots[arg0][j]].unk0) >
                gChargeStormArcs[gChargeStormArcSlots[arg0][j]].unk1) {
                gChargeStormArcSlots[arg0][j] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (gChargeStormLastFrame[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (j = 0; j < 8; j++) {
            if (gFxChargeTimer[arg0] == gChargeStormArcs[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (gChargeStormArcSlots[arg0][i] == -1) {
                        gChargeStormArcSlots[arg0][i] = j;
                        break;
                    }
                }
            } else if (gFxChargeTimer[arg0] < gChargeStormArcs[j].unk0) {
                break;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        if (gChargeStormArcSlots[arg0][j] == -1) {
            continue;
        }
        k = gChargeStormArcSlots[arg0][j];
        base = j * 8;
        d = gFxChargeTimer[arg0] - gChargeStormArcs[k].unk0;
        fout = gChargeStormArcs[k].unk3;
        len = gChargeStormArcs[k].unk1;
        fin = gChargeStormArcs[k].unk2;
        w = gChargeStormArcs[k].unk4;
        if (d < fin) {
            fade = (d << 7) / fin;
        } else if (fout < d) {
            fade = ((len - d) << 7) / (len - fout);
        } else {
            fade = 0x80;
        }
        col = 0x2E000000 | (fade << 16) | (fade << 8) | fade;
        gFxRot.vy = (gChargeStormArcs[k].unkE + d * gChargeStormArcs[k].unkA) & 0xFFF;
        gFxRot.vx = gFxRot.vz = 0;
        RotMatrixZYX(&gFxRot, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
        ang = d * gChargeStormArcs[k].unkC + gChargeStormArcs[k].unk10;
        vec.vx = (w / 8 * rcos(ang)) / 4096;
        t = d * 50;
        vec.vy = gChargeStormArcs[k].unk6 + (gChargeStormArcs[k].unk4 * t) / 4096;
        vec.vz = (w / 8 * rsin(ang)) / 4096;
        TransMatrix(&obj->coord2->coord, &vec);
        gModelScale.vy = gModelScale.vx = gModelScale.vz =
            gChargeStormArcs[k].unk4 + (gChargeStormArcs[k].unk4 * d) / len;
        ScaleMatrix(&obj->coord2->coord, &gModelScale);
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        for (i = 0; i < 8; i++) {
            scr[i] = 0;
        }
        for (i = 0; i < 7; i++) {
            gte_ldv0(&gChargeStormArcVerts[2 * i + 1]);
            gte_rtps();
            gte_stsxy(&gChargeStormArcPrims[idx][i + base].x0);
            gte_stsz(&z);
            scr[i] += z;
            if (i != 0) {
                scr[i - 1] += z;
                gChargeStormArcPrims[idx][i + base - 1].x1 = gChargeStormArcPrims[idx][i + base].x0;
                gChargeStormArcPrims[idx][i + base - 1].y1 = gChargeStormArcPrims[idx][i + base].y0;
            }
            gte_ldv0(&gChargeStormArcVerts[2 * i]);
            gte_rtps();
            gte_stsxy(&gChargeStormArcPrims[idx][i + base].x2);
            gte_stsz(&z);
            scr[i] += z;
            if (i != 0) {
                scr[i - 1] += z;
                gChargeStormArcPrims[idx][i + base - 1].x3 = gChargeStormArcPrims[idx][i + base].x2;
                gChargeStormArcPrims[idx][i + base - 1].y3 = gChargeStormArcPrims[idx][i + base].y2;
            }
            *(u32 *)&gChargeStormArcPrims[idx][i + base].r0 = col;
        }
        gte_ldv0(&gChargeStormArcVerts[15]);
        gte_rtps();
        gte_stsxy(&gChargeStormArcPrims[idx][base + 6].x1);
        gte_stsz(&z);
        scr[6] += z;
        gte_ldv0(&gChargeStormArcVerts[14]);
        gte_rtps();
        gte_stsxy(&gChargeStormArcPrims[idx][base + 6].x3);
        gte_stsz(&z);
        scr[6] += z;
        *(u32 *)&gChargeStormArcPrims[idx][base + 6].r0 = col;
        for (i = 0; i < 7; i++) {
            z = scr[i] >> 8;
            if ((u32)z < 0x400) {
                setaddr(&gChargeStormArcPrims[idx][i + base], getaddr(&gOt1[gActiveBuffer].org[z]));
                setaddr(&gOt1[gActiveBuffer].org[z], PS1_LINK(&gChargeStormArcPrims[idx][i + base]));
                SMOOTH_PART(&gChargeStormArcPrims[idx][i + base], k * 8 + i, d);
            }
        }
    }
    for (j = 0; j < 8; j++) {
        if (gChargeStormUprightSlots[arg0][j] != -1) {
            if ((s16)(gFxChargeTimer[arg0] - gChargeStormUprightParts[gChargeStormUprightSlots[arg0][j]].unk0) >=
                gChargeStormUprightParts[gChargeStormUprightSlots[arg0][j]].unk1) {
                gChargeStormUprightSlots[arg0][j] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (gChargeStormLastFrame[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (j = 0; j < 0x20; j++) {
            if (gFxChargeTimer[arg0] == gChargeStormUprightParts[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (gChargeStormUprightSlots[arg0][i] == -1) {
                        gChargeStormUprightSlots[arg0][i] = j;
                        break;
                    }
                }
            } else if (gFxChargeTimer[arg0] < gChargeStormUprightParts[j].unk0) {
                break;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        k = gChargeStormUprightSlots[arg0][j];
        if (k == -1) {
            continue;
        }
        i = gFxChargeTimer[arg0] - gChargeStormUprightParts[k].unk0;
        sc3 = ((gChargeStormUprightParts[k].unk1 - i) << 7) / gChargeStormUprightParts[k].unk1;
        gFxRot.vx = 0;
        gFxRot.vy = gChargeStormUprightParts[k].unkE;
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
        q[0].vx = q[2].vx = gChargeStormUprightParts[k].unk4 / 2;
        q[1].vx = q[3].vx = -gChargeStormUprightParts[k].unk4 / 2;
        q[0].vy = q[1].vy = gChargeStormUprightParts[k].unk8 + gChargeStormUprightParts[k].unk6;
        q[2].vy = q[3].vy = gChargeStormUprightParts[k].unk8;
        q[0].vz = q[1].vz = gChargeStormUprightParts[k].unkA;
        q[2].vz = q[3].vz = gChargeStormUprightParts[k].unkC;
        gte_ldv3c(q);
        gte_rtpt();
        gte_stsxy3_ft4(&gChargeStormUprightPrims[idx][j]);
        gte_avsz3();
        gte_stsz(&sz0);
        gte_ldv0(&q[3]);
        gte_rtps();
        gte_stsxy(&gChargeStormUprightPrims[idx][j].x3);
        gte_stsz(&sz1);
        i = (i + gChargeStormUprightParts[k].unk3) % 5;
        p = &gChargeStormUprightPrims[idx][j];
        *(u16 *)&p->u0 = gStormUvFrames[i][3];
        *(u16 *)&p->u1 = gStormUvFrames[i][1];
        *(u16 *)&p->u2 = gStormUvFrames[i][2];
        *(u16 *)&p->u3 = gStormUvFrames[i][0];
        *(u32 *)&p->r0 = 0x2E000000 | (sc3 << 16) | (sc3 << 8) | sc3;
        z = (sz0 * 3 + sz1) / 256;
        if ((u32)z < 0x400) {
            setaddr(p, getaddr(&gOt1[gActiveBuffer].org[z]));
            setaddr(&gOt1[gActiveBuffer].org[z], PS1_LINK(p));
            SMOOTH_PART(p, 100 + k, 0);
        }
    }
    for (i = 0; i < 2; i++) {
        len = 0x13;
        d = gFxChargeTimer[arg0] - gChargeStormRingFrames[i];
        if (d >= 0 && d < len) {
            peak = 10;
            if (d < peak) {
                sc2 = (d << 12) / peak;
            } else {
                tail = 9;
                sc2 = ((len - d) << 12) / tail;
            }
            fade = ((len - d) * 100) / len;
            col = 0x2E000000 | (fade << 16) | (fade << 8) | fade;
            gFxRot.vx = 0;
            gFxRot.vy = d * 32;
            gFxRot.vz = 0;
            sc3 = (d << 12) / len;
            RotMatrixZYX(&gFxRot, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
            obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
            obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
            gModelScale.vy = sc2;
            gModelScale.vz = sc3;
            gModelScale.vx = sc3;
            ScaleMatrix(&obj->coord2->coord, &gModelScale);
            GsGetLw(obj->coord2, &lw);
            GsGetLs(obj->coord2, &lw);
            GsSetLsMatrix(&lw);
            SMOOTH_PLACE(34 + i, arg0, d);
            Fx_DrawRing8(gChargeStormRingVerts, &gChargeStormRingPrims[idx][i * 8], col);
        }
    }
#ifndef VERSION_JP
    gChargeStormLastFrame[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0) {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 0x25) {
        gChargeStormLastFrame[arg0] = -1;
        gFxOn[13][arg0] = 0;
        gFxDone[13][arg0] = 1;
    }
#endif
}
