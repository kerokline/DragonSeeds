#include "common.h"
#include "gte.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 vx, vy;
} DVECTOR;

typedef struct {
    u8 r, g, b, cd;
} CVECTOR;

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
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} POLY_FT4;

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

typedef struct {
    u8 unk0[20];
} Struct_8008A7B0;

/* Store IR0 (4 bytes). Not in include/gte.h yet; a landing adds it there.
   PsyQ name gte_stdp (from memory: a guess, check it). */
#define gte_stdp(r0) __asm__ volatile("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

void Coord_SetRotation(SVECTOR *arg0, GsCOORDINATE2 *arg1);
void func_80038B70(GsCOORDINATE2 *arg0, MATRIX *arg1, MATRIX *arg2);
void func_8003682C(MATRIX *arg0);
void func_80034744(CVECTOR *arg0, s32 arg1, CVECTOR *arg2);
void func_80035440(void *arg0, Struct_8008A7B0 *arg1, u16 arg2);
void Battle_DrawArenaStrip(s32 arg0, s32 arg1, s32 arg2, s32 arg3, POLY_FT4 *arg4, s32 arg5, s32 arg6);
void func_80036790(GsCOORDINATE2 *arg0, GsCOORDINATE2 *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);

extern s32 D_800FBA10[];
extern s32 D_8008D610[];
extern SVECTOR D_800FBA00;
extern GsCOORDINATE2 D_800F0520;
extern SVECTOR D_800EE640;
extern DVECTOR D_800EE660[22][22];
extern s32 D_800EF0F8[22][22];
extern s16 D_800972FC;
extern POLY_GT4 D_800F06B8[2][441];
extern POLY_FT4 D_800EE100[2][5];
extern POLY_FT4 D_800EE290[2][10];
extern Struct_8008A7B0 gOt2[];
extern Struct_8008A7B0 gOt3[];
extern s32 D_8008D62C;
extern u16 gModelRots[];
extern s32 gArenaId;
extern u8 gBattlePhase;
extern s32 gBattleFlags;
extern u8 D_800C9198[][4];

/* One row of the projected floor points. On JP the row address must be a value
   of its own before the column is added (US: a plain index). */
#ifdef VERSION_JP
#define ARENA_ROW(n) ({ DVECTOR *row = D_800EE660[n]; row; })
#else
#define ARENA_ROW(n) D_800EE660[n]
#endif

/* US 0x800C276C, JP 0x800C0BA8 */
void Battle_DrawArena(void) {
    MATRIX m0;
    MATRIX m1;
    CVECTOR col = { 0x80, 0x80, 0x80, 0 };
    CVECTOR out;
    GsCOORDINATE2 coord;
    s32 w;
    s32 i;
    s32 j;
    s32 c;
    s32 k;
    s32 x;
    s32 s;
    s32 h;
    s32 v;
    /* REFACTOR(weight): retail keeps the strip x offset and the FT4 pointer of
       the last loop in one pseudo (s4 in both). Two plain locals put the offset
       in t1 and move the D_800972FC base from s6 to s4 (10 rows). */
    union { s32 n; POLY_FT4 *q; } y;
    POLY_GT4 *p;

    i = D_800FBA10[3];
    x = D_800FBA10[5];
    j = 0x4B0;
    if (i < 0) {
        j = -0x4B0;
    }
    j = (i + j) / 0x960;
    w = (D_8008D610[14] & 0xFFFF0000) + j;
    j = 0x4B0;
    D_8008D610[14] = w;
    if (x < 0) {
        j = -0x4B0;
    }
    j = (x + j) / 0x960;
    v = (w & 0xFFFF) + (j << 16);
    i = (s16)v * 0x960;
    x = (v >> 16) * 0x960;
    D_8008D610[14] = v;
    D_800F0520.coord.t[0] = i;
    D_800F0520.coord.t[1] = 0;
    D_800F0520.coord.t[2] = x;
    Coord_SetRotation(&D_800FBA00, &D_800F0520);
    func_80038B70(&D_800F0520, &m1, &m0);
    func_8003682C(&m0);

    c = 0x189C;
    x = -0x189C;
    for (i = 0; i < 22; i++) {
        for (j = 0; j < 22; j++, x += 0x258) {
            D_800EE640.vx = x;
            D_800EE640.vy = 0;
            D_800EE640.vz = c;
            gte_ldv0(&D_800EE640);
            gte_rtps();
            gte_stsxy(&D_800EE660[j][i]);
            gte_stdp(&D_800EF0F8[j][i]);
        }
        x = -0x189C;
        c -= 0x258;
    }

    c = 0;
    p = D_800F06B8[D_800972FC];
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 21; j++) {
            for (i = c; i < 21; p += 2, i += 2) {
                if (ARENA_ROW(j)[i].vx < -0xA0 && ARENA_ROW(j + 1)[i].vx < -0xA0 &&
                    ARENA_ROW(j)[i + 1].vx < -0xA0 && ARENA_ROW(j + 1)[i + 1].vx < -0xA0) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vy < D_8008D62C && ARENA_ROW(j + 1)[i].vy < D_8008D62C &&
                    ARENA_ROW(j)[i + 1].vy < D_8008D62C && ARENA_ROW(j + 1)[i + 1].vy < D_8008D62C) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vx > 0xA0 && ARENA_ROW(j + 1)[i].vx > 0xA0 &&
                    ARENA_ROW(j)[i + 1].vx > 0xA0 && ARENA_ROW(j + 1)[i + 1].vx > 0xA0) {
                    continue;
                }
                if (ARENA_ROW(j)[i].vy > 0x78 && ARENA_ROW(j + 1)[i].vy > 0x78 &&
                    ARENA_ROW(j)[i + 1].vy > 0x78 && ARENA_ROW(j + 1)[i + 1].vy > 0x78) {
                    continue;
                }
                func_80034744(&col, D_800EF0F8[j][i], &out);
                p->r0 = out.r;
                p->g0 = out.g;
                p->b0 = out.b;
                func_80034744(&col, D_800EF0F8[j + 1][i], &out);
                p->r1 = out.r;
                p->g1 = out.g;
                p->b1 = out.b;
                func_80034744(&col, D_800EF0F8[j][i + 1], &out);
                p->r2 = out.r;
                p->g2 = out.g;
                p->b2 = out.b;
                func_80034744(&col, D_800EF0F8[j + 1][i + 1], &out);
                p->r3 = out.r;
                p->g3 = out.g;
                p->b3 = out.b;
                x = ARENA_ROW(j)[i].vy;
                p->x0 = ARENA_ROW(j)[i].vx;
                p->y0 = x;
                x = ARENA_ROW(j + 1)[i].vy;
                p->x1 = ARENA_ROW(j + 1)[i].vx;
                p->y1 = x;
                x = ARENA_ROW(j)[i + 1].vy;
                p->x2 = ARENA_ROW(j)[i + 1].vx;
                p->y2 = x;
                x = ARENA_ROW(j + 1)[i + 1].vy;
                p->x3 = ARENA_ROW(j + 1)[i + 1].vx;
                p->y3 = x;
                func_80035440(p, &gOt2[D_800972FC], 0);
            }
            c ^= 1;
        }
        c = 1;
        p = D_800F06B8[D_800972FC];
        p++;
    }

    s = func_800340D0(D_8008D610[5] - D_8008D610[10]);
    D_8008D610[10] = D_8008D610[5];
    D_8008D610[11] += s * 0x3000;
    j = (D_8008D610[11] >> 17) & 0x1FF;
    y.n = j - 0x2A0;
    h = D_8008D610[7] - 0xEC;
    if (h >= -0x78) {
        h = -0x78;
    }
    x = -0x78 - h;
    Battle_DrawArenaStrip(x, 0xEF, -0x78, 0x78 - x, &D_800EE100[D_800972FC][0], c, y.n);
    gModelRots[13] &= 0xFFF;
    switch (gArenaId) {
    case 1:
        D_8008D610[13] += s * 0x2800;
        j = (D_8008D610[13] >> 17) & 0x1FF;
        y.n = j - 0x2A0;
        h = D_8008D610[7] - 0x4C;
        if (h >= 0x28) {
            h = 0x28;
        }
        Battle_DrawArenaStrip(0x40, 0x8F, h, h + 0x50, &D_800EE290[D_800972FC][0], 0, y.n);
        break;
    case 2:
#ifdef VERSION_JP
        D_8008D610[13] += 0x8000;
        D_8008D610[13] += s << 13;
#else
        D_8008D610[13] += s << 13;
        if (gBattlePhase != 7 && !(gBattleFlags & 0x100000)) {
            D_8008D610[13] += 0x8000;
        }
#endif
        j = (D_8008D610[13] >> 17) & 0x1FF;
        func_80036790(0, &coord);
        coord.coord.t[0] = ((func_800341A0(D_8008D610[5] + 0x800) * 0x7D0) >> 12) + D_800FBA10[3];
        coord.coord.t[1] = 0x104;
        coord.coord.t[2] = ((func_800340D0(D_8008D610[5] + 0x800) * 0x7D0) >> 12) + D_800FBA10[5];
        func_800388A0(&coord, &m0);
        y.n = j - 0x2A0;
        if (m0.t[2] != 0) {
            j = m0.t[1] * 500 / m0.t[2];
        } else {
            j = D_8008D610[7];
        }
        if (j < -0x78) {
            j = -0x78;
        }
        if (j > 0xA0) {
            j = 0xA0;
        }
        h = j - 0x60;
        Battle_DrawArenaStrip(0x90, D_8008D610[7] - h + 0x90, h, D_8008D610[7], &D_800EE290[D_800972FC][0], 1, y.n);
        if (h > -0x78) {
            i = -0xA0;
            x = j + 0x18;
            y.q = D_800EE290[D_800972FC];
            y.q += 4;
            if (x > 0x90) {
                x = 0x90;
            }
            for (j = 0; j < 2; y.q++, j++) {
                y.q->r0 = 0x80;
                y.q->g0 = 0x80;
                y.q->b0 = 0x80;
                y.q->u0 = D_800C9198[j][0];
                y.q->v0 = -0x70 - x;
                y.q->u1 = D_800C9198[j][0] - 0x61;
                y.q->v1 = -0x70 - x;
                y.q->u2 = D_800C9198[j][0];
                y.q->v2 = 0x8F;
                y.q->u3 = D_800C9198[j][0] - 0x61;
                y.q->v3 = 0x8F;
                y.q->x0 = i;
                y.q->x2 = i;
                y.q->y0 = h - x;
                y.q->y1 = h - x;
                y.q->x1 = i + 0xA0;
                y.q->x3 = i + 0xA0;
                i = 0;
                y.q->y2 = h;
                y.q->y3 = h;
                func_80035440(y.q, &gOt3[D_800972FC], 1);
            }
        }
    }
}
