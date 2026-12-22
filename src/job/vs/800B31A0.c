#include "vs.h"
#include "gte.h"

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _p1) (((P_TAG *)(_p0))->addr = (u32)(_p1))
#define getaddr(_p) (((P_TAG *)(_p))->addr)

/* Store SXY0, SXY1, SXY2 to the xy fields of a 10-word primitive. */
#define gte_stsxy3_p10(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 16(%0)\n\t"                                   \
                     "swc2 $14, 24(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

#define SPAD ((s32 *)0x1F800000)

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

    idx = D_800972FC + arg0 * 2;
    obj = D_800EEE50[arg0];
    q = (SVECTOR *)0x1F800020;
    scr = (s32 *)0x1F800000;
    if (gFxChargeTimer[arg0] == 0) {
        for (i = 0; i < 8; i++) {
            D_800C92E0[arg0][i] = -1;
        }
        for (i = 0; i < 8; i++) {
            D_800C9300[arg0][i] = -1;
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
        if (D_800C92E0[arg0][j] != -1) {
            if ((s16)(gFxChargeTimer[arg0] - D_800C705C[D_800C92E0[arg0][j]].unk0) >
                D_800C705C[D_800C92E0[arg0][j]].unk1) {
                D_800C92E0[arg0][j] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (D_800C70EC[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (j = 0; j < 8; j++) {
            if (gFxChargeTimer[arg0] == D_800C705C[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (D_800C92E0[arg0][i] == -1) {
                        D_800C92E0[arg0][i] = j;
                        break;
                    }
                }
            } else if (gFxChargeTimer[arg0] < D_800C705C[j].unk0) {
                break;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        if (D_800C92E0[arg0][j] == -1) {
            continue;
        }
        k = D_800C92E0[arg0][j];
        base = j * 8;
        d = gFxChargeTimer[arg0] - D_800C705C[k].unk0;
        fout = D_800C705C[k].unk3;
        len = D_800C705C[k].unk1;
        fin = D_800C705C[k].unk2;
        w = D_800C705C[k].unk4;
        if (d < fin) {
            fade = (d << 7) / fin;
        } else if (fout < d) {
            fade = ((len - d) << 7) / (len - fout);
        } else {
            fade = 0x80;
        }
        col = 0x2E000000 | (fade << 16) | (fade << 8) | fade;
        D_800ED028.vy = (D_800C705C[k].unkE + d * D_800C705C[k].unkA) & 0xFFF;
        D_800ED028.vx = D_800ED028.vz = 0;
        RotMatrixZYX(&D_800ED028, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
        ang = d * D_800C705C[k].unkC + D_800C705C[k].unk10;
        vec.vx = (w / 8 * rcos(ang)) / 4096;
        t = d * 50;
        vec.vy = D_800C705C[k].unk6 + (D_800C705C[k].unk4 * t) / 4096;
        vec.vz = (w / 8 * rsin(ang)) / 4096;
        TransMatrix(&obj->coord2->coord, &vec);
        D_8008C880.vy = D_8008C880.vx = D_8008C880.vz =
            D_800C705C[k].unk4 + (D_800C705C[k].unk4 * d) / len;
        ScaleMatrix(&obj->coord2->coord, &D_8008C880);
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        for (i = 0; i < 8; i++) {
            scr[i] = 0;
        }
        for (i = 0; i < 7; i++) {
            gte_ldv0(&D_800C9360[2 * i + 1]);
            gte_rtps();
            gte_stsxy(&D_800C9400[idx][i + base].x0);
            gte_stsz(&z);
            scr[i] += z;
            if (i != 0) {
                scr[i - 1] += z;
                D_800C9400[idx][i + base - 1].x1 = D_800C9400[idx][i + base].x0;
                D_800C9400[idx][i + base - 1].y1 = D_800C9400[idx][i + base].y0;
            }
            gte_ldv0(&D_800C9360[2 * i]);
            gte_rtps();
            gte_stsxy(&D_800C9400[idx][i + base].x2);
            gte_stsz(&z);
            scr[i] += z;
            if (i != 0) {
                scr[i - 1] += z;
                D_800C9400[idx][i + base - 1].x3 = D_800C9400[idx][i + base].x2;
                D_800C9400[idx][i + base - 1].y3 = D_800C9400[idx][i + base].y2;
            }
            *(u32 *)&D_800C9400[idx][i + base].r0 = col;
        }
        gte_ldv0(&D_800C9360[15]);
        gte_rtps();
        gte_stsxy(&D_800C9400[idx][base + 6].x1);
        gte_stsz(&z);
        scr[6] += z;
        gte_ldv0(&D_800C9360[14]);
        gte_rtps();
        gte_stsxy(&D_800C9400[idx][base + 6].x3);
        gte_stsz(&z);
        scr[6] += z;
        *(u32 *)&D_800C9400[idx][base + 6].r0 = col;
        for (i = 0; i < 7; i++) {
            z = scr[i] >> 8;
            if ((u32)z < 0x400) {
                setaddr(&D_800C9400[idx][i + base], getaddr(&gOt1[D_800972FC].org[z]));
                setaddr(&gOt1[D_800972FC].org[z], &D_800C9400[idx][i + base]);
            }
        }
    }
    for (j = 0; j < 8; j++) {
        if (D_800C9300[arg0][j] != -1) {
            if ((s16)(gFxChargeTimer[arg0] - D_800C6E5C[D_800C9300[arg0][j]].unk0) >=
                D_800C6E5C[D_800C9300[arg0][j]].unk1) {
                D_800C9300[arg0][j] = -1;
            }
        }
    }
#ifndef VERSION_JP
    if (D_800C70EC[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (j = 0; j < 0x20; j++) {
            if (gFxChargeTimer[arg0] == D_800C6E5C[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (D_800C9300[arg0][i] == -1) {
                        D_800C9300[arg0][i] = j;
                        break;
                    }
                }
            } else if (gFxChargeTimer[arg0] < D_800C6E5C[j].unk0) {
                break;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        k = D_800C9300[arg0][j];
        if (k == -1) {
            continue;
        }
        i = gFxChargeTimer[arg0] - D_800C6E5C[k].unk0;
        sc3 = ((D_800C6E5C[k].unk1 - i) << 7) / D_800C6E5C[k].unk1;
        D_800ED028.vx = 0;
        D_800ED028.vy = D_800C6E5C[k].unkE;
        D_800ED028.vz = 0;
        RotMatrixZYX(&D_800ED028, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
        GsGetLw(obj->coord2, &lw);
        GsGetLs(obj->coord2, &lw);
        GsSetLsMatrix(&lw);
        q[0].vx = q[2].vx = D_800C6E5C[k].unk4 / 2;
        q[1].vx = q[3].vx = -D_800C6E5C[k].unk4 / 2;
        q[0].vy = q[1].vy = D_800C6E5C[k].unk8 + D_800C6E5C[k].unk6;
        q[2].vy = q[3].vy = D_800C6E5C[k].unk8;
        q[0].vz = q[1].vz = D_800C6E5C[k].unkA;
        q[2].vz = q[3].vz = D_800C6E5C[k].unkC;
        gte_ldv3c(q);
        gte_rtpt();
        gte_stsxy3_p10(&D_800C93F0[idx][j]);
        gte_avsz3();
        gte_stsz(&sz0);
        gte_ldv0(&q[3]);
        gte_rtps();
        gte_stsxy(&D_800C93F0[idx][j].x3);
        gte_stsz(&sz1);
        i = (i + D_800C6E5C[k].unk3) % 5;
        p = &D_800C93F0[idx][j];
        *(u16 *)&p->u0 = D_800C4790[i][3];
        *(u16 *)&p->u1 = D_800C4790[i][1];
        *(u16 *)&p->u2 = D_800C4790[i][2];
        *(u16 *)&p->u3 = D_800C4790[i][0];
        *(u32 *)&p->r0 = 0x2E000000 | (sc3 << 16) | (sc3 << 8) | sc3;
        z = (sz0 * 3 + sz1) / 256;
        if ((u32)z < 0x400) {
            setaddr(p, getaddr(&gOt1[D_800972FC].org[z]));
            setaddr(&gOt1[D_800972FC].org[z], p);
        }
    }
    for (i = 0; i < 2; i++) {
        len = 0x13;
        d = gFxChargeTimer[arg0] - D_800C70F0[i];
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
            D_800ED028.vx = 0;
            D_800ED028.vy = d * 32;
            D_800ED028.vz = 0;
            sc3 = (d << 12) / len;
            RotMatrixZYX(&D_800ED028, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[arg0].vx;
            obj->coord2->coord.t[1] = gModelGroundPos[arg0].vy;
            obj->coord2->coord.t[2] = gModelGroundPos[arg0].vz;
            D_8008C880.vy = sc2;
            D_8008C880.vz = sc3;
            D_8008C880.vx = sc3;
            ScaleMatrix(&obj->coord2->coord, &D_8008C880);
            GsGetLw(obj->coord2, &lw);
            GsGetLs(obj->coord2, &lw);
            GsSetLsMatrix(&lw);
            Fx_DrawRing8(D_800C9410, &D_800C93E0[idx][i * 8], col);
        }
    }
#ifndef VERSION_JP
    D_800C70EC[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0) {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 0x25) {
        D_800C70EC[arg0] = -1;
        gFxOn[13][arg0] = 0;
        gFxDone[13][arg0] = 1;
    }
#endif
}
