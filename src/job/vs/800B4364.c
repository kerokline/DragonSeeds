#include "vs.h"
#include "gte.h"
#include "smooth.h"

/* 10 bytes. */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
} P_TAG;
#define setaddr(p, _link) (((P_TAG *)(p))->addr = (_link))
#define getaddr(p) ((u32)(((P_TAG *)(p))->addr))
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, PS1_LINK(p))

void SetRotMatrix(MATRIX *arg0);
void SetTransMatrix(MATRIX *arg0);
void RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);
void RotMatrixYXZ(SVECTOR *arg0, MATRIX *arg1);
void ScaleMatrix(MATRIX *arg0, VECTOR *arg1);
s32 ratan2(s32 arg0, s32 arg1);
void Square0(s32 *arg0, s32 *arg1);
s32 SquareRoot0(s32 arg0);
s32 rsin(s32 arg0);
s32 rcos(s32 arg0);
void GsGetLw(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsGetLs(GsCOORDINATE2 *arg0, MATRIX *arg1);
void GsSetLsMatrix(MATRIX *arg0);
void Fx_DrawRing8(SVECTOR *arg0, void *arg1, s32 arg2);
void Fx_DrawRing16(SVECTOR *arg0, void *arg1, s32 arg2);
void Fx_DrawMeshFlat(s16 n, SVECTOR *v, s16 ntri, void *tri, void *tp, s16 nquad, void *quad,
                   void *qp, u8 r, u8 g, u8 b);
void Fx_DrawBeamMesh(s16 n, SVECTOR *verts, s16 ntri, void *tri, void *tp, s16 nquad, void *quad,
                   void *qp, u8 r, u8 g, u8 b, s32 h, s32 h2);

/* US 0x800B4364 */
void Fx_DrawShotLarge(s32 i, s32 k, s32 n) {
    s16 xy[2];
    SVECTOR q[4];
    SVECTOR sv;
    s32 vec[3];
    s32 sq[3];
    VECTOR scale;
    VECTOR tr0;
    VECTOR trA;
    VECTOR trB;
    VECTOR trC;
    MATRIX mD8;
    MATRIX mF8;
    MATRIX m118;
    MATRIX lw;
    s32 flag;
    s32 z;
    s32 sz0;
    s32 sz1;
    s16 idx;
    s16 sc170;
    s16 cnt;
    s16 dist;
    s32 ang;
    s16 o;
    s32 r;
    s16 len;
    u16 s2;
    s16 u;
    s32 w;
    u16 s3;
    u16 s4;
    s16 hh;
    s16 j;
    s32 fp;
    s16 t3;
    s32 d1, d2, d3, dz, t1, t2, c1, c4;
    s16 ix;
    s32 sc;
    s16 sx;
    s32 col;
    s32 stv;
    u16 tval;
    u16 st;
    s32 az;
    GsDOBJ2 *obj;
    SVECTOR *pos;
    Mesh *e;
    POLY_FT4 *p;
    Rec14 *tab;
    Rec14 *rc;
    Rec10 *rd;

    idx = gActiveBuffer + i * 2;
    o = i ^ 1;
    r = SHOT_LARGE_REACH(n);
    if (gShotFrame[i] == 0) {
        gShotReturnHitFrame[i] = 0;
        gShotHitFrame[i] = 0;
        gShotReturning[i] = 0;
        gShotReturnFrame[i] = 0;
        gShotLength[i] = (gFxOn[k][i] == 1) ? 13 : 10;
        gShotStartPos[i].vx = gModelShotPos[i].vx;
        gShotStartPos[i].vy = gModelShotPos[i].vy;
        gShotStartPos[i].vz = gModelShotPos[i].vz;
    } else if (gShotFrame[i] == 26) {
        gShotStartPos[i].vx = -gModelReflectorPos[o].vx;
        gShotStartPos[i].vy = gModelReflectorPos[o].vy;
        gShotStartPos[i].vz = gModelReflectorPos[o].vz;
    }
    tval = gShotLargeDistances[gBattleState[2]];
    if (gFxOn[k][i] == 1) {
        vec[0] = -gModelHitPos[o].vx - gShotStartPos[i].vx;
        obj = gFighterModels[i];
        vec[1] = gModelHitPos[o].vy - gShotStartPos[i].vy;
        dz = (s16)tval - gModelHitPos[o].vz - gShotStartPos[i].vz;
    } else if (gShotReturning[i] == 0) {
        vec[0] = gModelReflectorPos[o].vx - gShotStartPos[i].vx;
        obj = gFighterModels[i];
        vec[1] = gModelReflectorPos[o].vy - gShotStartPos[i].vy;
        dz = (s16)tval - gModelReflectorPos[o].vz - gShotStartPos[i].vz;
    } else {
        vec[0] = -gModelHitPos[i].vx - gShotStartPos[i].vx;
        obj = gFighterModels[o];
        vec[1] = gModelHitPos[i].vy - gShotStartPos[i].vy;
        dz = (s16)tval - gShotStartPos[i].vz - gModelHitPos[i].vz;
    }
    if (dz < 0) {
        vec[2] = -dz;
    } else {
        vec[2] = dz;
    }
    sc170 = 0x1000;
    ang = ratan2(vec[0], vec[2]);
    fp = -ratan2(vec[1], vec[2]);
    Square0(vec, sq);
    dist = SquareRoot0(sq[0] + sq[1] + sq[2]);
    gFxRot.vz = 0;
    gFxRot.vy = ang;
    gFxRot.vx = fp;
    RotMatrixYXZ(&gFxRot, &mD8);
    az = gShotFrame[i] << 7;
    gFxRot.vy = ang;
    gFxRot.vx = fp;
    gFxRot.vz = az;
    RotMatrixYXZ(&gFxRot, &mF8);
    s3 = SHOT_LARGE_COLOR(n);
    s4 = SHOT_LARGE_COLOR2(n);
    if (gFxOn[k][i] == 2) {
        stv = gShotFrame[i];
        st = gShotFrame[i];
        if (stv >= 10) {
            if (stv < 26) {
                sc170 = (26 - stv) << 8;
                s2 = 10;
                s4 = ((s16)s4 * (26 - stv)) / 16;
            } else if (stv >= 37) {
                s4 = ((s16)s4 * (43 - stv)) / 10;
                s3 = ((s16)s3 * (43 - stv)) / 10;
                s2 = 10;
            } else {
                s2 = st - 26;
            }
        } else {
            s2 = st;
        }
    } else if (gFxOn[k][i] == 4) {
        stv = gShotFrame[i];
        st = gShotFrame[i];
        if (stv >= 10) {
            s4 = ((s16)s4 * (16 - stv)) / 6;
            s3 = ((s16)s3 * (16 - stv)) / 6;
            s2 = 10;
        } else {
            s2 = st;
        }
    } else {
        stv = gShotFrame[i];
        st = gShotFrame[i];
        if (stv >= 13) {
            s4 = ((s16)s4 * (19 - stv)) / 6;
            s3 = ((s16)s3 * (19 - stv)) / 6;
            s2 = 13;
        } else {
            s2 = st;
        }
    }
    if (gFxOn[k][i] == 4) {
        len = ((dist - r - r * sc170 / 4096) * (s16)s2) / gShotLength[i] + r;
    } else if (gFxOn[k][i] == 2 && gShotReturning[i] == 0) {
        len = ((dist - r - r * sc170 / 4096) * (s16)s2) / gShotLength[i] + r;
    } else {
        len = ((dist - r) * (s16)s2) / gShotLength[i] + r;
    }

    /* The main part: n < 6. */
    if (n < 6) {
        sx = gShotFrame[i];
        SetRotMatrix(&mF8);
        SetTransMatrix(&gZeroTransMatrix);
        sv.vx = sv.vy = 0;
        sv.vz = len;
        RotTrans(&sv, &tr0, &flag);
        gFxRot.vy = ang + 0x800;
        gFxRot.vx = -fp;
        az = sx << 7;
        gFxRot.vz = az;
        RotMatrixYXZ(&gFxRot, &m118);
        m118.t[0] = gShotStartPos[i].vx + tr0.vx;
        m118.t[1] = gShotStartPos[i].vy + tr0.vy;
        m118.t[2] = gShotStartPos[i].vz + tr0.vz;
        scale.vx = scale.vy = gShotLargeScales[n];
        scale.vz = gShotLargeScales[n] * sc170 / 4096;
        ScaleMatrix(&m118, &scale);
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        e = &gShotLargeMeshes[n];
        SMOOTH_PLACE(36 + 64 * gShotReturning[i], i, 0);
        Fx_DrawMeshFlat(*e->pn, e->v, *e->pt, e->tri, e->tp[idx], *e->pq, e->quad, MESH_QP(e, idx), s3,
                      s3, s3);
        if (n < 3) {
            gte_ldv0(&gShotLargeOrigin);
            gte_rtps();
            gte_stsxy(xy);
            gte_stsz(&z);
            d1 = (sc170 * 50000 / 4096) / (z / 4 + 500);
            p = gShotGlowPrims[idx];
            p->x0 = xy[0] - d1;
            p->y0 = xy[1] - d1;
            p->x1 = xy[0] + d1;
            p->y1 = xy[1] - d1;
            p->x2 = xy[0] - d1;
            p->y2 = xy[1] + d1;
            p->x3 = xy[0] + d1;
            p->y3 = xy[1] + d1;
            c1 = (s16)s3;
            if (n != 0) {
                c1 <<= 1;
            }
            p->r0 = p->g0 = p->b0 = c1;
            z = z >> 6;
            if ((u32)z < 0x400) {
                addPrim(&gOt1[gActiveBuffer].org[z], p);
                SMOOTH_PART(p, 900, 0);
                
            }
        }
    }
    if (n < 3) {
        s32 rz = gShotFrame[i] << 7;

        gFxRot.vy = ang + 0x800;
        gFxRot.vx = -fp;
        gFxRot.vz = rz;
        RotMatrixYXZ(&gFxRot, &m118);
        m118.t[0] = gShotStartPos[i].vx;
        m118.t[1] = gShotStartPos[i].vy;
        m118.t[2] = gShotStartPos[i].vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        if (gFxOn[k][i] == 2 && gShotReturning[i] == 0) {
            hh = ((dist - r * 2) * (s16)s2) / gShotLength[i] - 600;
        } else {
            hh = len - r - 600;
        }
        SMOOTH_PLACE(37 + 64 * gShotReturning[i], i, 0);
        Fx_DrawBeamMesh(gShotBeamVertCount, gShotBeamVerts, gShotBeamTriCount, gShotBeamTris, gShotBeamTriPrims[idx], gShotBeamQuadCount,
                      gShotBeamQuads, gShotBeamQuadPrims[idx], s4, s4, s4, hh, 0);
    }
    if (n == 5) {
        /* Not used: this block does not turn the mesh as the block above does.
         * Retail still has the i * 2 of this load before the calls. */
        s32 rz = gShotFrame[i] << 7;

        m118 = mF8;
        SetRotMatrix(&m118);
        SetTransMatrix(&gZeroTransMatrix);
        if (gFxOn[k][i] == 2 && gShotReturning[i] == 0) {
            sv.vz = ((dist - r * 2) * (s16)s2) / gShotLength[i] + r;
        } else {
            sv.vz = len;
        }
        sv.vx = sv.vy = 0;
        RotTrans(&sv, &tr0, &flag);
        m118.t[0] = gShotStartPos[i].vx + tr0.vx;
        m118.t[1] = gShotStartPos[i].vy + tr0.vy;
        m118.t[2] = gShotStartPos[i].vz + tr0.vz;
        scale.vx = scale.vy = scale.vz = 0x2000;
        ScaleMatrix(&m118, &scale);
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        SMOOTH_PLACE(38 + 64 * gShotReturning[i], i, 0);
        Fx_DrawMeshFlat(gShotStormBallVertCount, gShotStormBallVerts, gShotStormBallTriCount, gShotStormBallTris, gShotStormBallTriPrims[idx], gShotStormBallQuadCount,
                      gShotStormBallQuads, gShotStormBallQuadPrims[idx], s4, s4, s4);
    }
    if (n >= 3 && n < 6) {
        m118 = mF8;
        scale.vx = scale.vy = 0x1000;
        scale.vz = (s16)len - gShotLargeInsets[n - 3] * sc170 / 4096;
        ScaleMatrix(&m118, &scale);
        m118.t[0] = gShotStartPos[i].vx;
        m118.t[1] = gShotStartPos[i].vy;
        m118.t[2] = gShotStartPos[i].vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        col = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
        SMOOTH_PLACE(39 + 64 * gShotReturning[i], i, 0);
        Fx_DrawRing8(gShotSmallRingVerts, gShotSmallRingPrims[idx], col);
    }
    if (n >= 3 && n < 5) {
        SetRotMatrix(&mD8);
        SetTransMatrix(&gZeroTransMatrix);
        sv.vx = sv.vy = 0;
        sv.vz = len;
        RotTrans(&sv, &trA, &flag);
        if (n == 3) {
            sv.vx = sv.vy = 0;
            sv.vz = len - 0x5C;
            RotTrans(&sv, &trB, &flag);
            sv.vx = sv.vy = 0;
            sv.vz = len - 0xAC;
            RotTrans(&sv, &trC, &flag);
        }
        m118 = mF8;
        pos = &gShotStartPos[i];
        m118.t[0] = pos->vx + trA.vx;
        m118.t[1] = pos->vy + trA.vy;
        m118.t[2] = pos->vz + trA.vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        if (n == 3) {
            col = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
            SMOOTH_PLACE(40 + 64 * gShotReturning[i], i, 0);
            Fx_DrawRing16(gShotFireLargeRingVerts1, gShotLargeRingPrims1[idx], col);
            m118.t[0] = pos->vx + trB.vx;
            m118.t[1] = pos->vy + trB.vy;
            m118.t[2] = pos->vz + trB.vz;
            obj->coord2->coord = m118;
            obj->coord2->flg = 0;
            GsGetLw(obj->coord2, &lw);
            GsGetLs(obj->coord2, &lw);
            GsSetLsMatrix(&lw);
            SMOOTH_PLACE(41 + 64 * gShotReturning[i], i, 0);
            Fx_DrawRing8(gShotFireLargeRingVerts2, gShotLargeRingPrims2[idx], col);
            m118.t[0] = pos->vx + trC.vx;
            m118.t[1] = pos->vy + trC.vy;
            m118.t[2] = pos->vz + trC.vz;
            obj->coord2->coord = m118;
            obj->coord2->flg = 0;
            GsGetLw(obj->coord2, &lw);
            GsGetLs(obj->coord2, &lw);
            GsSetLsMatrix(&lw);
            SMOOTH_PLACE(42 + 64 * gShotReturning[i], i, 0);
            Fx_DrawRing8(gShotFireLargeRingVerts3, gShotLargeRingPrims3[idx], col);
        } else {
            col = 0x2E000000 | ((s16)s4 << 16) | ((s16)s4 << 8) | (s16)s4;
            SMOOTH_PLACE(40 + 64 * gShotReturning[i], i, 0);
            Fx_DrawRing8(gShotAquaLargeRingVerts1, gShotLargeRingPrims1[idx], col);
            SMOOTH_PLACE(41 + 64 * gShotReturning[i], i, 0);
            Fx_DrawRing8(gShotAquaLargeRingVerts2, gShotLargeRingPrims2[idx], col);
        }
    }

    /* Ring parts (loop 1). */
    SMOOTH_PLACE(43 + 64 * gShotReturning[i], i, 0);
    if (gShotStormPartCounts[n] != 0) {
        cnt = gShotStormPartCounts[n];
        if (n == 2) {
            tab = gShotStorm10Parts;
        } else if (n == 5) {
            tab = gShotStormLargeParts;
        } else {
            tab = gShotStorm9Parts;
        }
        m118 = mD8;
        m118.t[0] = gShotStartPos[i].vx;
        m118.t[1] = gShotStartPos[i].vy;
        m118.t[2] = gShotStartPos[i].vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        for (j = 0; j < cnt; j++) {
            s16 st1;

            st1 = gShotFrame[i];
            u = st1;
            if (st1 >= 27) {
                u -= 26;
            }
            t3 = tab[j].b1;
            t1 = (s16)(u - tab[j].b0 * gShotLength[i] / 13);
            if (t1 >= 0 && t1 < t3) {
                s3 = ((t3 - t1) << 7) / t3;
                p = &gShotStormPrims[idx][j];
                q[0].vx = q[1].vx = (tab[j].e8 + tab[j].eC) * rcos(tab[j].eA) / 4096;
                q[2].vx = q[3].vx = tab[j].e8 * rcos(tab[j].eA) / 4096;
                q[0].vy = q[1].vy = (tab[j].e8 + tab[j].eC) * rsin(tab[j].eA) / 4096;
                q[2].vy = q[3].vy = tab[j].e8 * rsin(tab[j].eA) / 4096;
                q[0].vz = q[2].vz = (dist * tab[j].e4) / 4096 - tab[j].e6;
                q[1].vz = q[3].vz = (dist * tab[j].e4) / 4096;
                gte_ldv3c(q);
                gte_rtpt();
                gte_stsxy3_ft4(p);
                gte_avsz3();
                gte_stsz(&sz0);
                gte_ldv0(&q[3]);
                gte_rtps();
                gte_stsxy(&p->x3);
                gte_stsz(&sz1);
                ix = (t1 + tab[j].b3) % 5;
                *(u16 *)&p->u0 = gStormUvFrames[ix][0];
                *(u16 *)&p->u1 = gStormUvFrames[ix][1];
                *(u16 *)&p->u2 = gStormUvFrames[ix][2];
                *(u16 *)&p->u3 = gStormUvFrames[ix][3];
                c4 = (s16)s3;
                *(u32 *)&p->r0 = 0x2E000000 | (c4 << 16) | (c4 << 8) | c4;
                z = (sz0 * 3 + sz1) / 256;
                if ((u32)z < 0x400) {
                    addPrim(&gOt1[gActiveBuffer].org[z], p);
                    SMOOTH_PART(p, j, t1);
                    
                }
            }
        }
    }

    /* Parts (loop 2). */
    SMOOTH_PLACE(44 + 64 * gShotReturning[i], i, 0);
    if (n - 6 < 2U || (n == 8 && gShotFrame[i] < 36)) {
        s16 st2;

        gShot9CurPuffs = gShot9PuffTables[n - 6];
        st2 = gShotFrame[i];
        u = st2;
        cnt = gShot9PuffCounts[n - 6];
        if (st2 >= 27) {
            u -= 26;
        }
        m118 = mD8;
        m118.t[0] = gShotStartPos[i].vx;
        m118.t[1] = gShotStartPos[i].vy;
        m118.t[2] = gShotStartPos[i].vz;
        obj->coord2->coord = m118;
        obj->coord2->flg = 0;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        for (j = 0; j < cnt; j++) {
            s16 t0;
            s32 a2;
            sx = u - (gShot9CurPuffs[j].b0 * gShotLength[i]) / 128;
            if (gShotReturning[i] != 0) {
                t3 = (s16)gShot9CurPuffs[j].b2 / 8;
                t0 = gShot9CurPuffs[j].b1 * 10 / 128;
            } else {
                t3 = gShot9PuffLives[gFxOn[k][i] - 1] * gShot9CurPuffs[j].b2 / 128;
                t0 = gShot9PuffFades[gFxOn[k][i] - 1] * gShot9CurPuffs[j].b1 / 128;
            }
            if (sx >= 0 && sx <= t3) {
                p = &gShot9PuffPrims[idx][j];
                sv.vx = gShot9CurPuffs[j].b6;
                if (gFxOn[k][i] == 1 || gShotReturning[i] == 1) {
                    sv.vz = (dist * gShot9CurPuffs[j].e4) / 4096;
                } else {
                    sv.vz = ((dist - gShot9CurPuffs[j].b8 * 2) * gShot9CurPuffs[j].e4) / 4096;
                }
                if (sx < t0) {
                    sv.vy = gShot9CurPuffs[j].b7;
                    sc = 0x1000;
                    p->r0 = p->g0 = p->b0 = 0x80;
                } else {
                    s32 q;
                    q = ((t3 - sx) << 7) / (t3 - t0);
                    sv.vy = gShot9CurPuffs[j].b7 + gShot9CurPuffs[j].b9 * (sx - t0);
                    sc = 0x1000 - ((sx - t0) << 7);
                    p->r0 = p->g0 = p->b0 = q;
                }
                gte_ldv0(&sv);
                gte_rtps();
                gte_stsxy(xy);
                gte_stsz(&z);
                a2 = (gShot9CurPuffs[j].b8 * 500) / (z / 4 + 500);
                if (n == 6) {
                    d2 = ((s16)a2 * sc) / 4096;
                    p->x0 = xy[0] - (s16)d2 / 2;
                    p->x1 = xy[0] + (s16)d2 / 2;
                    p->y0 = xy[1] - d2;
                    p->y1 = xy[1] - d2;
                    p->x2 = xy[0] - d2;
                    p->y2 = xy[1] + d2;
                    p->x3 = xy[0] + d2;
                    p->y3 = xy[1] + d2;
                    ix = (sx + gShot9CurPuffs[j].b3) % 8;
                    p->clut = 0x3C1C;
                    p->tpage = 0x27;
                    *(u16 *)&p->u0 = gFireUvFrames[ix][0];
                    *(u16 *)&p->u1 = gFireUvFrames[ix][1];
                    *(u16 *)&p->u2 = gFireUvFrames[ix][2];
                    *(u16 *)&p->u3 = gFireUvFrames[ix][3];
                } else if (n == 7) {
                    p->x0 = xy[0] - a2;
                    p->x1 = xy[0] + a2;
                    p->y0 = xy[1] - a2;
                    p->y1 = xy[1] - a2;
                    p->x2 = xy[0] - a2;
                    p->y2 = xy[1] + a2;
                    p->x3 = xy[0] + a2;
                    p->y3 = xy[1] + a2;
                    ix = (sx + gShot9CurPuffs[j].b3) % 8;
                    *(u16 *)&p->u0 = gAquaUvFrames[ix][2];
                    *(u16 *)&p->u1 = gAquaUvFrames[ix][3];
                    *(u16 *)&p->u2 = gAquaUvFrames[ix][0];
                    *(u16 *)&p->u3 = gAquaUvFrames[ix][1];
                } else {
                    p->x0 = xy[0] - a2;
                    p->x1 = xy[0] + a2;
                    p->y0 = xy[1] - a2;
                    p->y1 = xy[1] - a2;
                    p->x2 = xy[0] - a2;
                    p->y2 = xy[1] + a2;
                    p->x3 = xy[0] + a2;
                    p->y3 = xy[1] + a2;
                    ix = (sx * 7 + gShot9CurPuffs[j].b3) % 5;
                    *(u16 *)&p->u0 = gStormUvFrames[ix][1];
                    *(u16 *)&p->u1 = gStormUvFrames[ix][3];
                    *(u16 *)&p->u2 = gStormUvFrames[ix][0];
                    *(u16 *)&p->u3 = gStormUvFrames[ix][2];
                }
                z = z >> 6;
                if (gFxOn[k][i] == 1 || (gFxOn[k][i] == 2 && gShotFrame[i] >= 27)) {
                    if (z > 10) {
                        z -= 10;
                    }
                }
                if ((u32)z < 0x400) {
                    addPrim(&gOt1[gActiveBuffer].org[z], p);
                    SMOOTH_PART(p, j, sx);
                    
                }
            }
        }
    }

    /* Rings (loop 3). */
    if (n < 6) {
        for (j = 0; j < 3; j++) {
            sx = (u16)gShotFrame[i] - (gShotFrame[i] < 26 ? gShotLargeRingTimes[j][0] : (s16)(gShotLargeRingTimes[j][0] + 26));
            t3 = gShotLargeRingTimes[j][1];
            w = sx;
            if (w >= 0 && w < t3) {
                SetRotMatrix(&mD8);
                SetTransMatrix(&gZeroTransMatrix);
                sv.vx = sv.vy = 0;
                sv.vz = (dist * gShotLargeRingTimes[j][0]) / gShotLength[i];
                RotTrans(&sv, &tr0, &flag);
                d3 = (w * 3 * 2048) / t3;
                m118 = mD8;
                scale.vz = 0x1000;
                scale.vx = scale.vy = d3 + 0x1000;
                ScaleMatrix(&m118, &scale);
                m118.t[0] = gShotStartPos[i].vx + tr0.vx;
                m118.t[1] = gShotStartPos[i].vy + tr0.vy;
                m118.t[2] = gShotStartPos[i].vz + tr0.vz;
                obj->coord2->coord = m118;
                obj->coord2->flg = 0;
                GsGetLw(obj->coord2, &lw);
                GsGetLs(obj->coord2, &lw);
                GsSetLsMatrix(&lw);
                {
                    s32 w1 = gShotLargeRingColors[n][1] * (t3 - w) / t3;
                    s32 w2 = gShotLargeRingColors[n][2] * (t3 - w) / t3;
                    s32 w0 = gShotLargeRingColors[n][0] * (t3 - w) / t3;
                    col = 0x2E000000 | (w2 << 16) | (w1 << 8) | w0;
                }
                SMOOTH_PLACE(45 + j + 64 * gShotReturning[i], i, w);
                Fx_DrawRing16(gShotRingVerts, (u8 *)gShotRingPrims[idx] + j * 640, col);
            }
        }
    }

#ifndef VERSION_JP
    /* JP does not test the pause. */
    if (gFxPaused == 0)
#endif
    {
        gShotFrame[i]++;
    }
    if (gShotFrame[i] >= gShotLargeEndFrames[gFxOn[k][i]]) {
        gFxOn[k][i] = 0;
        gFxDone[k][i] = 1;
    }
    if (gShotFrame[i] >= 26) {
        gShotReturning[i] = 1;
    }
}
