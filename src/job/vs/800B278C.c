#include "common.h"
#include "gte.h"

/* PsyQ libgte/libgs/libgpu layouts. */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct GsCOORDINATE2 {
    u32 flg;
    MATRIX coord;
    MATRIX workm;
    void *param;
    struct GsCOORDINATE2 *super;
    struct GsCOORDINATE2 *sub;
} GsCOORDINATE2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    u8 r3, g3, b3, p3;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} POLY_GT4;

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
    u32 unk0;
    GsCOORDINATE2 *coord2;
    u8 pad[0x138];
} Struct_800EEE50;

typedef struct {
    s16 x, y, z, pad;
} Struct_8008D6A0;

typedef struct {
    s32 unk0;
    u32 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u16 unk6;
} Struct_800C6E00;

typedef struct {
    u8 pad[0x30];
    s16 unk30[2];
} Struct_800ED6A0;

typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _p1) (((P_TAG *)(_p0))->addr = (u32)(_p1))
#define getaddr(_p) (((P_TAG *)(_p))->addr)

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_GT3 or POLY_GT4. */
#define gte_stsxy3_gt3(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 20(%0)\n\t"                                   \
                     "swc2 $14, 32(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

void func_80034DD0(SVECTOR *arg0, MATRIX *arg1);
void func_80034460(MATRIX *arg0, VECTOR *arg1);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_8003682C(MATRIX *arg0);
void Fx_DrawRing8(SVECTOR *arg0, Prim10 *arg1, s32 arg2);
void Fx_DrawRing16(SVECTOR *arg0, Prim10 *arg1, s32 arg2);

extern s16 D_800972FC;
extern Struct_8005AC80 gOt1[];
extern Struct_8008D6A0 gModelGroundPos[];
extern VECTOR D_8008C880;
extern SVECTOR D_800ED028;
extern Struct_800EEE50 D_800EEE50[];
extern s16 gFxChargeTimer[];
extern s16 D_800C92C8[][2];
extern s16 D_800C92D0;
extern s16 D_800C6E50[];
extern s16 D_800C6E54[];
extern s16 D_800EBCE0[][10];
extern Struct_800C6E00 D_800C6E00[];
extern SVECTOR D_800C9490[];
extern SVECTOR D_800C9510[];
extern POLY_GT4 *D_800C9610[];
extern Prim10 *D_800C9620[];
extern Prim10 *D_800C9630[];
extern POLY_GT4 *D_800EC6F0;
extern s32 gFxPaused;
extern Struct_800ED6A0 gFxOn;
extern Struct_800ED6A0 gFxDone;

/* US 0x800B278C */
void Fx_DrawChargeAqua10(s32 arg0) {
    SVECTOR sv[4];
    MATRIX m;
    MATRIX lw;
    s32 sz[2];
    s16 idx;
    Struct_800EEE50 *obj;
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

    idx = D_800972FC + arg0 * 2;
    obj = &D_800EEE50[arg0];
    if (gFxChargeTimer[arg0] == 0) {
        for (j = 0; j < 2; j++) {
            D_800C92C8[arg0][j] = 0;
        }
        D_800C92D0 = -1;
    }
#ifdef VERSION_JP
    /* JP moves the age at the start, and it has no pause and no last-frame
       array. */
    if (++gFxChargeTimer[arg0] >= 0x25) {
        gFxOn.unk30[arg0] = 0;
        gFxDone.unk30[arg0] = 1;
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
        D_800ED028.vx = 0;
        D_800ED028.vy = gFxChargeTimer[arg0] * 32 & 0xFFF;
        D_800ED028.vz = 0;
        func_80034DD0(&D_800ED028, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].x;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].y;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].z;
        D_8008C880.vy = a;
        D_8008C880.vz = sc;
        D_8008C880.vx = sc;
        func_80034460(&obj->coord2->coord, &D_8008C880);
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        c = b;
        col = 0x2E000000 | (c << 16) | (c << 8) | c;
        Fx_DrawRing8(D_800C9490, D_800C9630[idx], col);
    }
    found = 0;
#ifndef VERSION_JP
    if (D_800C6E50[arg0] != gFxChargeTimer[arg0])
#endif
    {
        for (i = 0; i < 3; i++) {
            if (gFxChargeTimer[arg0] == D_800C6E54[i]) {
                found = 1;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        s32 kk;
        s16 ku;
        s16 fade;

        if (D_800C92C8[arg0][i] >= 16) {
            D_800C92C8[arg0][i] = 0;
        }
        if (D_800C92C8[arg0][i] == 0) {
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
            D_800C92C8[arg0][i]++;
        }
        ku = D_800C92C8[arg0][i];
        kk = D_800C92C8[arg0][i];
        if (kk < 6) {
            fade = kk * 8;
        } else {
            fade = ((16 - kk) << 7) / 10;
        }
        col = 0x2E000000 | (fade << 16) | (fade << 8) | fade;
        D_800ED028.vx = 0;
        D_800ED028.vy = (i * 256 + gFxChargeTimer[arg0] * 8) & 0xFFF;
        D_800ED028.vz = 0;
        func_80034DD0(&D_800ED028, &m);
        D_8008C880.vy = 0x1000;
        D_8008C880.vz = (ku << 9) + 0x1000;
        D_8008C880.vx = (ku << 9) + 0x1000;
        func_80034460(&m, &D_8008C880);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = gModelGroundPos[arg0].x;
        obj->coord2->coord.t[1] = gModelGroundPos[arg0].y;
        obj->coord2->coord.t[2] = gModelGroundPos[arg0].z;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        Fx_DrawRing16(D_800C9510, &D_800C9620[idx][i * 16], col);
    }
    for (i = 0; i < 10; i++) {
        n = i;
        d = gFxChargeTimer[arg0] - D_800C6E00[i].unk0;
        len = D_800C6E00[i].unk1;
        mid = D_800C6E00[i].unk2;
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
            sv[0].vz = D_800C6E00[i].unk4;
            sv[1].vx = w;
            sv[1].vy = h;
            sv[1].vz = D_800C6E00[i].unk4;
            sv[2].vx = -w;
            sv[2].vy = 0;
            sv[2].vz = D_800C6E00[i].unk4;
            sv[3].vx = w;
            sv[3].vy = 0;
            sv[3].vz = D_800C6E00[i].unk4;
            col = 0x3E000000 | (c << 16) | (c << 8) | c;
            D_800ED028.vx = 0;
            D_800ED028.vy = (D_800C6E00[i].unk6 + gFxChargeTimer[arg0] * 64) & 0xFFF;
            D_800ED028.vz = 0;
            func_80034DD0(&D_800ED028, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = gModelGroundPos[arg0].x;
            obj->coord2->coord.t[1] = gModelGroundPos[arg0].y;
            obj->coord2->coord.t[2] = gModelGroundPos[arg0].z;
            func_800385E0(obj->coord2, &lw);
            func_800388A0(obj->coord2, &lw);
            func_8003682C(&lw);
            gte_ldv3c(sv);
            gte_rtpt();
            gte_stsxy3_gt3(&D_800C9610[idx][n]);
            gte_avsz3();
            gte_stsz(&sz[0]);
            gte_ldv0(&sv[3]);
            gte_rtps();
            gte_stsxy(&D_800C9610[idx][n].x3);
            gte_stsz(&sz[1]);
            sum = sz[0] * 3 + sz[1];
            D_800EC6F0 = &D_800C9610[idx][n];
            *(u32 *)&D_800EC6F0->r0 = *(u32 *)&D_800EC6F0->r1 = *(u32 *)&D_800EC6F0->r2 =
                *(u32 *)&D_800EC6F0->r3 = col;
            z = sum / 256;
            if ((u32)z < 0x400) {
                setaddr(&D_800C9610[idx][n], getaddr(&gOt1[D_800972FC].unk4[z]));
                setaddr(&gOt1[D_800972FC].unk4[z], &D_800C9610[idx][n]);
            }
        }
    }
#ifndef VERSION_JP
    D_800C6E50[arg0] = gFxChargeTimer[arg0];
    if (gFxPaused == 0) {
        gFxChargeTimer[arg0]++;
    }
    if (gFxChargeTimer[arg0] >= 37) {
        D_800C6E50[arg0] = -1;
        gFxOn.unk30[arg0] = 0;
        gFxDone.unk30[arg0] = 1;
    }
#endif
}
