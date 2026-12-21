/* SKELETON: effects 7, 8 and 9 are written, and the other blocks are comments with their US range. Counts with --block: effect 7 --loose 66; effect 8 --loose 60, exact 138; effect 9 --loose 50, exact 133. No known shape difference is left in effect 9: its first difference is the reload of i from 0x1F0 (whole function). Notes: drafts/notes/r8-vs.md, drafts/notes/pilot-sonnet.md. */
#include "common.h"
#include "gte.h"

/*
 * US JOB/VS.X 0x8009FCE0: draws the effects of one fighter (docs/vs-split.md).
 *
 * One function of 12,386 instructions, frame 0x310. A setup part, then 27
 * effect blocks. Block k runs when D_800ED6A0[k][i] is not 0.
 *
 * Frame (measured from the retail offsets, see drafts/notes/r8-vs.md):
 *   0x010 MATRIX  ls      (GsGetLw / GsGetLs output)
 *   0x030 MATRIX  rot     (RotMatrix / ScaleMatrix output, copied to coord)
 *   0x050 s16     big[2]  (func_80049D40(big, 0, 4), indexed by i)
 *   0x058 Tbl30   tblA    (copy of a 0x30-byte .rodata table)
 *   0x088 Tbl30   tblB    (copy of a 0x30-byte .rodata table)
 *   0x0B8 SVECTOR ring[17]    (effect 14) guess: type and count
 *   0x140 s32     ringxy[34]  (effect 14) guess: type and count
 *   0x1C8 SVECTOR v15a        (effect 15)
 *   0x1D0 SVECTOR v15b        (effect 15)
 *   0x1D8 SVECTOR v16         (effect 16)
 *   0x1E0 SVECTOR v17         (effect 17)
 *   0x1E8 s32     otz         (scalar; its slot is made when effect 1
 *                              takes its address for gte_stszotz)
 *   0x1F0-0x2E4  reload spill slots (i at 0x1F0, see the notes)
 *   0x2E8-0x30C  $s0-$s7, $fp, $ra
 *
 * The array and struct locals get their slots in declaration order, so
 * keep the order of the declarations below.
 */

/* PsyQ libgte/libgs layouts. */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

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
    u32 attribute;
    GsCOORDINATE2 *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;

/*
 * The two local tables. The retail code copies them from .rodata
 * (0x8009D718 and 0x8009D748) with an alignment test, so their element
 * type has an alignment of 2. For a match they must become local
 * initializers in this file (docs/vs-split.md). The draft copies them
 * from an extern, which gives the same code: no table data here.
 */
typedef struct {
    s16 v[24];
} Tbl30;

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

/* PSY-Q P_TAG and addPrim: the bit fields give the 0xFF000000 and
 * 0xFFFFFF masks of the retail code. */
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
} P_TAG;

#define setaddr(_p0, _p1) (((P_TAG *)(_p0))->addr = (u32)(_p1))
#define getaddr(_p) (((P_TAG *)(_p))->addr)
#define addPrim(_ot, _p) setaddr(_p, getaddr(_ot)), setaddr(_ot, _p)

typedef struct {
    s32 unk0;
    u32 *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

/* GTE forms of this function that include/gte.h does not have yet.
 * Same style as gte.h; the names are the PSY-Q names. */
#define gte_ldv1(r0)                                                          \
    __asm__ volatile("lwc2 $2, 0(%0)\n\t"                                     \
                     "lwc2 $3, 4(%0)"                                         \
                     :                                                        \
                     : "r"(r0))

#define gte_ldv2(r0)                                                          \
    __asm__ volatile("lwc2 $4, 0(%0)\n\t"                                     \
                     "lwc2 $5, 4(%0)"                                         \
                     :                                                        \
                     : "r"(r0))

#define gte_ldv3(r0, r1, r2)                                                  \
    __asm__ volatile("lwc2 $0, 0(%0)\n\t"                                     \
                     "lwc2 $1, 4(%0)\n\t"                                     \
                     "lwc2 $2, 0(%1)\n\t"                                     \
                     "lwc2 $3, 4(%1)\n\t"                                     \
                     "lwc2 $4, 0(%2)\n\t"                                     \
                     "lwc2 $5, 4(%2)"                                         \
                     :                                                        \
                     : "r"(r0), "r"(r1), "r"(r2))

/* Store SXY0. */
#define gte_stsxy0(r0)                                                        \
    __asm__ volatile("swc2 $12, 0(%0)" : : "r"(r0) : "memory")

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_FT3 or POLY_FT4. */
#define gte_stsxy3_ft4(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 16(%0)\n\t"                                   \
                     "swc2 $14, 24(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* Store SXY0, SXY1, SXY2 to the xy fields of a POLY_GT3 or POLY_GT4. */
#define gte_stsxy3_gt3(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 20(%0)\n\t"                                   \
                     "swc2 $14, 32(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

/* PSY-Q gte_stszotz: OTZ = SZ3 >> 2. The 22 mfc2 of this function. */
#define gte_stszotz(r0)                                                       \
    __asm__ volatile("mfc2 $12, $19\n\t"                                      \
                     "nop\n\t"                                                \
                     "sra $12, $12, 2\n\t"                                    \
                     "sw $12, 0(%0)"                                          \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "$12", "memory")

void func_80017E1C(GsDOBJ2 *obj, s32 x, s32 y, s32 z);
void func_80049D40(void *arg0, s32 arg1, s32 arg2);
void func_800B1B58(s16 arg0);
void func_800B278C(s16 arg0);
void func_800B31A0(s16 arg0);
void func_800B4364(s32 arg0, s32 arg1, s32 arg2);
void func_800B6B44(s16 arg0);
void func_800B7264(s16 arg0);
void func_800B7C54(void);

extern Tbl30 D_8009D718;
extern Tbl30 D_8009D748;
extern Struct_8005AC80 D_8005AC80[];
extern SVECTOR D_8008BAC8[];
extern s32 D_8008D618;
extern s16 D_800972FC;
extern s16 D_800C474C[];
extern s16 D_800EC05E;
extern s16 D_800EC322;
extern POLY_FT4 *D_800EC0E8[];
extern POLY_FT4 *D_800EC6F0;
extern s16 *D_800EB8F0;
extern s16 *D_800EB8F4;
extern SVECTOR D_800EB8F8[];
extern SVECTOR D_800EBD08[];
extern s16 D_800ECF90;
extern s16 D_800ED664;
extern s16 D_800ED774[];
extern s16 D_800ED6A0[][2];
extern s16 D_800EB878[][2];
extern s32 D_800EDAD0;
extern s32 D_800EDC00;
extern GsDOBJ2 D_800EEE50;
extern GsDOBJ2 D_800EEF90;
/* Effect 8 */
extern s16 D_800EBEA8[];
extern s16 D_800ED770;
extern SVECTOR D_800EC440[];
extern s16 *D_800EC1E4;
extern s16 D_800EDAF8;
extern POLY_FT4 *D_800ECA00[];
/* Effect 9 */
typedef struct {
    u16 x, y, z, pad;
} UVEC;
extern UVEC D_8008C8A0[];
extern s16 D_800ED3B0[];
extern s16 D_800EDAD4[];
extern SVECTOR D_800ED030[][50];
extern SVECTOR D_800ED7B0[][50];
extern POLY_FT4 *D_800ED720[][2];
extern u16 D_800C4DDC[];
extern u16 D_800C4E40[];
extern u16 D_800C4EA4[];
extern u16 D_800C4F08[];
extern u16 D_800C4F6C[];
extern u16 D_800C4FD0[];
extern u16 D_800C5034[];

/*
 * DRAFT AID, not original code. A stand-in for a block that is not written
 * yet: it keeps the values that the block reads alive, and it clobbers the
 * registers that a call clobbers. It writes no instruction itself, but the
 * reloads of its inputs can be in our code at its place. try.py --block
 * drops them. Remove each one when its block is written.
 */
#define KEEP4(a, b, c, d) \
    __asm__ volatile("" : : "r"(a), "r"(b), "r"(c), "r"(d) \
                     : "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", \
                       "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory")

/* US 0x8009FCE0 */
void func_8009FCE0(s16 i) {
    MATRIX ls;
    MATRIX rot;
    s16 big[2];
    Tbl30 tblA;
    Tbl30 tblB;
    SVECTOR ring[17];
    s32 ringxy[34];
    SVECTOR v15a;
    SVECTOR v15b;
    SVECTOR v16;
    SVECTOR v17;
    s32 otz;
    GsDOBJ2 *obj;
    u16 other;
    u16 depth;
    s16 tx;
    s16 ty;
    s16 tz;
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

    /* Setup: 0x8009FCE0-0x8009FF24 */
    func_80049D40(big, 0, 4);
    tblA = D_8009D718;
    tblB = D_8009D748;
    n = 0;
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
    D_800EC322 = D_800972FC + i * 2;
    D_800EDAD0 = D_800EDC00 & 0x100000;
    if (i == 0) {
        obj = &D_800EEE50;
        other = 1;
    } else {
        other = 0;
        obj = &D_800EEF90;
    }
    depth = 0x8FC;
    if (D_8008D618 == 1) {
        depth = 0xAF0;
    } else if (D_8008D618 == 2) {
        depth = 0xCE4;
    }

    /* Effect 1: 0x8009FF24-0x800A195C (not written) */
    KEEP4(i, obj, other, depth);
    KEEP4(tx, ty, tz, n);
    KEEP4(u238, u240, u248, u250);
    KEEP4(u258, u260, u268, i);
    /* Effect 2: 0x800A1960-0x800A30EC (not written) */
    /* Effect 3: 0x800A30F0-0x800A3B4C (not written) */
    /* Effect 4: 0x800A3B50-0x800A536C (not written) */
    /* Effect 5: 0x800A5370-0x800A7464 (not written) */
    /* Effect 6: 0x800A7468-0x800A7C0C (not written) */
    /* Effect 7: 0x800A7C10-0x800A8050 */
    if (D_800ED6A0[7][i] != 0) {
        func_80017E1C(obj, D_8008BAC8[other].vx, D_8008BAC8[other].vy,
                      depth - 0x28 - D_8008BAC8[other].vz);
        t = D_800ED774[i];
        if (D_800EDAD0 == 0) {
            t++;
        }
        if (t >= 24) {
            t = 0;
            D_800ED6A0[7][i] = 0;
            D_800EB878[7][i] = 1;
        }
        D_800ED774[i] = t;
        for (k = 0; k < D_800ECF90; k++) {
            D_800EB8F8[k].vx = D_800EBD08[k].vx * t >> 2;
            D_800EB8F8[k].vy = D_800EBD08[k].vy * t >> 2;
            D_800EB8F8[k].vz = D_800EBD08[k].vz * t >> 2;
        }
        D_800EB8F4 = D_800EB8F0;
        for (k = 0; k < D_800ED664; k++) {
            gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
            gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
            gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800EC0E8[D_800EC322][k]);
            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
            gte_rtpt();
            gte_stsxy0(&D_800EC0E8[D_800EC322][k].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a = D_800ED774[i];
                c = 0x9E;
                if (a >= 8) {
                    a -= 8;
                    g = 0x28 - (a * 5 >> 1);
                    b = g >> 1;
                    c = 0x9E - (a * 79 >> 3);
                } else {
                    g = 0x28;
                    b = 0x14;
                }
                f = D_800ED6A0[7][i];
                if (f == 2) {
                    x = c + (c << 8);
                    y = c << 16;
                } else if (f == 3) {
                    x = c << 8;
                    y = (c << 16) + 1;
                } else {
                    x = c + (g << 8);
                    y = b << 16;
                }
                p = &D_800EC0E8[D_800EC322][k];
                *(u32 *)&p->r0 = x + y + 0x2E000000;
                setaddr(&D_800EC0E8[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                D_800EC6F0 = p;
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC0E8[D_800EC322][k]);
            }
            D_800EB8F4 += 26;
        }
    }
    /* Effect 8: 0x800A8050-0x800A8438 */
    if (D_800ED6A0[8][i] != 0) {
        func_80017E1C(obj, D_8008BAC8[other].vx, D_8008BAC8[other].vy,
                      depth - 0x28 - D_8008BAC8[other].vz);
        t = D_800EBEA8[i];
        if (D_800EDAD0 == 0) {
            t++;
        }
        if (t >= 24) {
            t = 0;
            D_800ED6A0[8][i] = 0;
            D_800EB878[8][i] = 1;
        }
        D_800EBEA8[i] = t;
        /* Not retail: retail computes t * 3 after the loop-count test (a
         * hoist out of the loop). Written in the loop as vx * (t * 3),
         * fold makes (vx * 3) * t. */
        f = t * 3;
        for (k = 0; k < D_800ED770; k++) {
            D_800EB8F8[k].vx = D_800EC440[k].vx * f >> 4;
            D_800EB8F8[k].vy = D_800EC440[k].vy * f >> 4;
            D_800EB8F8[k].vz = D_800EC440[k].vz * f >> 4;
        }
        D_800EB8F4 = D_800EC1E4;
        for (k = 0; k < D_800EDAF8; k++) {
            gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
            gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
            gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800ECA00[D_800EC322][k]);
            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
            gte_rtpt();
            gte_stsxy0(&D_800ECA00[D_800EC322][k].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a = D_800EBEA8[i];
                if (a >= 8) {
                    c = 0x80 - (a - 8) * 8;
                    x = c + (c << 8) + (c << 16) + 0x2E000000;
                } else {
                    x = 0x2E808080;
                }
                p = &D_800ECA00[D_800EC322][k];
                *(u32 *)&p->r0 = x;
                setaddr(&D_800ECA00[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                D_800EC6F0 = p;
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA00[D_800EC322][k]);
            }
            D_800EB8F4 += 26;
        }
    }
    /* Effect 9: 0x800A843C-0x800A8A1C */
    if (D_800ED6A0[9][i] != 0) {
        if (i == 0) {
            obj = &D_800EEE50;
        } else {
            obj = &D_800EEF90;
        }
        func_80017E1C(obj, 0, 0, 0);
        w = 7;
        tm = D_800EDAD4[i];
        for (k = 1; k < 0x30; k++) {
            /* In the loop: loop.c then hoists tm << 8 and its sign (the
             * sra 31 of the divide by 30), as retail does. Set before the
             * loop, the sra stays in the loop. */
            sc = tm << 8;
            if (tm == 0) {
                if (D_800ED3B0[i] == 0) {
                    D_800ED030[i][k].vy = D_800C4E40[k];
                    D_800ED030[i][k].vx = D_800C4DDC[k];
                    D_800ED030[i][k].vz = -D_800C4EA4[k];
                } else {
                    D_800ED030[i][k].vy = D_800C4F6C[k];
                    D_800ED030[i][k].vx = D_800C4F08[k];
                    D_800ED030[i][k].vz = -D_800C4FD0[k];
                }
                D_800ED7B0[i][k].vx = -D_8008C8A0[other].x;
                D_800ED7B0[i][k].vy = (s16)(D_8008C8A0[other].y - 0x78) + k * 10;
                D_800ED7B0[i][k].vz = depth - (D_8008C8A0[other].z - 6);
            }
            if (D_800EDAD0 == 0) {
                D_800ED030[i][k].vy -= 2;
                D_800ED7B0[i][k].vx += D_800ED030[i][k].vx;
                D_800ED7B0[i][k].vy += D_800ED030[i][k].vy;
                D_800ED7B0[i][k].vz += D_800ED030[i][k].vz;
            }
            if (D_800ED7B0[i][k].vy < 0) {
                D_800ED7B0[i][k].vy = 0;
                D_800ED030[i][k].vz >>= 1;
            }
            gte_ldv3(&D_800ED7B0[i][k], &D_800ED7B0[i][k], &D_800ED7B0[i][k]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800ED720[D_800EC322][1][k]);
            gte_avsz3();
            gte_stszotz(&otz);
            z = otz;
            px = D_800ED720[D_800EC322][1][k].x0;
            py = D_800ED720[D_800EC322][1][k].y0;
            otz = z >> 4;
            if ((u32)otz < 0x400) {
                if (D_800ED3B0[i] != 0) {
                    w = D_800C5034[k];
                }
                r = (w << 10) / (z + 0x400);
                p = &D_800ED720[D_800EC322][1][k];
                D_800EC6F0 = p;
                a = 0x100 - sc / 30;
                ((u32 *)p)[2] = (px + r) + ((py + r) << 16);
                ((u32 *)p)[4] = (px + r) + ((py - r) << 16);
                ((u32 *)p)[6] = (px - r) + ((py + r) << 16);
                ((u32 *)p)[8] = (px - r) + ((py - r) << 16);
                if (D_800EDAD4[i] < k / 2 && D_800ED3B0[i] != 0) {
                    g = a + (a << 8) + (a << 16) + 0x2C000000;
                } else {
                    g = a + (a << 8) + (a << 16) + 0x2E000000;
                }
                ((u32 *)D_800EC6F0)[1] = g;
                setaddr(&D_800ED720[D_800EC322][1][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED720[D_800EC322][1][k]);
            }
        }
        if (D_800EDAD0 == 0) {
            D_800EDAD4[i]++;
        }
        if (D_800EDAD4[i] >= 0x1E) {
            D_800EDAD4[i] = 0;
            D_800ED6A0[9][i] = 0;
            D_800EB878[9][i] = 1;
        }
    }
    /* Effect 10: 0x800A8A1C-0x800A9F08 (not written) */

    /* Effects 11-13: 0x800A9F0C-0x800A9F70 */
    if (D_800ED6A0[11][i] != 0) {
        func_800B1B58(i);
    }
    if (D_800ED6A0[12][i] != 0) {
        func_800B278C(i);
    }
    if (D_800ED6A0[13][i] != 0) {
        func_800B31A0(i);
    }

    /* Effect 14: 0x800A9F70-0x800AA7C0 (not written) */
    /* Effect 15: 0x800AA7C4-0x800AAE00 (not written) */
    /* Effect 16: 0x800AAE04-0x800AB4A4 (not written) */
    /* Effect 17: 0x800AB4A8-0x800ABCBC (not written) */

    /* Effects 18-26: 0x800ABCC0-0x800ABDD4 */
    if (D_800ED6A0[18][i] != 0) {
        func_800B4364(i, 18, 0);
    }
    if (D_800ED6A0[19][i] != 0) {
        func_800B4364(i, 19, 1);
    }
    if (D_800ED6A0[20][i] != 0) {
        func_800B4364(i, 20, 2);
    }
    if (D_800ED6A0[21][i] != 0) {
        func_800B4364(i, 21, 3);
    }
    if (D_800ED6A0[22][i] != 0) {
        func_800B4364(i, 22, 4);
    }
    if (D_800ED6A0[23][i] != 0) {
        func_800B4364(i, 23, 5);
    }
    if (D_800ED6A0[24][i] != 0) {
        func_800B4364(i, 24, 6);
    }
    if (D_800ED6A0[25][i] != 0) {
        func_800B4364(i, 25, 7);
    }
    if (D_800ED6A0[26][i] != 0) {
        func_800B4364(i, 26, 8);
    }

    /* Tail: 0x800ABDD4-0x800ABE68 */
    if (D_800C474C[i] != 0) {
        func_800B6B44(i);
    }
    if (D_800ED6A0[27][i] != 0) {
        func_800B7264(i);
    }
    if (i == 1 && D_800EC05E != 0) {
        func_800B7C54();
    }
}
