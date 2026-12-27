#include "vs.h"
#include "gte.h"
#include "smooth.h"

/*
 * US JOB/VS.X 0x8009FCE0, JP 0x8009E11C: draws the effects of one fighter
 * (docs/vs-split.md).
 *
 * One function: US 12,386 instructions, frame 0x310; JP 12,011
 * instructions, frame 0x2E0. A setup part, then 27
 * effect blocks. Block k runs when gFxOn[k][i] is not 0.
 *
 * US frame (measured from the retail offsets, see drafts/notes/r8-vs.md):
 *   0x010 MATRIX  ls      (GsGetLw / GsGetLs output)
 *   0x030 MATRIX  rot     (RotMatrixZYX / ScaleMatrix output, copied to coord)
 *   0x050 s16     big[2]  (its initializer is the memset call; indexed by i)
 *   0x058 Tbl30   tblA    (copy of a 0x30-byte .rodata table)
 *   0x088 Tbl30   tblB    (copy of a 0x30-byte .rodata table)
 *   0x0B8 DVECTOR ring[34]    (effect 14) screen xy from gte_stsxy3c,
 *                              4 bytes for each point
 *   0x140 s32     ringxy[34]  (effect 14) holds the depth (SZ) values
 *                              from gte_stsz3c, despite the name
 *   0x1C8 SVECTOR v15a        (effect 15)
 *   0x1D0 SVECTOR v15b        (effect 15)
 *   0x1D8 SVECTOR v16         (effect 16)
 *   0x1E0 SVECTOR v17         (effect 17)
 *   0x1E8 s32     otz         (scalar; its slot is made when effect 1
 *                              takes its address for gte_stszotz)
 *   0x1F0-0x2E4  reload spill slots (i at 0x1F0, see the notes)
 *   0x2E8-0x30C  $s0-$s7, $fp, $ra
 *
 * On JP, otz is at 0x0B8, and the arrays of effects 14 to 17 follow it from
 * 0x0C0 to 0x1EF. The JP spill slots start at 0x1F0, as on US. The arrays
 * are local to their effect blocks: this gives the order of each disc.
 *
 * The array and struct locals get their slots in declaration order, so
 * keep the order of the declarations below.
 */

/* PsyQ libgte/libgs layouts. */
typedef struct {
    u32 w[14];
} PrimWords;

/*
 * The start values of the two local tables, tblA and tblB. They are game data,
 * so src/job/vs/data_files.c defines them as two objects (docs/native-data.md).
 * PS1 build: the values are an initializer, and the compiler puts them in the
 * .rodata of this file (US 0x8009D718 and 0x8009D748, JP 0x8009BB38 and
 * 0x8009BB68). Native build: a copy of the loaded object.
 */
#ifdef PSX
#if !__has_include("job/vs/data_files.h")
#error "The values are not in build/<version>/gen/. They come from your disc. Run make (docs/native-data.md)."
#endif
#include "job/vs/data_files.h"
#define LOCAL_TABLE(name) name##_VALUE
#else
#define LOCAL_TABLE(name) name
#endif

/* PSY-Q P_TAG and addPrim: the bit fields give the 0xFF000000 and
 * 0xFFFFFF masks of the retail code. */
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _link) (((P_TAG *)(_p0))->addr = (_link))
#define getaddr(_p) (((P_TAG *)(_p))->addr)
#define addPrim(_ot, _p) setaddr(_p, getaddr(_ot)), setaddr(_ot, PS1_LINK(_p))

void Model_SetObjPos(GsDOBJ2 *obj, s32 x, s32 y, s32 z);
void Fx_DrawChargeFire10(PS1_PARAM(s16, s32) arg0);
void Fx_DrawChargeAqua10(PS1_PARAM(s16, s32) arg0);
void Fx_DrawChargeStorm10(PS1_PARAM(s16, s32) arg0);
void Fx_DrawShotLarge(s32 arg0, s32 arg1, s32 arg2);
void Fx_DrawAuraMotes(s16 arg0);
void Fx_DrawCriticalArcs(PS1_PARAM(s16, s32) arg0);
void Fx_DrawVirtualRing(void);

#ifdef VERSION_JP
#define NOT_PAUSED 1 /* JP has no pause test here */
#else
#define NOT_PAUSED (gFxPaused == 0)
#endif
/*
 * Four values are in a different shared variable on each disc: the radius
 * in the third loop of effect 2, a radius in two loops of effect 5, and the
 * loop counter of effect 16. This changes registers only. No one variable
 * matches on both discs (docs/refactor-targets.md).
 */
#ifdef VERSION_JP
#define R_2D W
#define R_5A W
#define R_5B SX
#define N_16A LM2
#else
#define R_2D PX
#define R_5A PX
#define R_5B PX
#define N_16A N
#endif

MATRIX *RotMatrixZYX(SVECTOR *r, MATRIX *m);
MATRIX *ScaleMatrix(MATRIX *m, VECTOR *v);
void GsGetLw(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLightMatrix(MATRIX *m);
void GsGetLs(GsCOORDINATE2 *c, MATRIX *m);
void GsSetLsMatrix(MATRIX *m);
void GsSortObject4(GsDOBJ2 *obj, void *ot, s32 shift, s32 *work);

void GsSortPoly(void *arg0, void *arg1, u16 arg2);
void Fx_DrawRing8(SVECTOR *arg0, POLY_FT4 *arg1, s32 arg2);

/* US 0x8009FCE0 */
void Fx_DrawFighterEffects(s16 i) {
    MATRIX ls;
    MATRIX rot;
    s16 big[2] = {0, 0};
    Tbl30 tblA = LOCAL_TABLE(gStormArcShapesMedium);
    Tbl30 tblB = LOCAL_TABLE(gStormArcShapesSmall);
    s32 otz;
    u16 other;
    u16 depth;
    GsDOBJ2 *obj;
    s16 tx;
    s16 ty;
    s16 tz;
    s16 dy;
    s16 dz;
    s16 u238;
    s16 u240;
    s16 u248;
    s16 u250;
    s16 u258;
    s16 u260;
    s16 u268;
    s16 n;
    s16 t;
    s16 k;
    s32 a;
    s32 b;
    s32 c;
    s32 x;
    s32 y;
    s32 f;
    s32 g;
    POLY_FT4 *p;
    s16 w;
    s16 px;
    s16 py;
    s16 z;
    s16 r;
    s32 tm;
    s32 sc;
    /* BEGIN E1 LOCALS */
    s16 lim;
    s16 sx;
    s16 sy;
    s16 sz;
    s16 d;
    s32 cg;
    /* END E1 LOCALS */
    /* BEGIN E2 LOCALS */
    s16 e2ang;
    s16 e2sin;
    s16 e2cos;
    s32 e2rad;
    POLY_GT4 *e2gt;
    s32 e2s;
    s32 e2c;
    s16 e2n;
    /* END E2 LOCALS */
    /* BEGIN E4 LOCALS */
    /* END E4 LOCALS */
    /* BEGIN E5 LOCALS */
    s16 za;
    s16 zb;
    s16 q0;
    s16 q1;
    s16 q2;
    s16 q3;
    s16 *q;
    /* END E5 LOCALS */
    /* BEGIN E6 LOCALS */
    u16 e6f;
    s16 e6x;
    s16 e6y;
    s16 e6z;
    s16 e6v;
    u8 e6c;
    /* END E6 LOCALS */
/* BEGIN E10 LOCALS */
    s16 qx;
    s16 qx1;
    s16 qy;
/* END E10 LOCALS */
    /* BEGIN E14 LOCALS */
    s16 e14idx;
    s16 e14j;
    s16 e14m;
    s16 e14c;
    s16 e14c2;
    s32 e14len;
    s32 e14z;
    POLY_FT3 *e14p3;
    s32 e14col;
    /* END E14 LOCALS */
/* BEGIN E15 LOCALS */
    GsDOBJ2 *mdl;
    s16 buf;
    s32 e15d;
/* END E15 LOCALS */
/* BEGIN E16 LOCALS */
/* END E16 LOCALS */
/* BEGIN E17 LOCALS */
    E17Part *e;
/* END E17 LOCALS */

    s16 K;
    s16 T;
    s16 Z;
    s16 LIM;
    s16 LM2;
    s16 SZ;
    s16 N;
    s16 N2;
    s16 SY;
    s32 A;
    s16 C;
    s32 B;
    s16 ZP;
    s16 SX;
    s16 KS;
    s16 r_10c;
    s16 w_3a;
    s16 Q;
    s16 PX;
    s16 W;

    /* Setup: 0x8009FCE0-0x8009FF24 */
    SZ = 0;
    tz = 0;
    ty = 0;
    tx = 0;
    u258 = 0;
    u240 = 0;
    u268 = 0;
    u248 = 0;
    u238 = 0;
    u250 = 0;
    u260 = 0;
    gFxBufferSet = gActiveBuffer + i * 2;
#ifndef VERSION_JP
    gFxPaused = gBattleFlags & 0x100000;
#endif
    if (i == 0) {
        obj = gFighterModels[0];
        other = 1;
    } else {
        other = 0;
        obj = gFighterModels[1];
    }
    depth = 0x8FC;
    if (gBattleState[2] == 1) {
        depth = 0xAF0;
    } else if (gBattleState[2] == 2) {
        depth = 0xCE4;
    }

    /* BEGIN E1 BODY */
    SMOOTH_PLACE(1, i, 0);
    if (gFxOn[1][i] != 0) {
        s32 a_1b;
        s32 a_1c;
        s16 w_1a;
        s16 r_1a;
        POLY_FT4 *p_1a;
        s16 d_1a;
        s16 r_1b;
        s16 r_1c;
        s16 py_1b;
        s16 py_1c;
        POLY_FT4 *p_1b;
        if (gFxSizeClass[i] == 2) {
            if (gFxDone[21][i] == 0 && gFxOn[21][i] == 0) {
                gFxOn[21][i] = gFxOn[1][i];
            } else if (gFxDone[21][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[1][i] = 0;
                gFxDone[1][i] = 1;
            }
        } else if (gFxSizeClass[i] == 3) {
            if (gFxDone[18][i] == 0 && gFxOn[18][i] == 0) {
                gFxOn[18][i] = gFxOn[1][i];
            } else if (gFxDone[18][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[1][i] = 0;
                gFxDone[1][i] = 1;
            }
        } else if (gFxSizeClass[i] == 4) {
            if (gFxDone[24][i] == 0 && gFxOn[24][i] == 0) {
                gFxOn[24][i] = gFxOn[1][i];
            } else if (gFxDone[24][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[1][i] = 0;
                gFxDone[1][i] = 1;
            }
        } else {
            if (gShotFrame[i] == 0) {
                if (gFxSizeClass[i] == 0) {
                    for (K = 0; K < 50; K++) {
                        gFireShotSteps[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        gFireShotSteps[i][K] = K;
                    }
                    big[i] = 1;
                }
                gFireShotPos[i].vx = gModelShotPos[i].vx;
                gFireShotPos[i].vy = gModelShotPos[i].vy;
                gFireShotPos[i].vz = gModelShotPos[i].vz;
                gShotStartPos[i].vx = gFireShotPos[i].vx;
                gShotStartPos[i].vy = gFireShotPos[i].vy;
                gShotStartPos[i].vz = gFireShotPos[i].vz;
                gShotHitFrame[i] = 0;
                if (gFxOn[1][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    ty = gModelHitPos[other].vy;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    gShotLength[i] = 13;
                    gShotReturning[i] = 0;
                    gShotReturnFrame[i] = 0;
                    gShotReturnHitFrame[i] = 0;
                } else {
                    tx = gModelReflectorPos[other].vx;
                    ty = gModelReflectorPos[other].vy;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    gShotReturning[i] = 0;
                    gShotReturnFrame[i] = 0;
                    gShotLength[i] = 10;
                    gShotReturnHitFrame[i] = 0;
                }
            } else {
                if (gFxOn[1][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    ty = gModelHitPos[other].vy;
                } else if (gShotReturning[i] == 0) {
                    tx = gModelReflectorPos[other].vx;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    ty = gModelReflectorPos[other].vy;
                } else if (gShotReturning[i] == 1) {
                    tx = gModelHitPos[i].vx;
                    ty = gModelHitPos[i].vy;
                    tz = gModelHitPos[i].vz;
                }
                if (gShotReturning[i] == 0) {
                    T = gShotFrame[i];
                    T = gShotLength[i] - T;
                } else {
                    T = gShotReturnFrame[i];
                    T = gShotLength[i] - T;
                }
                if (T != 0) {
                    if (NOT_PAUSED) {
                        gFireShotPos[i].vx += (tx - gFireShotPos[i].vx) / T;
                        gFireShotPos[i].vy += (ty - gFireShotPos[i].vy) / T;
                        gFireShotPos[i].vz += (tz - gFireShotPos[i].vz) / T;
                    }
                } else {
                    gFireShotPos[i].vx = tx;
                    gFireShotPos[i].vy = ty;
                    gFireShotPos[i].vz = tz;
                }
            }
            dy = ty - gShotStartPos[i].vy;
            dz = tz - gShotStartPos[i].vz;
            if (gShotReturning[i] == 0) {
                if (NOT_PAUSED) {
                    gShotFrame[i]++;
                }
            } else {
                if (NOT_PAUSED) {
                    gShotReturnFrame[i]++;
                }
                if (gShotReturnFrame[i] == gShotLength[i] + 1) {
                    gShotReturnFrame[i] = gShotLength[i];
                    if (gShotReturnHitFrame[i] >= 6) {
                        gShotFrame[i] = 0;
                        gFxOn[1][i] = 0;
                        gFxDone[1][i] = 1;
                    } else if (NOT_PAUSED) {
                        gShotReturnHitFrame[i]++;
                    }
                }
            }
            if (gShotFrame[i] > gShotLength[i]) {
                gShotFrame[i] = gShotLength[i];
                if (gShotHitFrame[i] >= 6) {
                    if (gFxOn[1][i] == 2) {
                        if (gShotHitFrame[i] >= 0x10) {
                            if (gShotReturning[i] == 0) {
                                gShotStartPos[i].vx = gFireShotPos[i].vx;
                                gShotStartPos[i].vy = gFireShotPos[i].vy;
                                gShotStartPos[i].vz = gFireShotPos[i].vz;
                            }
                            gShotReturning[i] = 1;
                            gShotHitFrame[i] = 0x10;
                        } else {
                            if (NOT_PAUSED) {
                                gShotHitFrame[i]++;
                            }
                        }
                    } else {
                        gShotHitFrame[i] = 6;
                        gShotFrame[i] = 0;
                        gFxOn[1][i] = 0;
                        gFxDone[1][i] = 1;
                    }
                } else {
                    if (NOT_PAUSED) {
                        gShotHitFrame[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    if (K == 0) {
                        obj = gFighterModels[0];
                    } else {
                        obj = &gFighterModels[0][2];
                    }
                } else {
                    if (K == 0) {
                        obj = gFighterModels[1];
                    } else {
                        obj = &gFighterModels[1][2];
                    }
                }
                gShotModelRot.vx = 0;
                gShotModelRot.vy = 0;
                if (K == 0) {
                    if (NOT_PAUSED) {
                        gShotModelRot.vz += 0xB4;
                    }
                }
                RotMatrixZYX(&gShotModelRot, &rot);
                gModelScale.vx = gShotHitScaleXy[big[i]][gShotHitFrame[i]];
                gModelScale.vz = gShotHitScaleZ[big[i]][gShotHitFrame[i]];
                gModelScale.vy = gShotHitScaleXy[big[i]][gShotHitFrame[i]];
                ScaleMatrix(&rot, &gModelScale);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = gFireShotPos[i].vx;
                obj->coord2->coord.t[1] = gFireShotPos[i].vy;
                a_1b = gShotHitOffsets[gShotHitFrame[i]] + 0x96;
                obj->coord2->coord.t[2] = gFireShotPos[i].vz + a_1b;
                GsGetLw(obj->coord2, &ls);
                GsSetLightMatrix(&ls);
                GsGetLs(obj->coord2, &ls);
                GsSetLsMatrix(&ls);
                SMOOTH_MODEL(1);
                GsSortObject4(obj, &gOt1[gActiveBuffer], 4, (s32 *)PS1_ADDR(0x1F800000));
                SMOOTH_MODEL(0);
            }
            Model_SetObjPos(obj, gFireShotPos[i].vx, gFireShotPos[i].vy, gFireShotPos[i].vz);
#ifndef VERSION_JP
            if (NOT_PAUSED) {
                gFireShotCoreStep++;
            }
#endif
            gFxVerts[0].vx = 0;
            gFxVerts[0].vy = 0xC8;
            gFxVerts[0].vz = 0x15E;
            gFxVerts[1].vx = 0;
            gFxVerts[1].vy = 0xC8;
            gFxVerts[1].vz = -0x32;
            gFxVerts[2].vx = 0;
            gFxVerts[2].vy = -0xC8;
            gFxVerts[2].vz = 0x15E;
            gFxVerts[3].vx = 0;
            gFxVerts[3].vy = -0xC8;
            gFxVerts[3].vz = -0x32;
#ifdef VERSION_JP
            a_1c = gFireShotCoreStep++ & 7;
#else
            a_1c = gFireShotCoreStep & 7;
#endif
            gte_ldv3c(&gFxVerts[0]);
            gte_rtpt();
            gte_stsxy3_gt3(&gFireShotCorePrims[gFxBufferSet][a_1c]);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                gte_ldv0(&gFxVerts[3]);
                gte_rtpt();
                gte_stsxy0(&gFireShotCorePrims[gFxBufferSet][a_1c].x3);
                setaddr(&gFireShotCorePrims[gFxBufferSet][a_1c], getaddr(&gOt1[gActiveBuffer].org[otz]));
                setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gFireShotCorePrims[gFxBufferSet][a_1c]));
                SMOOTH_PART(&gFireShotCorePrims[gFxBufferSet][a_1c], 0, 0);
            }
            C = 6;
            if (gFxSizeClass[i] == 0) {
                N2 = (u16)gShotFrame[i] * 4;
                if (N2 >= 0x30) {
                    N2 = 0x30;
                }
                LIM = 0x9C4;
                if ((gShotHitFrame[i] != 0 && gShotReturning[i] == 0) || (gShotReturnHitFrame[i] != 0 && gShotReturning[i] == 1)) {
                    if (gShotReturnHitFrame[i] != 0) {
                        T = gShotReturnHitFrame[i];
                    } else {
                        T = gShotHitFrame[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = gFireShotPos[i].vz - gShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                } else {
                    T = gFireShotPos[i].vz - gShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (gShotReturning[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N2; K++) {
                    T = gFireShotSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T >= 12) {
                        T = 0;
                    }
                    gFireShotSteps[i][K] = T;
                    c = T & 1;
                    w_1a = T + (T << 1);
                    SX = gShotTrailPaths[K][w_1a];
                    SY = gShotTrailPaths[K][w_1a + 1];
                    Z = gShotTrailPaths[K][w_1a + 2];
                    if (gShotReturning[i] == 1) {
                        Z = -Z + 0xFA;
                    } else {
                        Z = Z + 0x32;
                    }
                    if (dy != 0 && dz != 0) {
                        SY += dy * Z / dz;
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = Z;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gFireShotPrims[gFxBufferSet][c][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    ZP = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_1a = gShotTrailSizes[K] * 1000 / (ZP + 1000);
                        SX = gFireShotPrims[gFxBufferSet][c][K].x0;
                        SY = gFireShotPrims[gFxBufferSet][c][K].y0;
                        p_1a = &gFireShotPrims[gFxBufferSet][c][K];
                        gFxCurPrim = p_1a;
                        ((u32 *)p_1a)[2] = (SX - r_1a) + ((SY + r_1a) << 16);
                        ((u32 *)p_1a)[4] = (SX - r_1a) + ((SY - r_1a) << 16);
                        ((u32 *)p_1a)[6] = (SX + r_1a) + ((SY + r_1a) << 16);
                        ((u32 *)p_1a)[8] = (SX + r_1a) + ((SY - r_1a) << 16);
                        if (Z < 0) {
                            Z = -Z;
                        }
                        if (Z < LIM) {
                            A = ((LIM - Z) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gFireShotPrims[gFxBufferSet][c][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gFireShotPrims[gFxBufferSet][c][K]));
                        SMOOTH_PART(&gFireShotPrims[gFxBufferSet][c][K], K + 1000 * gShotReturning[i], T);
                    }
                }
            } else {
                N2 = 13;
                LM2 = gShotTrailDepths[13];
                T = gFireShotPos[i].vz - gShotStartPos[i].vz;
                if (T < 0) {
                    T = -T;
                }
                if (T < LM2) {
                    LM2 = T;
                    if (T < 0x50) {
                        LM2 = 0x50;
                    }
                }
                for (K = 0; K < N2; K++) {
                    T = gFireShotSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    gFireShotSteps[i][K] = T;
                    if (NOT_PAUSED) {
                        gFireShotAnglesY[i][K] += 0x50;
                    }
                    SX = (u32)(rcossin_tbl[gFireShotAnglesX[i][K] & 0xFFF].c * C * T) >> 12;
                    SZ = gShotTrailDepths[T];
                    SY = (u32)(rcossin_tbl[gFireShotAnglesY[i][K] & 0xFFF].s * C * T) >> 13;
                    if (gShotReturning[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((gShotHitFrame[i] != 0 && gShotReturning[i] == 0) || (gShotReturnHitFrame[i] != 0 && gShotReturning[i] == 1)) {
                        if (gShotReturnHitFrame[i] != 0) {
                            T = gShotReturnHitFrame[i];
                        } else {
                            T = gShotHitFrame[i];
                        }
                        d_1a = LM2 - (LM2 - 0x50) * T / 16;
                        N = (d_1a << 8) / LM2;
                        SZ = SZ * d_1a / LM2;
                    }
                    ZP = -SZ + 0xFA;
                    if (gShotReturning[i] == 1) {
                        ZP = -SZ;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LM2) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = ZP;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gShotMediumPrims[gFxBufferSet][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_1b = ((gFireShotSteps[i][K] * (N * 7 << 1) >> 8) + 10);
                        r_1c = r_1b * 1000 / (Z + 1000);
                        py_1b = ((gFireShotSteps[i][K] * (N << 3) >> 8) + 0x1E);
                        py_1c = py_1b * 1000 / (Z + 1000);
                        SX = gShotMediumPrims[gFxBufferSet][K].x0;
                        SY = gShotMediumPrims[gFxBufferSet][K].y0;
                        p_1b = &gShotMediumPrims[gFxBufferSet][K];
                        gFxCurPrim = p_1b;
                        ((u32 *)p_1b)[2] = (SX - r_1c) + ((SY + py_1c) << 16);
                        ((u32 *)p_1b)[4] = (SX - r_1c) + ((SY - py_1c) << 16);
                        ((u32 *)p_1b)[6] = (SX + r_1c) + ((SY + py_1c) << 16);
                        ((u32 *)p_1b)[8] = (SX + r_1c) + ((SY - py_1c) << 16);
                        if (SZ < LM2 / 3) {
                            B = (SZ << 7) / (s16)(LM2 / 3);
                            A = 0x80;
                        } else {
                            if (SZ >= LM2 * 2 / 3) {
                                if (SZ < LM2) {
                                    A = ((s16)(SZ - LM2 * 2 / 3) << 7) / (s16)(LM2 / 3);
                                } else {
                                    A = 0;
                                }
                            } else {
                                A = 0x80;
                            }
                            B = 0;
                        }
                        A = A + (B << 8) + 0x2E000000;
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gShotMediumPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gShotMediumPrims[gFxBufferSet][K]));
                        SMOOTH_PART(&gShotMediumPrims[gFxBufferSet][K], 100 + K + 1000 * gShotReturning[i], gFireShotSteps[i][K]);
                    }
                }
            }
        }
    }
    /* END E1 BODY */
    /* BEGIN E2 BODY */
    /* Effect 2: 0x800A1960-0x800A30EC */
    SMOOTH_PLACE(2, i, 0);
    if (gFxOn[2][i] != 0) {
        s16 r_2a;
        POLY_FT4 *p_2a;
        s16 r_2b;
        POLY_FT4 *p_2b;
        s16 r_2c;
        POLY_FT4 *p_2c;
        s32 c_2a;
        s32 g_2a;
        s32 f_2a;
        s32 f_2b;
        POLY_GT4 *e2gt_2a;
        s16 e2ang_2a;
        s32 a_2d;
        s16 py_2d;
        s32 e2s_2a;
        s32 e2c_2a;
        POLY_FT4 *p_2d;
        s16 b_2a;
        s32 a_2f;
        s32 e2s_2b;
        s32 e2c_2b;
        POLY_FT4 *p_2e;
        if (gFxSizeClass[i] == 3) {
            if (gFxType[i] == 0) {
                if (gFxDone[11][i] == 0 && gFxOn[11][i] == 0) {
                    gFxOn[11][i] = 1;
                } else if (gFxDone[11][i] == 1) {
                    gFxChargeTimer[i] = 0;
                    gFxOn[2][i] = 0;
                    gFxDone[2][i] = 1;
                }
                goto e2_end;
            } else if (gFxType[i] == 1) {
                if (gFxDone[12][i] == 0 && gFxOn[12][i] == 0) {
                    gFxOn[12][i] = 1;
                } else if (gFxDone[12][i] == 1) {
                    gFxChargeTimer[i] = 0;
                    gFxOn[2][i] = 0;
                    gFxDone[2][i] = 1;
                }
                goto e2_end;
            } else if (gFxType[i] == 2) {
                if (gFxDone[13][i] == 0 && gFxOn[13][i] == 0) {
                    gFxOn[13][i] = 1;
                } else if (gFxDone[13][i] == 1) {
                    gFxChargeTimer[i] = 0;
                    gFxOn[2][i] = 0;
                    gFxDone[2][i] = 1;
                }
                goto e2_end;
            }
        }
        if (NOT_PAUSED) {
            D_800ED772 += 0x14;
        }
        if (gFxOn[2][i] != 4) {
            Model_SetObjPos(obj, gModelShotPos[i].vx, gModelShotPos[i].vy, gModelShotPos[i].vz + 0x28);
            if (gFxSizeClass[i] != 0) {
                W = gFxChargeTimer[i] * 90 / 37;
            } else {
                W = gFxChargeTimer[i] * 60 / 37;
            }
            gFxVerts[0].vx = 0;
            gFxVerts[0].vy = 0;
            gFxVerts[0].vz = 0;
            gte_ldv0(gFxVerts);
            gte_ldv1(gFxVerts);
            gte_ldv2(gFxVerts);
            gte_rtpt();
            gte_avsz3();
            gte_stszotz(&otz);
            if (gFxOn[2][i] == 1) {
                gte_stsxy0(&gChargeGlowPrims[gFxBufferSet]->x0);
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2a = W * 1000 / (Z + 1000);
                    p_2a = gChargeGlowPrims[gFxBufferSet];
                    SX = p_2a->x0;
                    SY = p_2a->y0;
                    gFxCurPrim = p_2a;
                    ((u32 *)p_2a)[2] = (SX - r_2a) + ((SY + r_2a) << 16);
                    ((u32 *)p_2a)[4] = (SX - r_2a) + ((SY - r_2a) << 16);
                    ((u32 *)p_2a)[6] = (SX + r_2a) + ((SY + r_2a) << 16);
                    ((u32 *)p_2a)[8] = (SX + r_2a) + ((SY - r_2a) << 16);
                    A = gFxChargeTimer[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2a)[1] = A;
                    setaddr(gChargeGlowPrims[gFxBufferSet], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(gChargeGlowPrims[gFxBufferSet]));
                    SMOOTH_PART(gChargeGlowPrims[gFxBufferSet], 0, 0);
                }
            } else if (gFxOn[2][i] == 2) {
                gte_stsxy0(&gAquaShotPrims[gFxBufferSet][1]->x0);
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2b = W * 1000 / (Z + 1000);
                    p_2b = gAquaShotPrims[gFxBufferSet][1];
                    SX = p_2b->x0;
                    SY = p_2b->y0;
                    gFxCurPrim = p_2b;
                    ((u32 *)p_2b)[2] = (SX - r_2b) + ((SY + r_2b) << 16);
                    ((u32 *)p_2b)[4] = (SX - r_2b) + ((SY - r_2b) << 16);
                    ((u32 *)p_2b)[6] = (SX + r_2b) + ((SY + r_2b) << 16);
                    ((u32 *)p_2b)[8] = (SX + r_2b) + ((SY - r_2b) << 16);
                    A = gFxChargeTimer[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2b)[1] = A;
                    setaddr(gAquaShotPrims[gFxBufferSet][1], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(gAquaShotPrims[gFxBufferSet][1]));
                    SMOOTH_PART(gAquaShotPrims[gFxBufferSet][1], 0, 0);
                }
            } else if (gFxOn[2][i] == 3) {
                gte_stsxy0(&gStormShotPrims[gFxBufferSet][0]->x0);
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2c = W * 1000 / (Z + 1000);
                    p_2c = gStormShotPrims[gFxBufferSet][0];
                    SX = p_2c->x0;
                    SY = p_2c->y0;
                    gFxCurPrim = p_2c;
                    ((u32 *)p_2c)[2] = (SX - r_2c) + ((SY + r_2c) << 16);
                    ((u32 *)p_2c)[4] = (SX - r_2c) + ((SY - r_2c) << 16);
                    ((u32 *)p_2c)[6] = (SX + r_2c) + ((SY + r_2c) << 16);
                    ((u32 *)p_2c)[8] = (SX + r_2c) + ((SY - r_2c) << 16);
                    A = gFxChargeTimer[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2c)[1] = A;
                    setaddr(gStormShotPrims[gFxBufferSet][0], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(gStormShotPrims[gFxBufferSet][0]));
                    SMOOTH_PART(gStormShotPrims[gFxBufferSet][0], 0, 0);
                }
            }
        }
        Model_SetObjPos(obj, gModelShotPos[i].vx, gModelShotPos[i].vy, gModelShotPos[i].vz);
        if (gFxOn[2][i] != 4) {
            T = gFxChargeTimer[i];
            if (T >= 19) {
                T -= 19;
            }
            c_2a = T * 118 / 19 + 10;
            g_2a = T * 128 / 19;
            if (gFxChargeTimer[i] < 38) {
                if (gFxSizeClass[i] == 2 || gFxSizeClass[i] == 4) {
                    for (K = 0; K < gChargeLargeVertCount; K++) {
                        gFxVerts[K].vx = gChargeLargeVerts[K].vx * (f_2a = (19 - T) * 3) / 19;
                        gFxVerts[K].vy = gChargeLargeVerts[K].vy * f_2a / 19;
                        gFxVerts[K].vz = gChargeLargeVerts[K].vz * f_2a / 19;
                    }
                    gFxReadPtr = gChargeLargeFaces;
                    for (K = 0; K < gChargeLargeFaceCount; K++) {
                        gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[0]]);
                        gte_ldv1(&gFxVerts[((s16 *)gFxReadPtr)[1]]);
                        gte_ldv2(&gFxVerts[((s16 *)gFxReadPtr)[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&gChargeLargePrims[gFxBufferSet][K]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[3]]);
                            gte_rtpt();
                            gte_stsxy0(&gChargeLargePrims[gFxBufferSet][K].x3);
                            addPrim(&gOt1[gActiveBuffer].org[otz], &gChargeLargePrims[gFxBufferSet][K]);
                            SMOOTH_PART(&gChargeLargePrims[gFxBufferSet][K], 100 + K, T);
                        }
                        gFxReadPtr += 26;
                    }
                } else if (gFxSizeClass[i] == 1) {
                    for (K = 0; K < gChargeMediumVertCount; K++) {
                        gFxVerts[K].vx = gChargeMediumVerts[K].vx * (f_2b = (19 - T) * 3) / 19;
                        gFxVerts[K].vy = gChargeMediumVerts[K].vy * f_2b / 19;
                        gFxVerts[K].vz = gChargeMediumVerts[K].vz * f_2b / 19;
                    }
                    gFxReadPtr = gChargeMediumFaces;
                    for (K = 0; K < gChargeMediumFaceCount; K++) {
                        gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[0]]);
                        gte_ldv1(&gFxVerts[((s16 *)gFxReadPtr)[1]]);
                        gte_ldv2(&gFxVerts[((s16 *)gFxReadPtr)[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&gChargeMediumPrims[gFxBufferSet][K]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[3]]);
                            gte_rtpt();
                            gte_stsxy0(&gChargeMediumPrims[gFxBufferSet][K].x3);
                            if (gFxOn[2][i] == 1) {
                                A = c_2a + 0x3E000000;
                                B = g_2a + 0x3E000000;
                            } else if (gFxOn[2][i] == 3) {
                                A = c_2a + (c_2a << 8) + (c_2a << 16) + 0x3E000000;
                                B = g_2a + (g_2a << 8) + (c_2a << 16) + 0x3E000000;
                            } else {
                                A = (c_2a << 16) + 0x3E000000;
                                B = A;
                            }
                            gFxCurPrim = (POLY_FT4 *)(e2gt_2a = &gChargeMediumPrims[gFxBufferSet][K]);
                            ((PrimWords *)e2gt_2a)->w[1] = A;
                            ((PrimWords *)e2gt_2a)->w[7] = A;
                            ((PrimWords *)e2gt_2a)->w[4] = B;
                            ((PrimWords *)e2gt_2a)->w[10] = B;
                            setaddr(&gChargeMediumPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                            setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gChargeMediumPrims[gFxBufferSet][K]));
                            SMOOTH_PART(&gChargeMediumPrims[gFxBufferSet][K], 100 + K, T);
                        }
                        gFxReadPtr += 26;
                    }
                }
            }
        }
        if (gFxChargeTimer[i] < 38) {
            /* REFACTOR(count): the do-while (0) only adds weight, for the
             * registers on JP. US matches with it and without it. */
            do {
                gChargeRingMinRadius = (38 - gFxChargeTimer[i]) * 10;
                if (gFxOn[2][i] == 4) {
                    gChargeRingMinRadius = 0;
                }
            } while (0);
            for (K = 0; K < 16; K++) {
#ifdef VERSION_JP
                s32 c_2d;
#endif
                s16 x_2d;
                e2ang_2a = gChargeRingAngles[K] + gChargeRingTurns[i][K];
                a_2d = *(s32 *)&rcossin_tbl[e2ang_2a & 0xFFF];
                KS = a_2d >> 16;
#ifdef VERSION_JP
                c_2d = (s16)a_2d;
                T = gChargeRingSteps[i][K]++;
#else
                T = gChargeRingSteps[i][K];
                Q = a_2d;
                if (NOT_PAUSED) {
                    gChargeRingSteps[i][K] = T + 1;
                }
#endif
                R_2D = gChargeRingRadii1[K] * (19 - T) / 19;
                if (R_2D < gChargeRingMinRadius) {
                    gChargeRingSteps[i][K] = 0;
                    if (NOT_PAUSED) {
                        gChargeRingTurns[i][K] += 0x1000;
                    }
                    T = 0;
                    R_2D = gChargeRingRadii1[K] * (19 - T) / 19;
                    e2ang_2a = gChargeRingAngles[K] + gChargeRingTurns[i][K];
                }
                py_2d = gChargeRingRadii2[K] * (19 - T) / 19;
#ifdef VERSION_JP
                Q = c_2d;
#endif
                x_2d = R_2D * KS >> 12;
                gFxVerts[0].vx = x_2d;
                gFxVerts[0].vy = R_2D * Q >> 12;
                gFxVerts[0].vz = 0;
                gFxVerts[1].vx = py_2d * KS >> 12;
                gFxVerts[1].vy = py_2d * Q >> 12;
                gFxVerts[1].vz = 0;
                e2s_2a = rcossin_tbl[(e2ang_2a + 0x1E) & 0xFFF].c;
                e2c_2a = rcossin_tbl[(e2ang_2a + 0x1E) & 0xFFF].s;
                gFxVerts[2].vx = R_2D * e2s_2a >> 12;
                gFxVerts[2].vy = R_2D * e2c_2a >> 12;
                gFxVerts[2].vz = 0;
                gFxVerts[3].vx = py_2d * e2s_2a >> 12;
                gFxVerts[3].vy = py_2d * e2c_2a >> 12;
                gFxVerts[3].vz = 0;
                gte_ldv3c(gFxVerts);
                gte_rtpt();
                gte_stsxy3_ft4(&gChargeRingPrims[gFxBufferSet][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy0(&gChargeRingPrims[gFxBufferSet][K].x3);
                    c_2a = ((0x488 - py_2d) << 8) / 1160;
                    p_2d = &gChargeRingPrims[gFxBufferSet][K];
                    c_2a = c_2a + (c_2a << 8) + (c_2a << 16) + 0x2E000000;
                    ((PrimWords *)p_2d)->w[1] = c_2a;
                    setaddr(&gChargeRingPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    gFxCurPrim = p_2d;
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gChargeRingPrims[gFxBufferSet][K]));
                    SMOOTH_PART(&gChargeRingPrims[gFxBufferSet][K], 200 + K, T);
                }
            }
            if (gFxOn[2][i] != 4) {
                if (NOT_PAUSED) {
                    D_800EC240 += 10;
                }
                A = 0x2E808080;
                T = gFxChargeTimer[i];
                for (K = 0; K < 16; K++) {
                    b_2a = gChargeRayAngles[K] + T * gChargeRaySpeeds[K];
                    a_2f = *(s32 *)&rcossin_tbl[b_2a & 0xFFF];
                    gFxVerts[0].vx = 0;
                    gFxVerts[0].vy = 0;
                    gFxVerts[0].vz = 0;
                    KS = 0x320;
                    gFxVerts[1].vx = (a_2f >> 16) * KS >> 12;
                    gFxVerts[1].vy = (s16)a_2f * KS >> 12;
                    Z = 0x12C;
                    gFxVerts[1].vz = Z;
                    b_2a += gChargeRayWidths[K];
                    e2s_2b = rcossin_tbl[b_2a & 0xFFF].c;
                    e2c_2b = rcossin_tbl[b_2a & 0xFFF].s;
                    W = 0x320;
                    gFxVerts[3].vz = Z;
                    gFxVerts[3].vx = e2s_2b * W >> 12;
                    gFxVerts[3].vy = e2c_2b * W >> 12;
                    gte_ldv0(&gFxVerts[0]); gte_ldv1(&gFxVerts[0]); gte_ldv2(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gChargeRayPrims[gFxBufferSet][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        gte_ldv0(&gFxVerts[1]);
                        gte_rtpt();
                        gte_stsxy0(&gChargeRayPrims[gFxBufferSet][K].x3);
                        p_2e = &gChargeRayPrims[gFxBufferSet][K];
                        ((PrimWords *)p_2e)->w[1] = A;
                        setaddr(&gChargeRayPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        gFxCurPrim = p_2e;
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gChargeRayPrims[gFxBufferSet][K]));
                        SMOOTH_PART(&gChargeRayPrims[gFxBufferSet][K], 300 + K, 0);
                    }
                }
            }
        }
        if (NOT_PAUSED) {
            gFxChargeTimer[i]++;
        }
        if (gFxChargeTimer[i] >= 38 || gFxFrame[i] >= 38) {
            gFxChargeTimer[i] = 0;
            gFxOn[2][i] = 0;
            gFxDone[2][i] = 1;
        }
    }
e2_end:;
    /* END E2 BODY */
    /* BEGIN E3 BODY */
    /* Effect 3: 0x800A30F0-0x800A3B50 */
    SMOOTH_PLACE(3, i, 0);
    if (gFxOn[3][i] != 0) {
        s32 a_3a;
        s16 n_3b;
        s32 c_3a;
        s16 r_3a;
        POLY_FT4 *p_3a;
        if (gWaitFrame[i] == 0) {
            if (gModelPointCount[i] == 0) {
                gWaitGroupMax[i] = 0;
                goto e3end;
            }
            T = 0x32 / gModelPointCount[i];
            if (T >= 10) {
                T = 10;
            }
            gWaitGroupMax[i] = T;
            gWaitGroupCount[i] = 0;
            for (T = 0; T < 0x32; T++) {
                gWaitPartAges[i][T] = 0;
            }
        }
        Model_SetObjPos(obj, 0, 0, 0);
        if (gWaitFrame[i] > gWaitGroupCount[i] && gWaitGroupCount[i] < gWaitGroupMax[i]) {
            K = gWaitGroupCount[i] * gModelPointCount[i];
            Q = gWaitFrame[i] & 7;
            for (T = 0; T < gModelPointCount[i]; T++) {
                gWaitPartX[i][K] = gModelPartX[i][gModelFirstPoint[i] + T];
                gWaitPartY[i][K] = gModelPartY[i][gModelFirstPoint[i] + T];
                gWaitPartZ[i][K] = gModelPartZ[i][gModelFirstPoint[i] + T];
                gWaitPartSpeedX[i][K] = gModelPointDirs[i][T].vx * gWaitPartStartScales[Q] >> 8;
                gWaitPartSpeedY[i][K] = gModelPointDirs[i][T].vy * gWaitPartStartScales[Q] >> 8;
                gWaitPartSpeedZ[i][K] = gModelPointDirs[i][T].vz * gWaitPartStartScales[Q] >> 8;
                K++;
            }
            gWaitGroupCount[i]++;
        }
        w_3a = gWaitGroupCount[i] * gModelPointCount[i];
        for (K = 0; K < w_3a; K++) {
            if (NOT_PAUSED) {
                gWaitPartX[i][K] += gWaitPartSpeedX[i][K] * gWaitPartSpeedScales[gWaitPartAges[i][K]] >> 8;
                gWaitPartY[i][K] += gWaitPartSpeedY[i][K] * gWaitPartSpeedScales[gWaitPartAges[i][K]] >> 8;
                gWaitPartZ[i][K] += gWaitPartSpeedZ[i][K] * gWaitPartSpeedScales[gWaitPartAges[i][K]] >> 8;
                if (gWaitPartAges[i][K] != -1) {
                    gWaitPartAges[i][K]++;
                }
            }
            if (gWaitPartAges[i][K] >= gWaitGroupMax[i]) {
                a_3a = gWaitFrame[i] & 7;
                n_3b = K - K / gModelPointCount[i] * gModelPointCount[i];
                gWaitPartX[i][K] = gModelPartX[i][gModelFirstPoint[i] + n_3b];
                gWaitPartY[i][K] = gModelPartY[i][gModelFirstPoint[i] + n_3b];
                gWaitPartZ[i][K] = gModelPartZ[i][gModelFirstPoint[i] + n_3b];
                gWaitPartSpeedX[i][K] = gModelPointDirs[i][n_3b].vx * gWaitPartStartScales[a_3a] >> 8;
                gWaitPartSpeedY[i][K] = gModelPointDirs[i][n_3b].vy * gWaitPartStartScales[a_3a] >> 8;
                gWaitPartSpeedZ[i][K] = gModelPointDirs[i][n_3b].vz * gWaitPartStartScales[a_3a] >> 8;
                gWaitPartAges[i][K] = 0;
                if (gWaitFrame[i] >= 0x1F) {
                    gWaitPartAges[i][K] = -1;
                }
            }
        }
        for (K = 0; K < w_3a; K++) {
            if (gWaitPartAges[i][K] != -1) {
                gFxVerts[0].vx = gWaitPartX[i][K];
                gFxVerts[0].vy = gWaitPartY[i][K];
                gFxVerts[0].vz = gWaitPartZ[i][K];
                gte_ldv0(&gFxVerts[0]);
                gte_ldv1(&gFxVerts[0]);
                gte_ldv2(&gFxVerts[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&gWaitPartPrims[gFxBufferSet][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                Z = otz;
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    c_3a = gWaitPartAges[i][K];
                    r_3a = (gWaitPartSizes[c_3a] << 10) / (Z + 0x400);
                    SX = gWaitPartPrims[gFxBufferSet][K].x0;
                    SY = gWaitPartPrims[gFxBufferSet][K].y0;
                    p_3a = &gWaitPartPrims[gFxBufferSet][K];
                    gFxCurPrim = p_3a;
                    ((u32 *)p_3a)[2] = (SX - r_3a) + ((SY + r_3a) << 16);
                    ((u32 *)p_3a)[4] = (SX - r_3a) + ((SY - r_3a) << 16);
                    ((u32 *)p_3a)[6] = (SX + r_3a) + ((SY + r_3a) << 16);
                    ((u32 *)p_3a)[8] = (SX + r_3a) + ((SY - r_3a) << 16);
                    A = (((gWaitPartLights[c_3a] << 8) + (gWaitPartLights[c_3a] & 0xFF)) & 0xFFFFFF) + 0x2E000000;
                    ((u32 *)p_3a)[1] = A;
                    setaddr(&gWaitPartPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gWaitPartPrims[gFxBufferSet][K]));
                    SMOOTH_PART(&gWaitPartPrims[gFxBufferSet][K], K, gWaitPartAges[i][K]);
                }
            }
        }
        if (NOT_PAUSED) {
            gWaitFrame[i]++;
        }
        if (gWaitFrame[i] >= 0x28) {
        e3end:
            gFxDone[3][i] = 1;
            gFxOn[3][i] = 0;
            gWaitFrame[i] = 0;
        }
    }
    /* END E3 BODY */
    /* BEGIN E4 BODY */
    SMOOTH_PLACE(4, i, 0);
    if (gFxOn[4][i] != 0) {
        s32 a_4b;
        s16 w_4a;
        s16 r_4a;
        POLY_FT4 *p_4a;
        s16 d_4a;
        s16 r_4b;
        s16 r_4c;
        s16 py_4a;
        s16 py_4b;
        s32 x_4a;
        s32 y_4a;
        if (gFxSizeClass[i] == 2) {
            if (gFxDone[22][i] == 0 && gFxOn[22][i] == 0) {
                gFxOn[22][i] = gFxOn[4][i];
            } else if (gFxDone[22][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[4][i] = 0;
                gFxDone[4][i] = 1;
            }
        } else if (gFxSizeClass[i] == 3) {
            if (gFxDone[19][i] == 0 && gFxOn[19][i] == 0) {
                gFxOn[19][i] = gFxOn[4][i];
            } else if (gFxDone[19][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[4][i] = 0;
                gFxDone[4][i] = 1;
            }
        } else if (gFxSizeClass[i] == 4) {
            if (gFxDone[25][i] == 0 && gFxOn[25][i] == 0) {
                gFxOn[25][i] = gFxOn[4][i];
            } else if (gFxDone[25][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[4][i] = 0;
                gFxDone[4][i] = 1;
            }
        } else {
            if (gAquaShotFrame[i] == 0) {
                if (gFxSizeClass[i] == 0) {
                    for (K = 0; K < 50; K++) {
                        gAquaShotSteps[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        gAquaShotSteps[i][K] = K;
                    }
                    big[i] = 1;
                }
                gAquaShotPos[i].vx = gModelShotPos[i].vx;
                gAquaShotPos[i].vy = gModelShotPos[i].vy;
                gAquaShotPos[i].vz = gModelShotPos[i].vz;
                gAquaShotStartPos[i].vx = gAquaShotPos[i].vx;
                gAquaShotStartPos[i].vy = gAquaShotPos[i].vy;
                gAquaShotStartPos[i].vz = gAquaShotPos[i].vz;
                gAquaShotHitFrame[i] = 0;
                if (gFxOn[4][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    ty = gModelHitPos[other].vy;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    gAquaShotLength[i] = 13;
                    gAquaShotReturning[i] = 0;
                    gAquaShotReturnFrame[i] = 0;
                    gAquaShotReturnHitFrame[i] = 0;
                } else {
                    tx = gModelReflectorPos[other].vx;
                    ty = gModelReflectorPos[other].vy;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    gAquaShotReturning[i] = 0;
                    gAquaShotReturnFrame[i] = 0;
                    gAquaShotLength[i] = 10;
                    gAquaShotReturnHitFrame[i] = 0;
                }
            } else {
                if (gFxOn[4][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    ty = gModelHitPos[other].vy;
                } else if (gAquaShotReturning[i] == 0) {
                    tx = gModelReflectorPos[other].vx;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    ty = gModelReflectorPos[other].vy;
                } else if (gAquaShotReturning[i] == 1) {
                    tx = gModelHitPos[i].vx;
                    ty = gModelHitPos[i].vy;
                    tz = gModelHitPos[i].vz;
                }
                if (gAquaShotReturning[i] == 0) {
                    T = gAquaShotFrame[i];
                    T = gAquaShotLength[i] - T;
                } else {
                    T = gAquaShotReturnFrame[i];
                    T = gAquaShotLength[i] - T;
                }
                if (T != 0) {
                    if (NOT_PAUSED) {
                        gAquaShotPos[i].vx += (tx - gAquaShotPos[i].vx) / T;
                        gAquaShotPos[i].vy += (ty - gAquaShotPos[i].vy) / T;
                        gAquaShotPos[i].vz += (tz - gAquaShotPos[i].vz) / T;
                    }
                } else {
                    gAquaShotPos[i].vx = tx;
                    gAquaShotPos[i].vy = ty;
                    gAquaShotPos[i].vz = tz;
                }
            }
            dy = ty - gAquaShotStartPos[i].vy;
            dz = tz - gAquaShotStartPos[i].vz;
            if (gAquaShotReturning[i] == 0) {
                if (NOT_PAUSED) {
                    gAquaShotFrame[i]++;
                }
            } else {
                if (NOT_PAUSED) {
                    gAquaShotReturnFrame[i]++;
                }
                if (gAquaShotReturnFrame[i] == gAquaShotLength[i] + 1) {
                    gAquaShotReturnFrame[i] = gAquaShotLength[i];
                    if (gAquaShotReturnHitFrame[i] >= 6) {
                        gAquaShotFrame[i] = 0;
                        gFxOn[4][i] = 0;
                        gFxDone[4][i] = 1;
                    } else if (NOT_PAUSED) {
                        gAquaShotReturnHitFrame[i]++;
                    }
                }
            }
            if (gAquaShotFrame[i] > gAquaShotLength[i]) {
                gAquaShotFrame[i] = gAquaShotLength[i];
                if (gAquaShotHitFrame[i] >= 6) {
                    if (gFxOn[4][i] == 2) {
                        if (gAquaShotHitFrame[i] >= 0x10) {
                            if (gAquaShotReturning[i] == 0) {
                                gAquaShotStartPos[i].vx = gAquaShotPos[i].vx;
                                gAquaShotStartPos[i].vy = gAquaShotPos[i].vy;
                                gAquaShotStartPos[i].vz = gAquaShotPos[i].vz;
                            }
                            gAquaShotReturning[i] = 1;
                        } else {
                            if (NOT_PAUSED) {
                                gAquaShotHitFrame[i]++;
                            }
                        }
                    } else {
                        gAquaShotHitFrame[i] = 6;
                        gAquaShotFrame[i] = 0;
                        gFxOn[4][i] = 0;
                        gFxDone[4][i] = 1;
                    }
                } else {
                    if (NOT_PAUSED) {
                        gAquaShotHitFrame[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    obj = &gFighterModels[0][3];
                    if (K != 0) {
                        obj++;
                    }
                } else {
                    obj = &gFighterModels[1][3];
                    if (K != 0) {
                        obj++;
                    }
                }
                gShotModelRot.vx = 0;
                gShotModelRot.vy = 0;
                if (K == 0) {
                    if (NOT_PAUSED) {
                        gShotModelRot.vz += 0x118;
                    }
                }
                RotMatrixZYX(&gShotModelRot, &rot);
                gModelScale.vx = gShotHitScaleXy[big[i]][gAquaShotHitFrame[i]];
                gModelScale.vz = gShotHitScaleZ[big[i]][gAquaShotHitFrame[i]];
                gModelScale.vy = gShotHitScaleXy[big[i]][gAquaShotHitFrame[i]];
                ScaleMatrix(&rot, &gModelScale);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = gAquaShotPos[i].vx;
                obj->coord2->coord.t[1] = gAquaShotPos[i].vy;
                a_4b = gShotHitOffsets[gAquaShotHitFrame[i]] + 0x96;
                obj->coord2->coord.t[2] = gAquaShotPos[i].vz + a_4b;
                GsGetLw(obj->coord2, &ls);
                GsSetLightMatrix(&ls);
                GsGetLs(obj->coord2, &ls);
                GsSetLsMatrix(&ls);
                SMOOTH_MODEL(1);
                GsSortObject4(obj, &gOt1[gActiveBuffer], 4, (s32 *)PS1_ADDR(0x1F800000));
                SMOOTH_MODEL(0);
            }
            Model_SetObjPos(obj, gAquaShotPos[i].vx, gAquaShotPos[i].vy, gAquaShotPos[i].vz);
            if (gFxSizeClass[i] == 0) {
                N2 = (u16)gAquaShotFrame[i] * 4;
                if (N2 >= 0x28) {
                    N2 = 0x28;
                }
                LIM = 0x9C4;
                if ((gAquaShotHitFrame[i] != 0 && gAquaShotReturning[i] == 0) || (gAquaShotReturnHitFrame[i] != 0 && gAquaShotReturning[i] == 1)) {
                    if (gAquaShotReturnHitFrame[i] != 0) {
                        T = (u16)gAquaShotReturnHitFrame[i];
                    } else {
                        T = gAquaShotHitFrame[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = gAquaShotPos[i].vz - gAquaShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                } else {
                    T = gAquaShotPos[i].vz - gAquaShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (gAquaShotReturning[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N2; K++) {
                    T = gAquaShotSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T >= 14) {
                        T = 0;
                    }
                    c = T & 1;
                    gAquaShotSteps[i][K] = T;
                    w_4a = T + (T << 1);
                    SX = gShotTrailPaths[K][w_4a] >> 1;
                    SY = gShotTrailPaths[K][w_4a + 1] >> 1;
                    Z = gShotTrailPaths[K][w_4a + 2];
                    if (gAquaShotReturning[i] == 1) {
                        Z = -Z + 0xFA;
                    } else {
                        Z = Z + 0x64;
                    }
                    /* sz is not set in this branch: retail reads it so. */
                    if (dy != 0 && dz != 0 && SZ < LIM) {
                        SY += dy * Z / dz;
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = Z;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gAquaShotPrims[gFxBufferSet][c][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    ZP = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_4a = gShotTrailSizes[K] * 1000 / (ZP + 1000);
                        SX = gAquaShotPrims[gFxBufferSet][c][K].x0;
                        SY = gAquaShotPrims[gFxBufferSet][c][K].y0;
                        p_4a = &gAquaShotPrims[gFxBufferSet][c][K];
                        gFxCurPrim = p_4a;
                        ((u32 *)p_4a)[2] = (SX - r_4a) + ((SY + r_4a) << 16);
                        ((u32 *)p_4a)[4] = (SX - r_4a) + ((SY - r_4a) << 16);
                        ((u32 *)p_4a)[6] = (SX + r_4a) + ((SY + r_4a) << 16);
                        ((u32 *)p_4a)[8] = (SX + r_4a) + ((SY - r_4a) << 16);
                        if (Z < 0) {
                            Z = -Z;
                        }
                        if (Z < LIM) {
                            A = ((LIM - Z) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gAquaShotPrims[gFxBufferSet][c][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gAquaShotPrims[gFxBufferSet][c][K]));
                        SMOOTH_PART(&gAquaShotPrims[gFxBufferSet][c][K], K + 500 * (T >= 12) + 1000 * gAquaShotReturning[i], T);
                    }
                }
            } else if (gFxSizeClass[i] == 1) {
                C = 6;
                N2 = 14;
                LM2 = gShotTrailDepths[14];
                T = gAquaShotPos[i].vz - gAquaShotStartPos[i].vz;
                if (T < 0) {
                    T = -T;
                }
                if (T < LM2) {
                    LM2 = T;
                    if (T < 0x50) {
                        LM2 = 0x50;
                    }
                }
                for (K = 1; K < N2; K++) {
                    T = gAquaShotMediumSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    gAquaShotMediumSteps[i][K] = T;
                    if (NOT_PAUSED) {
                        gAquaShotAnglesY[i][K] += 0x50;
                    }
                    SX = (u32)(rcossin_tbl[gAquaShotAnglesX[i][K] & 0xFFF].c * C * T) >> 12;
                    SZ = gShotTrailDepths[T];
                    SY = (u32)(rcossin_tbl[gAquaShotAnglesY[i][K] & 0xFFF].s * C * T) >> 13;
                    if (gAquaShotReturning[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((gAquaShotHitFrame[i] != 0 && gAquaShotReturning[i] == 0) || (gAquaShotReturnHitFrame[i] != 0 && gAquaShotReturning[i] == 1)) {
                        if (gAquaShotReturnHitFrame[i] != 0) {
                            T = (u16)gAquaShotReturnHitFrame[i];
                        } else {
                            T = gAquaShotHitFrame[i];
                        }
                        d_4a = LM2 - (LM2 - 0x50) * T / 16;
                        N = (d_4a << 8) / LM2;
                        SZ = SZ * d_4a / LM2;
                    }
                    ZP = -SZ + 0xFA;
                    if (gAquaShotReturning[i] == 1) {
                        ZP = -SZ;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LM2) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = ZP;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gShotMediumPrims[gFxBufferSet][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_4b = ((gAquaShotMediumSteps[i][K] * (N * 7 << 1) >> 8) + 10);
                        r_4c = r_4b * 1000 / (Z + 1000);
                        py_4a = ((gAquaShotMediumSteps[i][K] * ((N << 3) - N) >> 8) + 0x14);
                        py_4b = py_4a * 1000 / (Z + 1000);
                        gFxCurPrim = &gShotMediumPrims[gFxBufferSet][K];
                        x_4a = gShotMediumPrims[gFxBufferSet][K].x0;
                        y_4a = gShotMediumPrims[gFxBufferSet][K].y0;
                        ((u32 *)gFxCurPrim)[2] = (x_4a - r_4c) + ((y_4a + py_4b) << 16);
                        ((u32 *)gFxCurPrim)[4] = (x_4a - r_4c) + ((y_4a - py_4b) << 16);
                        ((u32 *)gFxCurPrim)[6] = (x_4a + r_4c) + ((y_4a + py_4b) << 16);
                        ((u32 *)gFxCurPrim)[8] = (x_4a + r_4c) + ((y_4a - py_4b) << 16);
                        if (SZ >= LM2) {
                            A = 0x2E000000;
                        } else {
                            A = (LM2 - SZ) * 84 / LM2;
                            B = A + (A >> 2);
                            A = (A << 8) + A + (B << 16) + 0x2E000000;
                        }
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gShotMediumPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gShotMediumPrims[gFxBufferSet][K]));
                        SMOOTH_PART(&gShotMediumPrims[gFxBufferSet][K], 100 + K + 1000 * gAquaShotReturning[i], gAquaShotMediumSteps[i][K]);
                    }
                }
            }
        }
    }
    /* END E4 BODY */
    /* BEGIN E5 BODY */
    SMOOTH_PLACE(5, i, 0);
    if (gFxOn[5][i] != 0) {
        s16 j_5a;
        s16 tt_5a;
        s16 d_5a;
        s32 a_5b;
        s16 w_5a;
        s16 r_5a;
        POLY_FT4 *p_5a;
        s16 r_5b;
        s16 r_5c;
        s16 py_5b;
        s16 py_5c;
        POLY_FT4 *p_5b;
        s16 za_5a;
        s16 zb_5a;
        s16 a_5f;
        s32 h_5a;
        s32 b_5c;
        s32 x_5a;
        s32 y_5a;
        s32 c_5d;
        s32 x_5b;
        s32 y_5b;
        s16 q1_5a;
        s16 q2_5a;
        s16 q3_5a;
        s32 b_5d;
        s32 a_5g;
        s32 b_5e;
        if (gFxSizeClass[i] == 2) {
            if (gFxDone[23][i] == 0 && gFxOn[23][i] == 0) {
                gFxOn[23][i] = gFxOn[5][i];
            } else if (gFxDone[23][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[5][i] = 0;
                gFxDone[5][i] = 1;
            }
        } else if (gFxSizeClass[i] == 3) {
            if (gFxDone[20][i] == 0 && gFxOn[20][i] == 0) {
                gFxOn[20][i] = gFxOn[5][i];
            } else if (gFxDone[20][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[5][i] = 0;
                gFxDone[5][i] = 1;
            }
        } else if (gFxSizeClass[i] == 4) {
            if (gFxDone[26][i] == 0 && gFxOn[26][i] == 0) {
                gFxOn[26][i] = gFxOn[5][i];
            } else if (gFxDone[26][i] == 1) {
                gShotFrame[i] = 0;
                gFxOn[5][i] = 0;
                gFxDone[5][i] = 1;
            }
        } else {
            if (gStormShotFrame[i] == 0) {
                if (gFxSizeClass[i] == 0) {
                    for (K = 0; K < 50; K++) {
                        gStormShotSteps[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        gStormShotSteps[i][K] = K;
                    }
                    big[i] = 1;
                }
                gStormShotPos[i].vx = gModelShotPos[i].vx;
                gStormShotPos[i].vy = gModelShotPos[i].vy;
                gStormShotPos[i].vz = gModelShotPos[i].vz;
                gStormShotStartPos[i].vx = gStormShotPos[i].vx;
                gStormShotStartPos[i].vy = gStormShotPos[i].vy;
                gStormShotStartPos[i].vz = gStormShotPos[i].vz;
                gStormShotHitFrame[i] = 0;
                if (gFxOn[5][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    ty = gModelHitPos[other].vy;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    gStormShotLength[i] = 13;
                    gStormShotReturning[i] = 0;
                    gStormShotReturnFrame[i] = 0;
                    gStormShotReturnHitFrame[i] = 0;
                } else {
                    tx = gModelReflectorPos[other].vx;
                    ty = gModelReflectorPos[other].vy;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    gStormShotReturning[i] = 0;
                    gStormShotReturnFrame[i] = 0;
                    gStormShotLength[i] = 10;
                    gStormShotReturnHitFrame[i] = 0;
                }
            } else {
                if (gFxOn[5][i] == 1) {
                    tx = gModelHitPos[other].vx;
                    tz = depth - gModelHitPos[other].vz - 0x12C;
                    ty = gModelHitPos[other].vy;
                } else if (gStormShotReturning[i] == 0) {
                    tx = gModelReflectorPos[other].vx;
                    tz = depth - gModelReflectorPos[other].vz - 0x12C;
                    ty = gModelReflectorPos[other].vy;
                } else if (gStormShotReturning[i] == 1) {
                    tx = gModelHitPos[i].vx;
                    ty = gModelHitPos[i].vy;
                    tz = gModelHitPos[i].vz;
                }
                if (gStormShotReturning[i] == 0) {
                    T = gStormShotFrame[i];
                    T = gStormShotLength[i] - T;
                } else {
                    T = gStormShotReturnFrame[i];
                    T = gStormShotLength[i] - T;
                }
                if (T != 0) {
                    if (NOT_PAUSED) {
                        gStormShotPos[i].vx += (tx - gStormShotPos[i].vx) / T;
                        gStormShotPos[i].vy += (ty - gStormShotPos[i].vy) / T;
                        gStormShotPos[i].vz += (tz - gStormShotPos[i].vz) / T;
                    }
                } else {
                    gStormShotPos[i].vx = tx;
                    gStormShotPos[i].vy = ty;
                    gStormShotPos[i].vz = tz;
                }
            }
            dy = ty - gStormShotStartPos[i].vy;
            dz = tz - gStormShotStartPos[i].vz;
            if (gStormShotReturning[i] == 0) {
                if (NOT_PAUSED) {
                    gStormShotFrame[i]++;
                }
            } else {
                if (NOT_PAUSED) {
                    gStormShotReturnFrame[i]++;
                }
                if (gStormShotReturnFrame[i] == gStormShotLength[i] + 1) {
                    gStormShotReturnFrame[i] = gStormShotLength[i];
                    if (gStormShotReturnHitFrame[i] >= 6) {
                        gStormShotFrame[i] = 0;
                        gFxOn[5][i] = 0;
                        gFxDone[5][i] = 1;
                    } else if (NOT_PAUSED) {
                        gStormShotReturnHitFrame[i]++;
                    }
                }
            }
            if (gStormShotFrame[i] > gStormShotLength[i]) {
                gStormShotFrame[i] = gStormShotLength[i];
                if (gStormShotHitFrame[i] >= 6) {
                    if (gFxOn[5][i] == 2) {
                        if (gStormShotHitFrame[i] >= 0x10) {
                            if (gStormShotReturning[i] == 0) {
                                gStormShotStartPos[i].vx = gStormShotPos[i].vx;
                                gStormShotStartPos[i].vy = gStormShotPos[i].vy;
                                gStormShotStartPos[i].vz = gStormShotPos[i].vz;
                            }
                            gStormShotReturning[i] = 1;
                        } else {
                            if (NOT_PAUSED) {
                                gStormShotHitFrame[i]++;
                            }
                        }
                    } else {
                        gStormShotHitFrame[i] = 6;
                        gStormShotFrame[i] = 0;
                        gFxOn[5][i] = 0;
                        gFxDone[5][i] = 1;
                    }
                } else {
                    if (NOT_PAUSED) {
                        gStormShotHitFrame[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    obj = &gFighterModels[0][5];
                    if (K != 0) {
                        obj++;
                    }
                } else {
                    obj = &gFighterModels[1][5];
                    if (K != 0) {
                        obj++;
                    }
                }
                gShotModelRot.vx = 0;
                gShotModelRot.vy = 0;
                if (K == 0) {
                    if (NOT_PAUSED) {
                        gShotModelRot.vz += 0x118;
                    }
                }
                RotMatrixZYX(&gShotModelRot, &rot);
                gModelScale.vx = gShotHitScaleXy[big[i]][gStormShotHitFrame[i]];
                gModelScale.vz = gShotHitScaleZ[big[i]][gStormShotHitFrame[i]];
                gModelScale.vy = gShotHitScaleXy[big[i]][gStormShotHitFrame[i]];
                ScaleMatrix(&rot, &gModelScale);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = gStormShotPos[i].vx;
                obj->coord2->coord.t[1] = gStormShotPos[i].vy;
                a_5b = gShotHitOffsets[gStormShotHitFrame[i]] + 0x96;
                obj->coord2->coord.t[2] = gStormShotPos[i].vz + a_5b;
                GsGetLw(obj->coord2, &ls);
                GsSetLightMatrix(&ls);
                GsGetLs(obj->coord2, &ls);
                GsSetLsMatrix(&ls);
                SMOOTH_MODEL(1);
                GsSortObject4(obj, &gOt1[gActiveBuffer], 4, (s32 *)PS1_ADDR(0x1F800000));
                SMOOTH_MODEL(0);
            }
            Model_SetObjPos(obj, gStormShotPos[i].vx, gStormShotPos[i].vy, gStormShotPos[i].vz);
            C = 6;
            if (gFxSizeClass[i] == 0) {
                N2 = (u16)gStormShotFrame[i] * 4;
                if (N2 >= 0x28) {
                    N2 = 0x28;
                }
                LIM = 0x9C4;
                if ((gStormShotHitFrame[i] != 0 && gStormShotReturning[i] == 0) || (gStormShotReturnHitFrame[i] != 0 && gStormShotReturning[i] == 1)) {
                    if (gStormShotReturnHitFrame[i] != 0) {
                        T = gStormShotReturnHitFrame[i];
                    } else {
                        T = gStormShotHitFrame[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = gStormShotPos[i].vz - gStormShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                } else {
                    T = gStormShotPos[i].vz - gStormShotStartPos[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (gStormShotReturning[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N2; K++) {
                    T = gStormShotSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T >= 14) {
                        T = 0;
                    }
                    gStormShotSteps[i][K] = T;
                    c = T & 1;
                    w_5a = T + (T << 1);
                    SX = gShotTrailPaths[K][w_5a];
                    SY = gShotTrailPaths[K][w_5a + 1];
                    Z = gShotTrailPaths[K][w_5a + 2];
                    if (gStormShotReturning[i] == 1) {
                        Z = -Z + 0xFA;
                    }
                    if (dy != 0 && dz != 0) {
                        SY += dy * Z / dz;
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = Z;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gStormShotPrims[gFxBufferSet][c][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    ZP = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_5a = gShotTrailSizes[K] * 1000 / (ZP + 1000);
                        SX = gStormShotPrims[gFxBufferSet][c][K].x0;
                        SY = gStormShotPrims[gFxBufferSet][c][K].y0;
                        p_5a = &gStormShotPrims[gFxBufferSet][c][K];
                        gFxCurPrim = p_5a;
                        ((u32 *)p_5a)[2] = (SX - r_5a) + ((SY + r_5a) << 16);
                        ((u32 *)p_5a)[4] = (SX - r_5a) + ((SY - r_5a) << 16);
                        ((u32 *)p_5a)[6] = (SX + r_5a) + ((SY + r_5a) << 16);
                        ((u32 *)p_5a)[8] = (SX + r_5a) + ((SY - r_5a) << 16);
                        if (Z < 0) {
                            Z = -Z;
                        }
                        if (Z < LIM) {
                            A = ((LIM - Z) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gStormShotPrims[gFxBufferSet][c][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStormShotPrims[gFxBufferSet][c][K]));
                        SMOOTH_PART(&gStormShotPrims[gFxBufferSet][c][K], K + 500 * (T >= 12) + 1000 * gStormShotReturning[i], T);
                    }
                }
            } else {
                N2 = 10;
                LIM = gStormShotTrailDepths[10];
                T = gStormShotPos[i].vz - gStormShotStartPos[i].vz;
                if (T < 0) {
                    T = -T;
                }
                if (T < LIM) {
                    LIM = T;
                    if (T < 0x50) {
                        LIM = 0x50;
                    }
                }
                for (K = 0; K < N2; K++) {
                    T = gStormShotMediumSteps[i][K];
                    if (NOT_PAUSED) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    gStormShotMediumSteps[i][K] = T;
                    if (NOT_PAUSED) {
                        gStormShotAnglesY[i][K] += 0x50;
                    }
                    SX = (u32)(rcossin_tbl[gStormShotAnglesX[i][K] & 0xFFF].c * C * T) >> 12;
                    SZ = gStormShotTrailDepths[T];
                    SY = (u32)(rcossin_tbl[gStormShotAnglesY[i][K] & 0xFFF].s * C * T) >> 13;
                    if (gStormShotReturning[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((gStormShotHitFrame[i] != 0 && gStormShotReturning[i] == 0) || (gStormShotReturnHitFrame[i] != 0 && gStormShotReturning[i] == 1)) {
                        if (gStormShotReturnHitFrame[i] != 0) {
                            T = gStormShotReturnHitFrame[i];
                        } else {
                            T = gStormShotHitFrame[i];
                        }
                        d_5a = LIM - (LIM - 0x50) * T / 16;
                        N = (d_5a << 8) / LIM;
                        SZ = SZ * d_5a / LIM;
                    }
                    ZP = -SZ + 0xFA;
                    if (gStormShotReturning[i] == 1) {
                        ZP = -SZ;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LIM) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    gFxVerts[0].vx = SX;
                    gFxVerts[0].vy = SY;
                    gFxVerts[0].vz = ZP;
                    gte_ldv0(&gFxVerts[0]);
                    gte_ldv1(&gFxVerts[0]);
                    gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gShotMediumPrims[gFxBufferSet][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_5b = ((gStormShotMediumSteps[i][K] * (N * 5 << 2) >> 8) + 10);
                        r_5c = r_5b * 1000 / (Z + 1000);
                        py_5b = ((gStormShotMediumSteps[i][K] * ((N << 3) - N) >> 8) + 0x14);
                        py_5c = py_5b * 1000 / (Z + 1000);
                        SX = gShotMediumPrims[gFxBufferSet][K].x0;
                        SY = gShotMediumPrims[gFxBufferSet][K].y0;
                        p_5b = &gShotMediumPrims[gFxBufferSet][K];
                        gFxCurPrim = p_5b;
                        ((u32 *)p_5b)[2] = (SX - r_5c) + ((SY + py_5c) << 16);
                        ((u32 *)p_5b)[4] = (SX - r_5c) + ((SY - py_5c) << 16);
                        ((u32 *)p_5b)[6] = (SX + r_5c) + ((SY + py_5c) << 16);
                        ((u32 *)p_5b)[8] = (SX + r_5c) + ((SY - py_5c) << 16);
                        if (SZ >= LIM) {
                            A = 0x2E000000;
                        } else {
                            A = (LIM - SZ) * 84 / LIM;
                            B = A << 1;
                            A = (A << 9) + B + (A << 16) + 0x2E000000;
                        }
                        ((u32 *)gFxCurPrim)[1] = A;
                        setaddr(&gShotMediumPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gShotMediumPrims[gFxBufferSet][K]));
                        SMOOTH_PART(&gShotMediumPrims[gFxBufferSet][K], 100 + K + 1000 * gStormShotReturning[i], gStormShotMediumSteps[i][K]);
                    }
                }
            }
            if (NOT_PAUSED) {
                gStormArcPicture++;
            }
            if (gStormArcPicture >= 5) {
                gStormArcPicture = 0;
            }
            for (K = 0; K < 10; K++) {
                if (NOT_PAUSED) {
                    gStormArcAngles[i][K] += 0x14;
                }
                if (gFxSizeClass[i] != 0) {
                    if (K < 5) {
                        za_5a = -0x12C;
                        zb_5a = -0x32;
                        R_5A = 0x1E;
                        a_5f = 0x32;
                    } else {
                        za_5a = -0x96;
                        zb_5a = 0x32;
                        R_5A = 0x2B;
                        a_5f = 0x28;
                    }
                } else {
                    if (K < 5) {
                        za_5a = -0xC8;
                        zb_5a = -0x21;
                        R_5A = 0x14;
                        a_5f = 0x21;
                    } else {
                        za_5a = -0x64;
                        zb_5a = 0x21;
                        R_5A = 0x1C;
                        a_5f = 0x1A;
                    }
                }
                if (gStormShotReturning[i] == 0) {
                    gFxVerts[0].vz = -za_5a;
                    gFxVerts[1].vz = -zb_5a;
                } else {
                    gFxVerts[0].vz = za_5a + 0x12C;
                    gFxVerts[1].vz = zb_5a + 0x12C;
                }
                b_5c = gStormArcAngles[i][K] & 0xFFF;
                x_5a = rcossin_tbl[b_5c].c;
                y_5a = rcossin_tbl[b_5c].s;
                gFxVerts[0].vx = R_5A * x_5a >> 10;
                gFxVerts[1].vx = a_5f * x_5a >> 10;
                h_5a = R_5A * y_5a;
                gFxVerts[0].vy = h_5a >> 10;
                gFxVerts[1].vy = a_5f * y_5a >> 10;
                c_5d = (gStormArcAngles[i][K] + 0x334) & 0xFFF;
                x_5b = rcossin_tbl[c_5d].c;
                y_5b = rcossin_tbl[c_5d].s;
                gFxVerts[2].vz = gFxVerts[0].vz;
                gFxVerts[3].vz = gFxVerts[1].vz;
                gFxVerts[2].vx = R_5A * x_5b >> 10;
                gFxVerts[3].vx = a_5f * x_5b >> 10;
                gFxVerts[2].vy = R_5A * y_5b >> 10;
                gFxVerts[3].vy = a_5f * y_5b >> 10;
                gte_ldv3c(&gFxVerts[0]);
                gte_rtpt();
                tt_5a = gStormArcPicture + gStormArcPhases[i][K];
                while (tt_5a >= 5) {
                    tt_5a -= 5;
                }
                gte_stsxy3_ft4(&gStormArcPrims[gFxBufferSet][tt_5a][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy0(&gStormArcPrims[gFxBufferSet][tt_5a][K].x3);
                    setaddr(&gStormArcPrims[gFxBufferSet][tt_5a][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStormArcPrims[gFxBufferSet][tt_5a][K]));
                    SMOOTH_PART(&gStormArcPrims[gFxBufferSet][tt_5a][K], 200 + K + 1000 * gStormShotReturning[i], 0);
                }
            }
            LIM = 0x7D0;
            if ((gStormShotHitFrame[i] != 0 && gStormShotReturning[i] == 0) || (gStormShotReturnHitFrame[i] != 0 && gStormShotReturning[i] == 1)) {
                if (gStormShotReturnHitFrame[i] != 0) {
                    T = gStormShotReturnHitFrame[i];
                } else {
                    T = gStormShotHitFrame[i];
                }
                LIM -= (LIM - 0x50) * T / 16;
            }
            T = gStormShotPos[i].vz - gStormShotStartPos[i].vz;
            if (T < 0) {
                T = -T;
            }
            if (T < LIM) {
                LIM = T;
                if (T < 0x50) {
                    LIM = 0x50;
                }
            }
            for (K = 10; K < 14; K++) {
                j_5a = K - 10;
                if (gFxSizeClass[i] != 0) {
                    R_5B = tblA.v[j_5a][0];
                    q1_5a = tblA.v[j_5a][1];
                    q2_5a = tblA.v[j_5a][2];
                    q3_5a = tblA.v[j_5a][3];
                    za_5a = tblA.v[j_5a][4];
                    zb_5a = tblA.v[j_5a][5];
                } else {
                    R_5B = tblB.v[j_5a][0];
                    q1_5a = tblB.v[j_5a][1];
                    q2_5a = tblB.v[j_5a][2];
                    q3_5a = tblB.v[j_5a][3];
                    za_5a = tblB.v[j_5a][4];
                    zb_5a = tblB.v[j_5a][5];
                }
                b_5d = LIM * zb_5a >> 10;
                zb_5a = -b_5d;
                if (gStormShotReturning[i] != 0) {
                    za_5a = -za_5a + 0x12C;
                    zb_5a = b_5d + 0x12C;
                }
                if (dy != 0 && dz != 0) {
                    a_5g = dy * za_5a / dz;
                    b_5e = dy * zb_5a / dz;
                    R_5B += a_5g;
                    q1_5a += a_5g;
                    q2_5a += b_5e;
                    q3_5a += b_5e;
                }
                gFxVerts[0].vx = 0;
                gFxVerts[0].vy = R_5B;
                gFxVerts[0].vz = za_5a;
                gFxVerts[1].vx = 0;
                gFxVerts[1].vy = q1_5a;
                gFxVerts[1].vz = za_5a;
                gFxVerts[2].vx = 0;
                gFxVerts[2].vy = q2_5a;
                gFxVerts[2].vz = zb_5a;
                gFxVerts[3].vx = 0;
                gFxVerts[3].vy = q3_5a;
                gFxVerts[3].vz = zb_5a;
                gte_ldv3c(&gFxVerts[0]);
                gte_rtpt();
                tt_5a = gStormArcPicture + gStormArcPhases[i][K];
                while (tt_5a >= 5) {
                    tt_5a -= 5;
                }
                gte_stsxy3_ft4(&gStormArcPrims[gFxBufferSet][tt_5a][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy0(&gStormArcPrims[gFxBufferSet][tt_5a][K].x3);
                    setaddr(&gStormArcPrims[gFxBufferSet][tt_5a][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStormArcPrims[gFxBufferSet][tt_5a][K]));
                    SMOOTH_PART(&gStormArcPrims[gFxBufferSet][tt_5a][K], 200 + K + 1000 * gStormShotReturning[i], 0);
                }
            }
        }
    }
    /* END E5 BODY */
    /* BEGIN E6 BODY */
    /* Effect 6: 0x800A7468-0x800A7C0C */
    SMOOTH_PLACE(6, i, 0);
    if (gFxOn[6][i] != 0) {
        u16 e6f_6a;
        s32 a_6a;
        s32 a_6b;
        u16 e6f_6b;
        s32 a_6c;
        s32 c_6a;
        POLY_FT4 *p_6a;
        e6f_6a = gFxOn[6][i];
        if (gHitBurstFrame[i] >= 12) {
            a_6a = e6f_6a & 0xFF;
            if (a_6a == 1) {
                if (gFxDone[15][i] == 0 && gFxOn[15][i] == 0) {
                    gFxOn[15][i] = (e6f_6a & 0xF00) + 1;
                } else if (gFxDone[15][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 2) {
                if (gFxDone[15][i] == 0 && gFxOn[15][i] == 0) {
                    gFxOn[15][i] = (e6f_6a & 0xF00) + 2;
                } else if (gFxDone[15][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 3) {
                if (gFxDone[16][i] == 0 && gFxOn[16][i] == 0) {
                    gFxOn[16][i] = (e6f_6a & 0xF00) + 1;
                } else if (gFxDone[16][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 4) {
                if (gFxDone[16][i] == 0 && gFxOn[16][i] == 0) {
                    gFxOn[16][i] = (e6f_6a & 0xF00) + 2;
                } else if (gFxDone[16][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 5) {
                if (gFxDone[17][i] == 0 && gFxOn[17][i] == 0) {
                    gFxOn[17][i] = (e6f_6a & 0xF00) + 1;
                } else if (gFxDone[17][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 6) {
                if (gFxDone[17][i] == 0 && gFxOn[17][i] == 0) {
                    gFxOn[17][i] = (e6f_6a & 0xF00) + 2;
                } else if (gFxDone[17][i] == 1) {
                e6_kill:
                    gFxOn[6][i] = 0;
                    gFxDone[6][i] = 1;
                    gHitBurstFrame[i] = 0;
                    goto e6_end;
                }
            }
        }
        if (gHitBurstFrame[i] < 24) {
            obj = gFighterModels[i];
            a_6b = gFxOn[6][i] & 0xFF;
            if (a_6b == 1 || a_6b == 3 || a_6b == 5) {
                T = gModelHitPos[i].vx;
                PX = gModelHitPos[i].vy;
                Q = gModelHitPos[i].vz;
            } else {
                T = -gModelHitPos[other].vx;
                PX = gModelHitPos[other].vy;
                Q = depth - gModelHitPos[other].vz - 0xB4;
            }
            Model_SetObjPos(obj, T, PX, Q);
            gHitBurstPartCount = 6;
            N2 = gHitBurstFrame[i];
            for (K = 0; K < gHitBurstPartCount; K++) {
                PX = gHitBurstPictures[K][N2];
                if (PX != 0xFF) {
                    gFxVerts[0].vx = gHitBurstOffsets[K >> 1];
                    gFxVerts[0].vy = gHitBurstOffsets[(K >> 1) + 1];
                    gFxVerts[0].vz = 0x8C - K * 20;
                    gte_ldv0(&gFxVerts[0]); gte_ldv1(&gFxVerts[0]); gte_ldv2(&gFxVerts[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&gHitBurstPrims[gFxBufferSet][PX][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        W = gHitBurstSizes[K] * 1000 / (Z + 0x3E8);
                        e6f_6b = gFxOn[6][i];
                        if ((e6f_6b & 0xF00) == 0x200) {
                            W <<= 1;
                        }
                        T = gHitBurstLights[K][N2];
                        a_6c = 0x3C5C;
                        c_6a = e6f_6b & 0xFF;
                        if (c_6a >= 3) {
                            if (c_6a < 5) {
                                a_6c = 0x3C9F;
                            } else {
                                a_6c = 0x3CDF;
                            }
                        }
                        /* REFACTOR(count): a dead read, no code. It is a second set of the
                         * address of gFxOn[6][i] in another block. loop.c then adds the
                         * two sets and moves the address out of the loop, as retail does. */
                        c_6a = gFxOn[6][i];
                        gHitBurstPrims[gFxBufferSet][PX][K].clut = a_6c;
                        SX = gHitBurstPrims[gFxBufferSet][PX][K].x0;
                        SY = gHitBurstPrims[gFxBufferSet][PX][K].y0;
                        p_6a = &gHitBurstPrims[gFxBufferSet][PX][K];
                        gFxCurPrim = p_6a;
                        ((u32 *)p_6a)[2] = (SX - W) + ((SY + W) << 16);
                        ((u32 *)p_6a)[4] = (SX - W) + ((SY - W) << 16);
                        ((u32 *)p_6a)[6] = (SX + W) + ((SY + W) << 16);
                        ((u32 *)p_6a)[8] = (SX + W) + ((SY - W) << 16);
                        gHitBurstPrims[gFxBufferSet][PX][K].r0 = T;
                        gHitBurstPrims[gFxBufferSet][PX][K].g0 = T;
                        gHitBurstPrims[gFxBufferSet][PX][K].b0 = T;
                        setaddr(&gHitBurstPrims[gFxBufferSet][PX][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                        setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gHitBurstPrims[gFxBufferSet][PX][K]));
                        SMOOTH_PART(&gHitBurstPrims[gFxBufferSet][PX][K], K, 0);
                    }
                }
            }
            if (NOT_PAUSED) {
                gHitBurstFrame[i]++;
            }
        }
    }
e6_end:
    /* END E6 BODY */
    /* Effect 7: 0x800A7C10-0x800A8050 */
    SMOOTH_PLACE(7, i, 0);
    if (gFxOn[7][i] != 0) {
        s32 a_7a;
        s32 b_7a;
        s32 f_7a;
        Model_SetObjPos(obj, gModelReflectorPos[other].vx, gModelReflectorPos[other].vy,
                      -0x28 - gModelReflectorPos[other].vz + depth);
        T = gReflectBurstFrame[i];
        if (NOT_PAUSED) {
            T++;
        }
        if (T >= 24) {
            T = 0;
            gFxOn[7][i] = 0;
            gFxDone[7][i] = 1;
        }
        gReflectBurstFrame[i] = T;
        for (K = 0; K < gReflectBurstVertCount; K++) {
            gFxVerts[K].vx = gReflectBurstVerts[K].vx * T >> 2;
            gFxVerts[K].vy = gReflectBurstVerts[K].vy * T >> 2;
            gFxVerts[K].vz = gReflectBurstVerts[K].vz * T >> 2;
        }
        gFxReadPtr = gReflectBurstFaces;
        for (K = 0; K < gReflectBurstFaceCount; K++) {
            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[0]]);
            gte_ldv1(&gFxVerts[((s16 *)gFxReadPtr)[1]]);
            gte_ldv2(&gFxVerts[((s16 *)gFxReadPtr)[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&gReflectBurstPrims[gFxBufferSet][K]);
            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[3]]);
            gte_rtpt();
            gte_stsxy0(&gReflectBurstPrims[gFxBufferSet][K].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a_7a = gReflectBurstFrame[i];
                if (a_7a >= 8) {
                    a_7a -= 8;
                    B = 0x28 - (a_7a * 5 >> 1);
                    b_7a = B >> 1;
                    A = 0x9E - (a_7a * 79 >> 3);
                } else {
                    A = 0x9E;
                    B = 0x28;
                    b_7a = 0x14;
                }
                f_7a = gFxOn[7][i];
                if (f_7a == 2) {
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                } else if (f_7a == 3) {
                    A = 1 + (A << 8) + (A << 16) + 0x2E000000;
                } else {
                    A = A + (B << 8) + (b_7a << 16) + 0x2E000000;
                }
                gFxCurPrim = &gReflectBurstPrims[gFxBufferSet][K];
                ((PrimWords *)gFxCurPrim)->w[1] = A;
                setaddr(&gReflectBurstPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gReflectBurstPrims[gFxBufferSet][K]));
                SMOOTH_PART(&gReflectBurstPrims[gFxBufferSet][K], K, 0);
            }
            gFxReadPtr += 26;
        }
    }
    /* Effect 8: 0x800A8050-0x800A8438 */
    SMOOTH_PLACE(8, i, 0);
    if (gFxOn[8][i] != 0) {
        s32 f_8a;
        s32 a_8a;
        Model_SetObjPos(obj, gModelReflectorPos[other].vx, gModelReflectorPos[other].vy,
                      -0x28 - gModelReflectorPos[other].vz + depth);
        T = gFxReflectFrame[i];
        if (NOT_PAUSED) {
            T++;
        }
        if (T >= 24) {
            T = 0;
            gFxOn[8][i] = 0;
            gFxDone[8][i] = 1;
        }
        gFxReflectFrame[i] = T;
        /* Not retail: retail computes t * 3 after the loop-count test (a
         * hoist out of the loop). Written in the loop as vx * (t * 3),
         * fold makes (vx * 3) * t. */
        for (K = 0; K < gReflectStormVertCount; K++) {
            gFxVerts[K].vx = gReflectStormVerts[K].vx * (f_8a = T * 3) >> 4;
            gFxVerts[K].vy = gReflectStormVerts[K].vy * f_8a >> 4;
            gFxVerts[K].vz = gReflectStormVerts[K].vz * f_8a >> 4;
        }
        gFxReadPtr = gReflectStormFaces;
        for (K = 0; K < gReflectStormFaceCount; K++) {
            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[0]]);
            gte_ldv1(&gFxVerts[((s16 *)gFxReadPtr)[1]]);
            gte_ldv2(&gFxVerts[((s16 *)gFxReadPtr)[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&gReflectStormPrims[gFxBufferSet][K]);
            gte_ldv0(&gFxVerts[((s16 *)gFxReadPtr)[3]]);
            gte_rtpt();
            gte_stsxy0(&gReflectStormPrims[gFxBufferSet][K].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a_8a = gFxReflectFrame[i];
                if (a_8a >= 8) {
                    A = 0x80 - (a_8a - 8) * 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                } else {
                    A = 0x2E808080;
                }
                gFxCurPrim = &gReflectStormPrims[gFxBufferSet][K];
                ((PrimWords *)gFxCurPrim)->w[1] = A;
                setaddr(&gReflectStormPrims[gFxBufferSet][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gReflectStormPrims[gFxBufferSet][K]));
                SMOOTH_PART(&gReflectStormPrims[gFxBufferSet][K], K, 0);
            }
            gFxReadPtr += 26;
        }
    }
    /* Effect 9: 0x800A843C-0x800A8A1C */
    SMOOTH_PLACE(9, i, 0);
    if (gFxOn[9][i] != 0) {
        s32 tm_9a;
        s16 n_9a;
        s32 sc_9a;
        s16 r_9a;
        POLY_FT4 *p_9a;
        if (i == 0) {
            obj = gFighterModels[0];
        } else {
            obj = gFighterModels[1];
        }
        Model_SetObjPos(obj, 0, 0, 0);
        n_9a = 7;
        tm_9a = gStrikeImpactFrame[i];
        for (K = 1; K < 0x30; K++) {
            /* In the loop: loop.c then hoists tm << 8 and its sign (the
             * sra 31 of the divide by 30), as retail does. Set before the
             * loop, the sra stays in the loop. */
            sc_9a = tm_9a << 8;
            if (tm_9a == 0) {
                if (gFxCritical[i] == 0) {
                    gStrikeImpactSpeeds[i][K].vy = gStrikeImpactStartY[K];
                    gStrikeImpactSpeeds[i][K].vx = gStrikeImpactStartX[K];
                    gStrikeImpactSpeeds[i][K].vz = -gStrikeImpactStartZ[K];
                } else {
                    gStrikeImpactSpeeds[i][K].vy = gCriticalImpactStartY[K];
                    gStrikeImpactSpeeds[i][K].vx = gCriticalImpactStartX[K];
                    gStrikeImpactSpeeds[i][K].vz = -gCriticalImpactStartZ[K];
                }
                gStrikeImpactPositions[i][K].vx = -gModelHitPos[other].vx;
                gStrikeImpactPositions[i][K].vy = K * 10 + (s16)(gModelHitPos[other].vy - 0x78);
                gStrikeImpactPositions[i][K].vz = depth - ((u16)gModelHitPos[other].vz - 6);
            }
            if (NOT_PAUSED) {
                gStrikeImpactSpeeds[i][K].vy -= 2;
                gStrikeImpactPositions[i][K].vx += gStrikeImpactSpeeds[i][K].vx;
                gStrikeImpactPositions[i][K].vy += gStrikeImpactSpeeds[i][K].vy;
                gStrikeImpactPositions[i][K].vz += gStrikeImpactSpeeds[i][K].vz;
            }
            if (gStrikeImpactPositions[i][K].vy < 0) {
                gStrikeImpactPositions[i][K].vy = 0;
                gStrikeImpactSpeeds[i][K].vz >>= 1;
            }
            gte_ldv0(&gStrikeImpactPositions[i][K]);
            gte_ldv1(&gStrikeImpactPositions[i][K]);
            gte_ldv2(&gStrikeImpactPositions[i][K]);
            gte_rtpt();
            gte_stsxy3_ft4(&gFireShotPrims[gFxBufferSet][1][K]);
            gte_avsz3();
            gte_stszotz(&otz);
            Z = otz;
            SX = gFireShotPrims[gFxBufferSet][1][K].x0;
            SY = gFireShotPrims[gFxBufferSet][1][K].y0;
            otz = Z >> 4;
            if ((u32)otz < 0x400) {
                if (gFxCritical[i] != 0) {
                    n_9a = gCriticalImpactSizes[K];
                }
                r_9a = (n_9a << 10) / (Z + 0x400);
                p_9a = &gFireShotPrims[gFxBufferSet][1][K];
                gFxCurPrim = p_9a;
                A = 0x100 - sc_9a / 30;
                ((u32 *)p_9a)[2] = (SX + r_9a) + ((SY + r_9a) << 16);
                ((u32 *)p_9a)[4] = (SX + r_9a) + ((SY - r_9a) << 16);
                ((u32 *)p_9a)[6] = (SX - r_9a) + ((SY + r_9a) << 16);
                ((u32 *)p_9a)[8] = (SX - r_9a) + ((SY - r_9a) << 16);
                if (gStrikeImpactFrame[i] < K / 2 && gFxCritical[i] != 0) {
                    A = A + (A << 8) + (A << 16) + 0x2C000000;
                } else {
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                }
                ((u32 *)gFxCurPrim)[1] = A;
                setaddr(&gFireShotPrims[gFxBufferSet][1][K], getaddr(&gOt1[gActiveBuffer].org[otz]));
                setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gFireShotPrims[gFxBufferSet][1][K]));
                SMOOTH_PART(&gFireShotPrims[gFxBufferSet][1][K], K, 0);
            }
        }
        if (NOT_PAUSED) {
            gStrikeImpactFrame[i]++;
        }
        if (gStrikeImpactFrame[i] >= 0x1E) {
            gStrikeImpactFrame[i] = 0;
            gFxOn[9][i] = 0;
            gFxDone[9][i] = 1;
        }
    }
/* BEGIN E10 BODY */
    /* Effect 10: 0x800A8A1C-0x800A9F08 */
    SMOOTH_PLACE(10, i, 0);
    if (gFxOn[10][i] != 0) {
        s16 n_10a;
        s16 z_10a;
        s16 r_10a;
        s32 c_10b;
        s16 px_10a;
        s32 g_10a;
        s32 y_10a;
        s16 qy_10a;
        s16 qx1_10a;
        POLY_FT4 *p_10a;
        s16 z_10b;
        s16 r_10b;
        s32 c_10c;
        s16 px_10b;
        s32 g_10b;
        s32 y_10b;
        s16 qy_10b;
        s16 qx1_10b;
        POLY_FT4 *p_10b;
        POLY_FT4 *p_10c;
        if (i == 0) {
            obj = gFighterModels[0];
        } else {
            obj = gFighterModels[1];
        }
        Model_SetObjPos(obj, 0, 0, 0);
        gStrikeTrailCount = 4;
        if (gFxCritical[i] != 0) {
            gStrikeTrailCount = 5;
        }
        gStrikeLength = 0xC;
        if (gFxOn[10][i] == 1) {
            if (gStrikeFrame[i] == 0) {
                gStrikeAimOffsetX[i] = (gModelWeaponPos[i].vx - (s16)gModelHitPos[other].vx) * 800 /
                                (depth - (s16)gModelHitPos[other].vz);
            }
            if (gStrikeFrame[i] < 8) {
                ty = gModelHitPos[other].vy;
                tx = -gModelHitPos[other].vx - gStrikeAimOffsetX[i];
                tz = depth - gModelHitPos[other].vz + 0x320;
                gStrikeTargetX[i] = tx;
                gStrikeTargetY[i] = ty;
                gStrikeTargetZ[i] = tz;
            } else {
                tx = gStrikeTargetX[i];
                ty = gStrikeTargetY[i];
                tz = gStrikeTargetZ[i];
            }
            N = 0x100;
        } else {
            if (gStrikeFrame[i] == 0) {
                gStrikeAimOffsetX[i] = (gModelWeaponPos[i].vx - (s16)gModelHitPos[other].vx) * 800 /
                                (depth - (s16)gModelHitPos[other].vz);
            }
            ty = gModelHitPos[other].vy;
            tx = -gModelHitPos[other].vx - gStrikeAimOffsetX[i];
            tz = depth - gModelHitPos[other].vz + 0x320;
            N = 0x100 - gStrikeFrame[i] * 52;
            if (N < 0) {
                N = 0;
            }
        }
        if (gStrikeFrame[i] == 0) {
            gStrikePos[i].vx = gModelWeaponPos[i].vx;
            gStrikePos[i].vy = gModelWeaponPos[i].vy;
            gStrikePos[i].vz = gModelWeaponPos[i].vz;
            gStrikeStartPos[i].vx = gStrikePos[i].vx;
            gStrikeStartPos[i].vy = gStrikePos[i].vy;
            gStrikeStartPos[i].vz = gStrikePos[i].vz;
            gStrikeDepth[i] = tz - gStrikeStartPos[i].vz;
        } else {
            n_10a = gStrikeLength - gStrikeFrame[i];
            if (n_10a != 0) {
                if (NOT_PAUSED) {
                    gStrikePos[i].vx += (tx - gStrikePos[i].vx) / n_10a;
                    gStrikePos[i].vy += (ty - gStrikePos[i].vy) / n_10a;
                    gStrikePos[i].vz += (tz - gStrikePos[i].vz) / n_10a;
                }
            } else {
                gStrikePos[i].vx = tx;
                gStrikePos[i].vy = ty;
                gStrikePos[i].vz = tz;
            }
        }
        if (gFxSizeClass[i] == 0) {
            for (LIM = 0; LIM < gStrikeTrailCount; LIM++) {
                if (gStrikeFrame[i] == 0) {
                    z_10a = gStrikePos[i].vz;
                } else if (gFxCritical[i] == 0) {
                    z_10a = gStrikePos[i].vz - LIM * (gStrikeFrame[i] * 20 + 100);
                } else {
                    z_10a = gStrikePos[i].vz - LIM * (gStrikeFrame[i] * 40 + 100);
                }
                if (z_10a < gStrikeStartPos[i].vz) {
                    z_10a = gStrikeStartPos[i].vz;
                }
                r_10a = z_10a - gStrikeStartPos[i].vz;
                c_10b = (tx - gStrikeStartPos[i].vx) * r_10a / gStrikeDepth[i];
                px_10a = (r_10a << 8) / gStrikeDepth[i];
                g_10a = (ty - gStrikeStartPos[i].vy) * r_10a / gStrikeDepth[i];
                px_10a += 0xC8;
                y_10a = (tx - gStrikeStartPos[i].vx) * (px_10a + r_10a) / gStrikeDepth[i];
                SY = gStrikeStartPos[i].vx + c_10b;
                qy_10a = gStrikeStartPos[i].vy + g_10a;
                qx1_10a = gStrikeStartPos[i].vx + y_10a;
                T = px_10a;
                if (gFxCritical[i] != 0) {
                    T = px_10a << 1;
                }
                if (LIM == 4) {
                    gFxVerts[0].vx = u268 - 0x12C;
                    gFxVerts[0].vy = u250;
                    gFxVerts[0].vz = u248;
                    gFxVerts[1].vx = u260 - 0x12C;
                    gFxVerts[1].vy = u258;
                    gFxVerts[1].vz = u240;
                    gFxVerts[2].vx = u268 + 0x12C;
                    gFxVerts[2].vy = u250;
                    gFxVerts[2].vz = u248;
                    gFxVerts[3].vx = u260 + 0x12C;
                    gFxVerts[3].vy = u258;
                    gFxVerts[3].vz = u240;
                } else {
                    gFxVerts[0].vx = qx1_10a;
                    gFxVerts[0].vy = qy_10a + px_10a;
                    gFxVerts[0].vz = z_10a + T;
                    gFxVerts[1].vx = SY;
                    gFxVerts[1].vy = qy_10a + px_10a;
                    gFxVerts[1].vz = z_10a;
                    gFxVerts[2].vx = qx1_10a;
                    gFxVerts[2].vy = qy_10a - px_10a;
                    gFxVerts[2].vz = z_10a + T;
                    gFxVerts[3].vx = SY;
                    gFxVerts[3].vy = qy_10a - px_10a;
                    gFxVerts[3].vz = z_10a;
                }
                if (LIM == 0) {
                    u268 = qx1_10a;
                    u248 = z_10a + T;
                    u238 = z_10a;
                    u250 = qy_10a;
                } else if (LIM == 3) {
                    u260 = SY;
                    u240 = z_10a;
                    u258 = qy_10a;
                }
                if (gFxCritical[i] != 0 && LIM == 1) {
                    z_10a += T;
                    u238 = z_10a;
                }
                gte_ldv3c(&gFxVerts[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&gStrikeTrailSmallPrims[gFxBufferSet][LIM]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy0(&gStrikeTrailSmallPrims[gFxBufferSet][LIM].x3);
                    if (LIM == 0 || LIM == 4) {
                        A = 0xB2;
                    } else {
                        A = (gStrikeTrailCount - LIM) * 5 + 0xA;
                    }
                    A = A * N >> 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    p_10a = &gStrikeTrailSmallPrims[gFxBufferSet][LIM];
                    ((u32 *)p_10a)[1] = A;
                    gFxCurPrim = p_10a;
                    if (gFxCritical[i] != 0) {
                        gStrikeTrailSmallPrims[gFxBufferSet][LIM].clut = gCriticalTrailSmallCluts[gStrikeFrame[i] & 3];
                    } else {
                        gStrikeTrailSmallPrims[gFxBufferSet][LIM].clut = 0x3D1F;
                    }
                    setaddr(&gStrikeTrailSmallPrims[gFxBufferSet][LIM], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStrikeTrailSmallPrims[gFxBufferSet][LIM]));
                    SMOOTH_PART(&gStrikeTrailSmallPrims[gFxBufferSet][LIM], LIM, 0);
                }
            }
        } else {
            for (LIM = 0; LIM < gStrikeTrailCount; LIM++) {
                if (gStrikeFrame[i] == 0) {
                    z_10b = gStrikePos[i].vz;
                } else {
                    z_10b = gStrikePos[i].vz - LIM * (gStrikeFrame[i] * 20 + 100);
                }
                if (z_10b < gStrikeStartPos[i].vz) {
                    z_10b = gStrikeStartPos[i].vz;
                }
                r_10b = z_10b - gStrikeStartPos[i].vz;
                c_10c = (tx - gStrikeStartPos[i].vx) * r_10b / gStrikeDepth[i];
                px_10b = (r_10b << 8) / gStrikeDepth[i];
                g_10b = (ty - gStrikeStartPos[i].vy) * r_10b / gStrikeDepth[i];
                px_10b += 0xC8;
                y_10b = (tx - gStrikeStartPos[i].vx) * ((s16)(px_10b * 2) + r_10b) / gStrikeDepth[i];
                SY = gStrikeStartPos[i].vx + c_10c;
                qy_10b = gStrikeStartPos[i].vy + g_10b;
                qx1_10b = gStrikeStartPos[i].vx + y_10b;
                T = px_10b << 1;
                if (LIM == 4) {
                    gFxVerts[0].vx = u268 - 0x12C;
                    gFxVerts[0].vy = u250;
                    gFxVerts[0].vz = u248;
                    gFxVerts[1].vx = u260 - 0x12C;
                    gFxVerts[1].vy = u258;
                    gFxVerts[1].vz = u240;
                    gFxVerts[2].vx = u268 + 0x12C;
                    gFxVerts[2].vy = u250;
                    gFxVerts[2].vz = u248;
                    gFxVerts[3].vx = u260 + 0x12C;
                    gFxVerts[3].vy = u258;
                    gFxVerts[3].vz = u240;
                } else {
                    gFxVerts[0].vx = qx1_10b;
                    gFxVerts[0].vy = qy_10b + px_10b;
                    gFxVerts[0].vz = z_10b + T;
                    gFxVerts[1].vx = SY;
                    gFxVerts[1].vy = qy_10b + px_10b;
                    gFxVerts[1].vz = z_10b;
                    gFxVerts[2].vx = qx1_10b;
                    gFxVerts[2].vy = qy_10b - px_10b;
                    gFxVerts[2].vz = z_10b + T;
                    gFxVerts[3].vx = SY;
                    gFxVerts[3].vy = qy_10b - px_10b;
                    gFxVerts[3].vz = z_10b;
                }
                if (LIM == 0) {
                    u268 = qx1_10b;
                    u248 = z_10b + T;
                    u238 = z_10b;
                    u250 = qy_10b;
                } else if (LIM == 3) {
                    u260 = SY;
                    u240 = z_10b;
                    u258 = qy_10b;
                }
                if (gFxCritical[i] != 0 && LIM == 1) {
                    z_10b += T;
                    u238 = z_10b;
                }
                gte_ldv3c(&gFxVerts[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&gStrikeTrailLargePrims[gFxBufferSet][LIM]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&gFxVerts[3]);
                    gte_rtpt();
                    gte_stsxy0(&gStrikeTrailLargePrims[gFxBufferSet][LIM].x3);
                    if (LIM == 0 || LIM == 4) {
                        A = 0xB2;
                    } else {
                        A = (gStrikeTrailCount - LIM) * 5 + 0xA;
                    }
                    A = A * N >> 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    p_10b = &gStrikeTrailLargePrims[gFxBufferSet][LIM];
                    ((u32 *)p_10b)[1] = A;
                    gFxCurPrim = p_10b;
                    if (gFxCritical[i] != 0) {
                        gStrikeTrailLargePrims[gFxBufferSet][LIM].clut = gCriticalTrailLargeCluts[gStrikeFrame[i] & 3];
                    } else {
                        gStrikeTrailLargePrims[gFxBufferSet][LIM].clut = 0x3D5F;
                    }
                    setaddr(&gStrikeTrailLargePrims[gFxBufferSet][LIM], getaddr(&gOt1[gActiveBuffer].org[otz]));
                    setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStrikeTrailLargePrims[gFxBufferSet][LIM]));
                    SMOOTH_PART(&gStrikeTrailLargePrims[gFxBufferSet][LIM], LIM, 0);
                }
            }
        }
        T = 1;
        r_10c = gStrikeFrame[i];
        LIM = gStrikeSparkFrames[r_10c][0];
        for (KS = 0; KS < LIM; KS++) {
            gFxVerts[0].vy = gStrikeSparkFrames[r_10c][T++] + u250 - 0x50;
            if (gFxOn[10][i] == 1) {
                gFxVerts[0].vz = gStrikeSparkFrames[r_10c][T++] + u238;
            } else {
                gFxVerts[0].vz = u238 + (gStrikeSparkFrames[r_10c][T++] * 3 >> 2);
            }
            gFxVerts[1].vy = gFxVerts[0].vy + 0x28;
            gFxVerts[1].vz = gFxVerts[0].vz - 0xA0;
            gFxVerts[2].vy = gFxVerts[0].vy + 0xA0;
            gFxVerts[2].vz = gFxVerts[0].vz;
            gFxVerts[3].vy = gFxVerts[0].vy + 0x78;
            gFxVerts[3].vz = gFxVerts[0].vz - 0xA0;
            gFxVerts[0].vx = (tx - gStrikeStartPos[i].vx) *
                               (gFxVerts[0].vz - gStrikeStartPos[i].vz) / gStrikeDepth[i] + gStrikeStartPos[i].vx;
            gFxVerts[1].vx = (tx - gStrikeStartPos[i].vx) *
                               (gFxVerts[1].vz - gStrikeStartPos[i].vz) / gStrikeDepth[i] + gStrikeStartPos[i].vx;
            gFxVerts[2].vx = gFxVerts[0].vx;
            gFxVerts[3].vx = gFxVerts[1].vx;
            gte_ldv3c(&gFxVerts[0]);
            A = (u8)gStrikeSparkFrames[r_10c][T++];
            A = A * N >> 8;
            if (gFxCritical[i] != 0) {
                if ((r_10c & 3) == 1 || (r_10c & 3) == 3) {
                    A = A + (A << 8) + 0x2E000000;
                } else if ((r_10c & 3) == 2) {
                    A = (A << 8) + 0x2E000000;
                } else {
                    A = (A << 16) + 0x2E000000;
                }
            } else {
                A = A + (A << 8) + (A << 16) + 0x2E000000;
            }
            gte_rtpt();
            gte_stsxy3_ft4(&gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2]);
            gte_ldv0(&gFxVerts[3]);
            gte_rtpt();
            gte_stsxy0(&gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                p_10c = &gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2];
                ((u32 *)p_10c)[1] = A;
                setaddr(&gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2], getaddr(&gOt1[gActiveBuffer].org[otz]));
                gFxCurPrim = p_10c;
                setaddr(&gOt1[gActiveBuffer].org[otz], PS1_LINK(&gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2]));
                SMOOTH_PART(&gStrikeSparkPrims[gFxBufferSet][KS & 3][KS >> 2], 100 + KS, -(u8)gStrikeSparkFrames[r_10c][T - 1]);
            }
        }
        if (NOT_PAUSED) {
            gStrikeFrame[i]++;
        }
        if (gStrikeFrame[i] > gStrikeLength) {
            gStrikeFrame[i] = 0;
            gFxOn[10][i] = 0;
            gFxDone[10][i] = 1;
        }
    }
/* END E10 BODY */

    /* Effects 11-13: 0x800A9F0C-0x800A9F70 */
    SMOOTH_PLACE(11, i, 0);
    if (gFxOn[11][i] != 0) {
        Fx_DrawChargeFire10(i);
    }
    SMOOTH_PLACE(12, i, 0);
    if (gFxOn[12][i] != 0) {
        Fx_DrawChargeAqua10(i);
    }
    SMOOTH_PLACE(13, i, 0);
    if (gFxOn[13][i] != 0) {
        Fx_DrawChargeStorm10(i);
    }

    /* BEGIN E14 BODY */
    SMOOTH_PLACE(14, i, 0);
    if (gFxOn[14][i] != 0) {
        DVECTOR ring[34];
        s32 ringxy[34];
        s16 e14idx_14a;
        s16 n_14a;
        s16 k_14a;
        s32 e14len_14a;
        s16 e14c_14a;
        s32 sc_14a;
        s16 e14m_14a;
        POLY_FT4 *p_14a;
        s32 e14z_14a;
        POLY_FT3 *e14p3_14a;
        s32 a_14a;
        s16 e14c2_14a;
        s32 e14col_14c;
        e14idx_14a = gActiveBuffer + i * 2;
        if (gFxOn[14][i] == 1) {
            gDefeatFrame[i] = 0;
            gFxOn[14][i] = 2;
        }
        n_14a = gDefeatFrame[i] - 8;
        if (n_14a > 0) {
            for (k_14a = 0; k_14a < 2; k_14a++) {
                e14len_14a = 0x28;
                if (k_14a == 0) {
                    e14c_14a = ((0x28 - n_14a) << 7) / e14len_14a;
                    sc_14a = (n_14a << 12) / e14len_14a;
                    gFxRot.vy = n_14a * 20 + 0xCC;
                } else {
                    e14c_14a = (0x28 - n_14a) * 300 / e14len_14a;
                    if (e14c_14a >= 0x100) {
                        e14c_14a = 0xFF;
                    }
                    sc_14a = n_14a * 0xB00 / e14len_14a;
                    gFxRot.vy = n_14a * 10;
                }
                gFxRot.vz = 0;
                gFxRot.vx = 0;
                RotMatrixZYX(&gFxRot, &rot);
                gModelScale.vx = gModelScale.vy = gModelScale.vz = sc_14a;
                ScaleMatrix(&rot, &gModelScale);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = gModelGroundPos[i].vx;
                obj->coord2->coord.t[1] = gModelGroundPos[i].vy;
                obj->coord2->coord.t[2] = gModelGroundPos[i].vz;
                GsGetLw(obj->coord2, &ls);
                GsGetLs(obj->coord2, &ls);
                GsSetLsMatrix(&ls);
                for (K = 0; K < 0x1F; K += 3) {
                    gte_ldv3c(&gDefeatDomeVerts[K]);
                    gte_rtpt();
                    gte_stsxy3c(&ring[K]);
                    gte_stsz3c(&ringxy[K]);
                }
                A = 0x2E000000 | (e14c_14a << 16) | (e14c_14a << 8) | e14c_14a;
                for (K = 0; K < 8; K++) {
                    for (e14m_14a = 0; e14m_14a < 3; e14m_14a++) {
                        p_14a = &gDefeatDomeQuads[e14idx_14a][K * 3 + e14m_14a];
                        p_14a->x0 = ring[K * 4 + e14m_14a + 1].vx;
                        p_14a->y0 = ring[K * 4 + e14m_14a + 1].vy;
                        p_14a->x2 = ring[K * 4 + e14m_14a + 2].vx;
                        p_14a->y2 = ring[K * 4 + e14m_14a + 2].vy;
                        e14z_14a = ringxy[K * 4 + e14m_14a + 1] + ringxy[K * 4 + e14m_14a + 2];
                        if (K == 7) {
                            p_14a->x1 = ring[e14m_14a + 1].vx;
                            p_14a->y1 = ring[e14m_14a + 1].vy;
                            p_14a->x3 = ring[e14m_14a + 2].vx;
                            p_14a->y3 = ring[e14m_14a + 2].vy;
                            e14z_14a += ringxy[e14m_14a + 1] + ringxy[e14m_14a + 2];
                        } else {
                            p_14a->x1 = ring[K * 4 + e14m_14a + 5].vx;
                            p_14a->y1 = ring[K * 4 + e14m_14a + 5].vy;
                            p_14a->x3 = ring[K * 4 + e14m_14a + 6].vx;
                            p_14a->y3 = ring[K * 4 + e14m_14a + 6].vy;
                            e14z_14a += ringxy[K * 4 + e14m_14a + 5] + ringxy[K * 4 + e14m_14a + 6];
                        }
                        ((u32 *)p_14a)[1] = A;
                        otz = e14z_14a >> 8;
                        if ((u32)otz < 0x400) {
                            SMOOTH_POLY(100 * k_14a + K * 3 + e14m_14a, 0);
                            GsSortPoly(p_14a, &gOt1[gActiveBuffer], otz);
                        }
                    }
                }
                A = 0x26000000 | (e14c_14a << 16) | (e14c_14a << 8) | e14c_14a;
                for (K = 0; K < 8; K++) {
                    e14p3_14a = &gDefeatDomeTris[e14idx_14a][K];
                    e14p3_14a->x0 = ring[0].vx;
                    e14p3_14a->y0 = ring[0].vy;
                    e14p3_14a->x1 = ring[K * 4 + 1].vx;
                    e14p3_14a->y1 = ring[K * 4 + 1].vy;
                    e14z_14a = ringxy[0] + ringxy[K * 4 + 1];
                    if (K == 7) {
                        e14p3_14a->x2 = ring[1].vx;
                        e14p3_14a->y2 = ring[1].vy;
                        e14z_14a += ringxy[1];
                    } else {
                        e14p3_14a->x2 = ring[K * 4 + 5].vx;
                        e14p3_14a->y2 = ring[K * 4 + 5].vy;
                        e14z_14a += ringxy[K * 4 + 5];
                    }
                    ((u32 *)e14p3_14a)[1] = A;
                    otz = (e14z_14a >> 6) / 3;
                    if ((u32)otz < 0x400) {
                        SMOOTH_POLY(100 * k_14a + 50 + K, 0);
                        GsSortPoly(e14p3_14a, &gOt1[gActiveBuffer], otz);
                    }
                }
            }
        }
        a_14a = gDefeatFrame[i];
        if (a_14a > 0) {
            s32 l_14b = 0x30;
            sc_14a = (a_14a << 12) / l_14b;
            e14c2_14a = (0x30 - a_14a) * 100 / 0x30;
            gFxRot.vx = 0;
            gFxRot.vy = a_14a << 6;
            gFxRot.vz = 0;
            RotMatrixZYX(&gFxRot, &rot);
            gModelScale.vy = gModelScale.vx = gModelScale.vz = sc_14a;
            ScaleMatrix(&rot, &gModelScale);
            obj->coord2->coord = rot;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[i].vx;
            obj->coord2->coord.t[1] = gModelGroundPos[i].vy;
            obj->coord2->coord.t[2] = gModelGroundPos[i].vz;
            GsGetLw(obj->coord2, &ls);
            GsGetLs(obj->coord2, &ls);
            GsSetLsMatrix(&ls);
            e14col_14c = 0x2E000000 | (e14c2_14a << 16) | (e14c2_14a << 8) | e14c2_14a;
            SMOOTH_PLACE(30, i, 0);
            Fx_DrawRing8(gDefeatRingVerts, gDefeatDomeQuads[e14idx_14a] + 24, e14col_14c);
        }
        if (NOT_PAUSED) {
            gDefeatFrame[i]++;
        }
        if (gDefeatFrame[i] >= 0x30) {
            gFxOn[14][i] = 0;
            gFxDone[14][i] = 1;
        }
    }
    /* END E14 BODY */
/* BEGIN E15 BODY */
    /* One frame: each of the 30 parts is a textured quad around one
     * projected point. x, y: offset from the point; a: half width at the
     * top; b: half width at the bottom; c: half height; w: brightness. */
    SMOOTH_PLACE(15, i, 0);
    if (gFxOn[15][i] != 0) {
        SVECTOR v15a;
        SVECTOR v15b;
        s16 e_15a;
        s16 w_15a;
        GsDOBJ2 *mdl_15a;
        s16 k_15a;
        s16 t_15a;
        POLY_FT4 *p_15a;
        s32 sc_15a;
        s32 g_15a;
        s16 r_15a;
        s32 x_15a;
        s32 e15d_15a;
        s32 y_15a;
        s32 a_15a;
        s32 b_15a;
        s32 c_15a;
        N = gActiveBuffer + i * 2;
        if (gFxOn[15][i] > 0) {
            gFireHitFrame[i] = 0;
            gFireHitTarget[i] = i ^ ((gFxOn[15][i] & 0xF) - 1);
            gFireHitScale[i] = (gFxOn[15][i] >> 8) + 4;
            gFxOn[15][i] = -1;
        }
        rot = gIdentityMatrix;
        mdl_15a = gFighterModels[gFireHitTarget[i]];
        mdl_15a->coord2->coord = rot;
        mdl_15a->coord2->flg = 0;
        mdl_15a->coord2->coord.t[0] = (s16)gModelHitPos[gFireHitTarget[i]].vx;
        mdl_15a->coord2->coord.t[1] = (s16)gModelHitPos[gFireHitTarget[i]].vy;
        mdl_15a->coord2->coord.t[2] = (s16)gModelHitPos[gFireHitTarget[i]].vz;
        GsGetLw(mdl_15a->coord2, &ls);
        GsGetLs(mdl_15a->coord2, &ls);
        GsSetLsMatrix(&ls);
        for (k_15a = 0; k_15a < 30; k_15a++) {
            t_15a = gFireHitFrame[i] - gFireHitParts[k_15a].start;
            if (t_15a >= 0 && t_15a < gFireHitParts[k_15a].end) {
                p_15a = &gHitPrims[N][k_15a];
                e_15a = gFireHitParts[k_15a].end;
                if (t_15a < gFireHitParts[k_15a].fade) {
                    w_15a = 0x80;
                } else {
                    w_15a = ((e_15a - t_15a) << 7) / (e_15a - gFireHitParts[k_15a].fade);
                }
                v15b.vx = 0;
                v15b.vy = (s8)gFireHitParts[k_15a].rise * t_15a;
                v15b.vz = 0;
                gte_ldv0(&v15b);
                gte_rtps();
                gte_stsxy(&v15a);
                gte_stsz(&otz);
                g_15a = otz >> 6;
                if (g_15a >= 11) {
                    g_15a -= 10;
                }
                r_15a = (t_15a + gFireHitParts[k_15a].phase) % 8;
                *(u16 *)&p_15a->u0 = gFireUvFrames[r_15a][0];
                *(u16 *)&p_15a->u1 = gFireUvFrames[r_15a][1];
                *(u16 *)&p_15a->u2 = gFireUvFrames[r_15a][2];
                *(u16 *)&p_15a->u3 = gFireUvFrames[r_15a][3];
                x_15a = gFireHitParts[k_15a].ox * gFireHitScale[i] * 125 / (otz / 4 + 500);
                y_15a = gFireHitParts[k_15a].oy * gFireHitScale[i] * 125 / (otz / 4 + 500);
                a_15a = gFireHitParts[k_15a].wtop * gFireHitScale[i] * 125 / (otz / 4 + 500);
                b_15a = gFireHitParts[k_15a].wbot * gFireHitScale[i] * 125 / (otz / 4 + 500);
                c_15a = gFireHitParts[k_15a].h * gFireHitScale[i] * 125 / (otz / 4 + 500);
                p_15a->x0 = v15a.vx + x_15a - a_15a;
                p_15a->y0 = v15a.vy + y_15a - c_15a;
                p_15a->x1 = v15a.vx + x_15a + a_15a;
                p_15a->y1 = v15a.vy + y_15a - c_15a;
                p_15a->x2 = v15a.vx + x_15a - b_15a;
                p_15a->y2 = v15a.vy + y_15a + c_15a;
                p_15a->x3 = v15a.vx + x_15a + b_15a;
                p_15a->y3 = v15a.vy + y_15a + c_15a;
                *(u32 *)&p_15a->r0 = 0x2E000000 | (w_15a << 16) | (w_15a << 8) | w_15a;
                if ((u32)g_15a < 0x400) {
                    addPrim(&gOt1[gActiveBuffer].org[g_15a], p_15a);
                    SMOOTH_PART(p_15a, k_15a, 0);
                }
            }
        }
        if (NOT_PAUSED) {
            gFireHitFrame[i]++;
        }
        if (gFireHitFrame[i] >= 0x18) {
            gFxOn[15][i] = 0;
            gFxDone[15][i] = 1;
        }
    }
/* END E15 BODY */
/* BEGIN E16 BODY */
    /* One frame: each of the 20 parts is a textured quad that stands on one
     * projected point. a: half width; c: height; w: brightness. g_16a part that
     * goes below the ground stays at y = 0, moves in z and turns its UVs. */
    SMOOTH_PLACE(16, i, 0);
    if (gFxOn[16][i] != 0) {
        SVECTOR v16;
        s16 buf_16a;
        s16 e_16a;
        s32 g_16a;
        s16 t_16a;
        POLY_FT4 *p_16a;
        s16 w_16a;
        s32 y_16a;
        s16 r_16a;
        s16 r_16b;
        GsDOBJ2 *mdl_16a;
        s32 a_16a;
        s32 e15d_16a;
        s32 c_16a;
        s32 c_16b;
        buf_16a = gActiveBuffer + i * 2;
        if (gFxOn[16][i] > 0) {
            gAquaHitFrame[i] = 0;
            gAquaHitTarget[i] = i ^ ((gFxOn[16][i] & 0xF) - 1);
            gAquaHitScale[i] = (gFxOn[16][i] >> 8) + 4;
            gFxOn[16][i] = -1;
        }
        for (N_16A = 0; N_16A < 20; N_16A++) {
            t_16a = gAquaHitFrame[i] - gAquaHitParts[N_16A].start;
            if (t_16a >= 0 && t_16a < gAquaHitParts[N_16A].end) {
                p_16a = &gHitPrims[buf_16a][N_16A];
                e_16a = gAquaHitParts[N_16A].end;
                if (t_16a < gAquaHitParts[N_16A].fade) {
                    w_16a = 0x80;
                } else {
                    w_16a = ((e_16a - t_16a) << 7) / (e_16a - gAquaHitParts[N_16A].fade);
                }
                gFxRot.vx = 0;
                gFxRot.vy = gAquaHitParts[N_16A].ang;
                gFxRot.vz = 0;
                RotMatrixZYX(&gFxRot, &rot);
                y_16a = (s16)gModelHitPos[gAquaHitTarget[i]].vy + gAquaHitParts[N_16A].oy * gAquaHitScale[i] / 4
                    - gAquaHitParts[N_16A].rise * gAquaHitScale[i] * t_16a / 4;
                if (y_16a < 0) {
                    gAquaHitVert.vz = gAquaHitParts[N_16A].oz - y_16a / 2;
                    y_16a = 0;
                    r_16a = (t_16a * 7 + gAquaHitParts[N_16A].phase) % 8;
                    *(u16 *)&p_16a->u0 = gAquaUvFrames[r_16a][0];
                    *(u16 *)&p_16a->u1 = gAquaUvFrames[r_16a][1];
                    *(u16 *)&p_16a->u2 = gAquaUvFrames[r_16a][2];
                    *(u16 *)&p_16a->u3 = gAquaUvFrames[r_16a][3];
                } else {
                    gAquaHitVert.vz = gAquaHitParts[N_16A].oz;
                    r_16b = (t_16a + gAquaHitParts[N_16A].phase) % 8;
                    *(u16 *)&p_16a->u0 = gAquaUvFrames[r_16b][2];
                    *(u16 *)&p_16a->u1 = gAquaUvFrames[r_16b][3];
                    *(u16 *)&p_16a->u2 = gAquaUvFrames[r_16b][0];
                    *(u16 *)&p_16a->u3 = gAquaUvFrames[r_16b][1];
                }
                gAquaHitVert.vx = 0;
                gAquaHitVert.vy = 0;
                mdl_16a = gFighterModels[gAquaHitTarget[i]];
                mdl_16a->coord2->coord = rot;
                mdl_16a->coord2->flg = 0;
                mdl_16a->coord2->coord.t[0] = (s16)gModelHitPos[gAquaHitTarget[i]].vx;
                mdl_16a->coord2->coord.t[1] = y_16a;
                mdl_16a->coord2->coord.t[2] = (s16)gModelHitPos[gAquaHitTarget[i]].vz;
                GsGetLw(mdl_16a->coord2, &ls);
                GsGetLs(mdl_16a->coord2, &ls);
                GsSetLsMatrix(&ls);
                gte_ldv0(&gAquaHitVert);
                gte_rtps();
                gte_stsxy(&v16);
                gte_stsz(&otz);
                g_16a = otz >> 6;
                if (g_16a >= 11) {
                    g_16a -= 10;
                }
                a_16a = gAquaHitParts[N_16A].w * gAquaHitScale[i] * 125 / (otz / 4 + 500);
                c_16a = gAquaHitScale[i] * 2;
                c_16b = gAquaHitParts[N_16A].h * c_16a * 125 / (otz / 4 + 500);
                p_16a->x0 = v16.vx - a_16a;
                p_16a->y0 = v16.vy - c_16b;
                p_16a->x1 = v16.vx + a_16a;
                p_16a->y1 = v16.vy - c_16b;
                p_16a->x2 = v16.vx - a_16a;
                p_16a->y2 = v16.vy;
                p_16a->x3 = v16.vx + a_16a;
                p_16a->y3 = v16.vy;
                *(u32 *)&p_16a->r0 = 0x2E000000 | (w_16a << 16) | (w_16a << 8) | w_16a;
                if ((u32)g_16a < 0x400) {
                    addPrim(&gOt1[gActiveBuffer].org[g_16a], p_16a);
                    SMOOTH_PART(p_16a, N_16A, 0);
                }
            }
        }
        if (NOT_PAUSED) {
            gAquaHitFrame[i]++;
        }
        if (gAquaHitFrame[i] >= 0x18) {
            gFxOn[16][i] = 0;
            gFxDone[16][i] = 1;
        }
    }
/* END E16 BODY */
/* BEGIN E17 BODY */
    /* Up to 8 parts run at a time. gStormHitSlots holds the part index of each
     * slot, or -1. A part starts when the timer is at its start value. */
    SMOOTH_PLACE(17, i, 0);
    if (gFxOn[17][i] != 0) {
        SVECTOR v17;
        s16 n_17a;
        s16 n_17b;
        s16 sl_17a;
        s16 buf_17a;
        GsDOBJ2 *mdl_17a;
        s32 g_17a;
        E17Part *e_17a;
        s16 t_17a;
        s16 w_17a;
        s32 x_17a;
        s32 e15d_17a;
        s32 a_17a;
        s32 y_17a;
        s32 c_17a;
        POLY_FT4 *p_17a;
        s16 r_17a;
        buf_17a = gActiveBuffer + i * 2;
        if (gFxOn[17][i] > 0) {
            gStormHitFrame[i] = 0;
            gStormHitTarget[i] = i ^ ((gFxOn[17][i] & 0xF) - 1);
            gStormHitScale[i] = (gFxOn[17][i] >> 8) + 4;
            gFxOn[17][i] = -1;
            for (n_17a = 0; n_17a < 8; n_17a++) {
                gStormHitSlots[i][n_17a] = -1;
            }
        }
        for (SY = 0; SY < 8; SY++) {
            if (gStormHitSlots[i][SY] != -1) {
                if ((s16)(gStormHitFrame[i] - gStormHitParts[gStormHitSlots[i][SY]].start) >= gStormHitParts[gStormHitSlots[i][SY]].end) {
                    gStormHitSlots[i][SY] = -1;
                }
            }
        }
#ifndef VERSION_JP
        if (gStormHitLastFrame[i] != gStormHitFrame[i])
#endif
        {
            for (SY = 0; SY < 24; SY++) {
                if (gStormHitFrame[i] == gStormHitParts[SY].start) {
                    for (n_17b = 0; n_17b < 8; n_17b++) {
                        if (gStormHitSlots[i][n_17b] == -1) {
                            gStormHitSlots[i][n_17b] = SY;
                            break;
                        }
                    }
                }
            }
        }
        rot = gIdentityMatrix;
        mdl_17a = gFighterModels[gStormHitTarget[i]];
        mdl_17a->coord2->coord = rot;
        mdl_17a->coord2->flg = 0;
        mdl_17a->coord2->coord.t[0] = (s16)gModelHitPos[gStormHitTarget[i]].vx;
        mdl_17a->coord2->coord.t[1] = (s16)gModelHitPos[gStormHitTarget[i]].vy;
        mdl_17a->coord2->coord.t[2] = (s16)gModelHitPos[gStormHitTarget[i]].vz;
        GsGetLw(mdl_17a->coord2, &ls);
        GsGetLs(mdl_17a->coord2, &ls);
        GsSetLsMatrix(&ls);
        gte_ldv0(&gStormHitCenter);
        gte_rtps();
        gte_stsxy(&v17);
        gte_stsz(&otz);
        g_17a = otz >> 6;
        if (g_17a >= 11) {
            g_17a -= 10;
        }
        for (SY = 0; SY < 8; SY++) {
            if (gStormHitSlots[i][SY] != -1) {
                sl_17a = gStormHitSlots[i][SY];
                t_17a = gStormHitFrame[i] - gStormHitParts[sl_17a].start;
                w_17a = (gStormHitParts[sl_17a].end - t_17a) * 80 / gStormHitParts[sl_17a].end;
                x_17a = gStormHitParts[sl_17a].ox * gStormHitScale[i] * 125 / (otz / 4 + 500);
                a_17a = gStormHitParts[sl_17a].w * gStormHitScale[i] * 125 / (otz / 4 + 500);
                y_17a = gStormHitParts[sl_17a].oy * gStormHitScale[i] * 125 / (otz / 4 + 500);
                c_17a = gStormHitParts[sl_17a].h * gStormHitScale[i] * 125 / (otz / 4 + 500);
                p_17a = &gHitPrims[buf_17a][SY];
                p_17a->x0 = v17.vx + x_17a - a_17a;
                p_17a->y0 = v17.vy + y_17a - c_17a;
                p_17a->x1 = v17.vx + x_17a + a_17a;
                p_17a->y1 = v17.vy + y_17a - c_17a;
                p_17a->x2 = v17.vx + x_17a - a_17a;
                p_17a->y2 = v17.vy + y_17a + c_17a;
                p_17a->x3 = v17.vx + x_17a + a_17a;
                p_17a->y3 = v17.vy + y_17a + c_17a;
                r_17a = (t_17a + gStormHitParts[sl_17a].phase) % 5;
                if (gStormHitParts[sl_17a].flip != 0) {
                    *(u16 *)&p_17a->u0 = gStormUvFrames[r_17a][1];
                    *(u16 *)&p_17a->u1 = gStormUvFrames[r_17a][3];
                    *(u16 *)&p_17a->u2 = gStormUvFrames[r_17a][0];
                    *(u16 *)&p_17a->u3 = gStormUvFrames[r_17a][2];
                } else {
                    *(u16 *)&p_17a->u0 = gStormUvFrames[r_17a][3];
                    *(u16 *)&p_17a->u1 = gStormUvFrames[r_17a][1];
                    *(u16 *)&p_17a->u2 = gStormUvFrames[r_17a][2];
                    *(u16 *)&p_17a->u3 = gStormUvFrames[r_17a][0];
                }
                *(u32 *)&p_17a->r0 = 0x2E000000 | (w_17a << 16) | (w_17a << 8) | w_17a;
                if ((u32)g_17a < 0x400) {
                    addPrim(&gOt1[gActiveBuffer].org[g_17a], p_17a);
                    SMOOTH_PART(p_17a, sl_17a, 0);
                }
            }
        }
#ifndef VERSION_JP
        gStormHitLastFrame[i] = gStormHitFrame[i];
#endif
        if (NOT_PAUSED) {
            gStormHitFrame[i]++;
        }
        if (gStormHitFrame[i] >= 0x18) {
#ifndef VERSION_JP
            gStormHitLastFrame[i] = -1;
#endif
            gFxOn[17][i] = 0;
            gFxDone[17][i] = 1;
        }
    }
/* END E17 BODY */

    /* Effects 18-26: 0x800ABCC0-0x800ABDD4 */
    SMOOTH_PLACE(18, i, 0);
    if (gFxOn[18][i] != 0) {
        Fx_DrawShotLarge(i, 18, 0);
    }
    SMOOTH_PLACE(19, i, 0);
    if (gFxOn[19][i] != 0) {
        Fx_DrawShotLarge(i, 19, 1);
    }
    SMOOTH_PLACE(20, i, 0);
    if (gFxOn[20][i] != 0) {
        Fx_DrawShotLarge(i, 20, 2);
    }
    SMOOTH_PLACE(21, i, 0);
    if (gFxOn[21][i] != 0) {
        Fx_DrawShotLarge(i, 21, 3);
    }
    SMOOTH_PLACE(22, i, 0);
    if (gFxOn[22][i] != 0) {
        Fx_DrawShotLarge(i, 22, 4);
    }
    SMOOTH_PLACE(23, i, 0);
    if (gFxOn[23][i] != 0) {
        Fx_DrawShotLarge(i, 23, 5);
    }
    SMOOTH_PLACE(24, i, 0);
    if (gFxOn[24][i] != 0) {
        Fx_DrawShotLarge(i, 24, 6);
    }
    SMOOTH_PLACE(25, i, 0);
    if (gFxOn[25][i] != 0) {
        Fx_DrawShotLarge(i, 25, 7);
    }
    SMOOTH_PLACE(26, i, 0);
    if (gFxOn[26][i] != 0) {
        Fx_DrawShotLarge(i, 26, 8);
    }

    /* Tail: 0x800ABDD4-0x800ABE68 */
    SMOOTH_PLACE(28, i, 0);
    if (gFxAuraType[i] != 0) {
        Fx_DrawAuraMotes(i);
    }
    SMOOTH_PLACE(27, i, 0);
    if (gFxOn[27][i] != 0) {
        Fx_DrawCriticalArcs(i);
    }
    SMOOTH_PLACE(29, i, 0);
    if (i == 1 && gVirtualBattle != 0) {
        Fx_DrawVirtualRing();
    }
}
