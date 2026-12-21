/* MERGE: all blocks written, merged from the round-13 lanes. Whole function (try.py --aligned): 6260 differences; retail 12386 instructions. KEEP4 lines removed (with them: 9697). Blocks: drafts/notes/r13-vs-merge.md and r13-vs-e*.md. */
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

/* BEGIN E1 FILE */
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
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
    s16 s, c;
} SinCos;

void func_80034DD0(SVECTOR *r, MATRIX *m);
void func_80034460(MATRIX *m, VECTOR *v);
void func_800385E0(GsCOORDINATE2 *c, MATRIX *m);
void func_80036858(MATRIX *m);
void func_800388A0(GsCOORDINATE2 *c, MATRIX *m);
void func_8003682C(MATRIX *m);
void func_80039020(GsDOBJ2 *obj, void *ot, s32 shift, s32 *work);

extern s16 D_800ECF30[];
extern s16 D_800ED67C[];
extern s16 D_800EBC18[][50];
extern SVECTOR D_800ECF80[];
extern SVECTOR D_8008BB00[];
extern SVECTOR D_800EDB08[];
extern s16 D_800ED678[];
extern s16 D_800ECA40[];
extern s16 D_800EDB00[];
extern s16 D_800EC6F4[];
extern s16 D_800ED660[];
extern GsDOBJ2 D_800EEE70;
extern GsDOBJ2 D_800EEFB0;
extern SVECTOR D_800ED020;
extern VECTOR D_8008C880;
extern s16 D_800C4C20[][17];
extern s16 D_800C4BDC[][17];
extern s16 D_800C4C64[];
extern u16 D_800ED798;
extern POLY_GT4 *D_800ED740[];
extern s16 D_800C5A8C[][36];
extern s16 D_800C689C[];
extern u16 D_800C4AE6;
extern s16 D_800EC898[][40];
extern u16 D_800EBE08[][40];
extern SinCos D_8005509C[];
extern s16 D_800C4ACC[];
extern POLY_FT4 *D_800ED010[];
/* END E1 FILE */
/* BEGIN E2 FILE */
/* Effect 2 */
typedef struct {
    u32 w[13];
} E2Gt4; /* POLY_GT4, 0x34 bytes: written by words only */
extern s16 D_800EC0F8[];
extern s16 D_800EC0FC[];
extern s16 D_800ECF78[];
extern s16 D_800ED772;
extern s16 D_800EC320;
extern u16 D_800EC240;
extern POLY_FT4 *D_800ED7A0[];
extern POLY_FT4 *D_800ED778[][2];
extern POLY_FT4 *D_800ED750[][2];
extern POLY_FT4 *D_800ECA18[];
extern POLY_FT4 *D_800ECA28[];
extern E2Gt4 *D_800ECFF8[];
extern E2Gt4 *D_800ED638[];
extern SVECTOR D_800ECA48[];
extern SVECTOR D_800ECE30[];
extern s16 *D_800EC998;
extern s16 *D_800ECA3C;
extern s16 D_800EC058;
extern s16 D_800EC05A;
extern s16 D_800EC05C;
extern s16 D_800EC060;
extern u16 D_800C4B1C[];
extern u16 D_800C4B3C[];
extern u16 D_800C4B5C[];
extern s16 D_800C4B7C[];
extern s16 D_800C4B9C[];
extern u16 D_800C4BBC[];
extern s16 D_800EC200[][16];
extern s16 D_800ECB50[][16];
/* END E2 FILE */
/* BEGIN E3 FILE */
typedef struct {
    u16 x, y;
} E3Pair;
extern s16 D_800ECA10[];
extern s16 D_800EDAE0[];
extern s16 D_800EDAEC[];
extern s16 D_8008D5E8[];
extern s16 D_8008D68C[];
extern E3Pair D_8008D030[][60];
extern E3Pair D_8008D210[][60];
extern E3Pair D_8008D3F0[][60];
extern SVECTOR D_8008C7E0[][10];
extern s16 D_800EC118[][50];
extern s16 D_800EC378[][50];
extern s16 D_800EC540[][50];
extern s16 D_800EC608[][50];
extern u16 D_800ECBD8[][50];
extern u16 D_800ECCA0[][50];
extern u16 D_800ECD68[][50];
extern s16 D_800C691C[];
extern s16 D_800C6930[];
extern s16 D_800C6944[];
extern s16 D_800C6958[];
extern POLY_FT4 *D_800EC7F8[];
/* END E3 FILE */
/* BEGIN E4 FILE */
extern s16 D_800ED00C[];
extern s16 D_800ED3B8[][50];
extern SVECTOR D_800EC1E8[];
extern SVECTOR D_800ED650[];
extern s16 D_800EDAF0[];
extern s16 D_800ED648[];
extern s16 D_800ED008[];
extern s16 D_800EBEAC[];
extern s16 D_800EDAE4[];
extern GsDOBJ2 D_800EEE80;
extern GsDOBJ2 D_800EEFC0;
extern u16 D_800C4AE8;
extern s16 D_800EC938[][24];
extern s16 D_800EC068[][24];
extern u16 D_800EC9A0[][24];
/* END E4 FILE */
/* BEGIN E5 FILE */

extern s16 D_800ED580[];
extern s16 D_800EC258[][50];
extern SVECTOR D_800EC248[];
extern SVECTOR D_800ED668[];
extern s16 D_800EDAF4[];
extern s16 D_800ED64C[];
extern s16 D_800ED4BC[];
extern s16 D_800EC054[];
extern s16 D_800EDAE8[];
extern GsDOBJ2 D_800EEEA0;
extern GsDOBJ2 D_800EEFE0;
extern s16 D_800ED350[][24];
extern s16 D_800EC738[][24];
extern u16 D_800ED4C0[][24];
extern s16 D_800C4AF4[];
extern u16 D_800C4B08;
extern s16 D_800ECA38;
extern s16 D_800ED598[][15];
extern s16 D_800ED480[][15];
extern POLY_FT4 *D_800ECF98[][5];
/* END E5 FILE */
/* BEGIN E6 FILE */
/* One fighter model slot of 0x140 bytes; the GsDOBJ2 is at its start. */
typedef struct {
    GsDOBJ2 d;
    u8 pad[0x130];
} E6Obj;
extern s16 D_800EC1F8[];
extern s16 D_800ED718;
extern POLY_FT4 *D_800EC808[][8];
extern u16 D_800C4C88[];
extern u8 D_800C4CA0[][25];
extern u8 D_800C4D38[][25];
extern s16 D_800C4DD0[];
/* END E6 FILE */
/* BEGIN E10 FILE */
extern s16 D_800ECBD6;
extern s16 D_800ECBD0;
extern s16 D_800ECB48[];
extern SVECTOR D_8008D6B0[];
extern s16 D_800EC6EC[];
extern s16 D_800EC6E0[];
extern s16 D_800EC6E4[];
extern s16 D_800EC6E8[];
extern SVECTOR D_800EC6D0[];
extern SVECTOR D_800ED680[];
extern s16 D_800EC1E0[];
extern POLY_FT4 *D_800ED588[];
extern POLY_FT4 *D_800ED690[];
extern POLY_FT4 *D_800ECB90[][4];
extern u16 D_800C696C[];
extern u16 D_800C6974[];
extern s16 D_800C5098[][91];
/* END E10 FILE */
/* BEGIN E14 FILE */

typedef struct {
    s16 vx, vy;
} DVECTOR;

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
} POLY_FT3;
void func_80035440(void *arg0, void *arg1, u16 arg2);
void func_800B06F4(SVECTOR *arg0, POLY_FT4 *arg1, s32 arg2);

extern s16 D_800C9230[];
extern POLY_FT3 *D_800C9640[];
extern POLY_FT4 *D_800C9650[];
extern SVECTOR D_800C9660[];
extern SVECTOR D_800C9770[];
extern SVECTOR D_800ED028;
extern SVECTOR D_8008D6A0[];
/* END E14 FILE */
/* BEGIN E15 FILE */
/* A model object of 0x140 bytes; D_800EEE50 and D_800EEF90 are two of them. */
typedef struct {
    GsDOBJ2 obj;
    u8 pad[0x130];
} E15Model;

/* One sprite of the effect: 12 bytes, 30 entries. */
typedef struct {
    u8 start;
    u8 end;
    u8 fade;
    u8 phase;
    s16 ox;
    s16 oy;
    u8 wtop;
    u8 wbot;
    u8 h;
    u8 rise;
} E15Part;

extern E15Part D_800C697C[];
extern u16 D_800C47F8[][4];
extern MATRIX D_800C4770;
extern POLY_FT4 *D_800C97F0[];
extern s16 D_800C9234[];
extern s16 D_800C9238[];
extern s16 D_800C923C[];
/* END E15 FILE */
/* BEGIN E16 FILE */

/* One sprite of the effect: 14 bytes, 20 entries. */
typedef struct {
    u8 start;
    u8 end;
    u8 fade;
    u8 phase;
    s16 oy;
    s16 oz;
    s16 ang;
    u8 rise;
    u8 w;
    u8 h;
} E16Part;

extern E16Part D_800C6AE4[];
extern u16 D_800C47B8[][4];
extern SVECTOR D_800C9250;
extern s16 D_800C9240[];
extern s16 D_800C9244[];
extern s16 D_800C9248[];
/* END E16 FILE */
/* BEGIN E17 FILE */

/* One sprite of effect 17: 12 bytes, 24 entries. */
typedef struct {
    u8 start;
    u8 end;
    u8 unk2;
    u8 phase;
    s16 ox;
    s16 oy;
    u8 w;
    u8 h;
    u8 flip;
    u8 unkB;
} E17Part;
extern u16 D_800C4790[][4];
extern E17Part D_800C6BFC[];
extern s16 D_800C6D1C[];
extern SVECTOR D_800C6D20;
extern s16 D_800C9258[];
extern s16 D_800C925C[];
extern s16 D_800C9260[];
extern s16 D_800C9270[][8];
/* END E17 FILE */

/* US 0x8009FCE0 */
void func_8009FCE0(s16 i) {
    MATRIX ls;
    MATRIX rot;
    s16 big[2];
    Tbl30 tblA;
    Tbl30 tblB;
    DVECTOR ring[34];
    s32 ringxy[34];
    SVECTOR v15a;
    SVECTOR v15b;
    SVECTOR v16;
    SVECTOR v17;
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
    E2Gt4 *e2gt;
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

    /* BEGIN E1 BODY */
    if (D_800ED6A0[1][i] != 0) {
        if (D_800ECF30[i] == 2) {
            if (D_800EB878[21][i] == 0 && D_800ED6A0[21][i] == 0) {
                D_800ED6A0[21][i] = D_800ED6A0[1][i];
            } else if (D_800EB878[21][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[1][i] = 0;
                D_800EB878[1][i] = 1;
            }
        } else if (D_800ECF30[i] == 3) {
            if (D_800EB878[18][i] == 0 && D_800ED6A0[18][i] == 0) {
                D_800ED6A0[18][i] = D_800ED6A0[1][i];
            } else if (D_800EB878[18][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[1][i] = 0;
                D_800EB878[1][i] = 1;
            }
        } else if (D_800ECF30[i] == 4) {
            if (D_800EB878[24][i] == 0 && D_800ED6A0[24][i] == 0) {
                D_800ED6A0[24][i] = D_800ED6A0[1][i];
            } else if (D_800EB878[24][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[1][i] = 0;
                D_800EB878[1][i] = 1;
            }
        } else {
            if (D_800ED67C[i] == 0) {
                if (D_800ECF30[i] == 0) {
                    for (k = 0; k < 50; k++) {
                        D_800EBC18[i][k] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (k = 0; k < 50; k++) {
                        D_800EBC18[i][k] = k;
                    }
                    big[i] = 1;
                }
                D_800ECF80[i].vx = D_8008BB00[i].vx;
                D_800ECF80[i].vy = D_8008BB00[i].vy;
                D_800ECF80[i].vz = D_8008BB00[i].vz;
                D_800EDB08[i].vx = D_800ECF80[i].vx;
                D_800EDB08[i].vy = D_800ECF80[i].vy;
                D_800EDB08[i].vz = D_800ECF80[i].vz;
                D_800ED678[i] = 0;
                if (D_800ED6A0[1][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    ty = D_8008C8A0[other].y;
                    z = D_8008C8A0[other].z;
                    D_800ECA40[i] = 13;
                    D_800EDB00[i] = 0;
                    D_800EC6F4[i] = 0;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    z = D_8008BAC8[other].vz;
                    D_800EDB00[i] = 0;
                    D_800EC6F4[i] = 0;
                    D_800ECA40[i] = 10;
                }
                D_800ED660[i] = 0;
                tz = depth - z - 0x12C;
            } else {
                if (D_800ED6A0[1][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                    ty = D_8008C8A0[other].y;
                } else if (D_800EDB00[i] == 0) {
                    tx = D_8008BAC8[other].vx;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                    ty = D_8008BAC8[other].vy;
                } else if (D_800EDB00[i] == 1) {
                    tx = D_8008C8A0[i].x;
                    ty = D_8008C8A0[i].y;
                    tz = D_8008C8A0[i].z;
                }
                if (D_800EDB00[i] == 0) {
                    n = D_800ED67C[i];
                } else {
                    n = D_800EC6F4[i];
                }
                n = D_800ECA40[i] - n;
                if (n != 0) {
                    if (D_800EDAD0 == 0) {
                        a = (tx - D_800ECF80[i].vx) / n;
                        b = (ty - D_800ECF80[i].vy) / n;
                        c = (tz - D_800ECF80[i].vz) / n;
                        D_800ECF80[i].vx += a;
                        D_800ECF80[i].vy += b;
                        D_800ECF80[i].vz += c;
                    }
                } else {
                    D_800ECF80[i].vx = tx;
                    D_800ECF80[i].vy = ty;
                    D_800ECF80[i].vz = tz;
                }
            }
            dy = ty - D_800EDB08[i].vy;
            dz = tz - D_800EDB08[i].vz;
            if (D_800EDB00[i] == 0) {
                if (D_800EDAD0 == 0) {
                    D_800ED67C[i]++;
                }
            } else {
                if (D_800EDAD0 == 0) {
                    D_800EC6F4[i]++;
                }
                if (D_800EC6F4[i] == D_800ECA40[i] + 1) {
                    D_800EC6F4[i] = D_800ECA40[i];
                    if (D_800ED660[i] >= 6) {
                        D_800ED67C[i] = 0;
                        D_800ED6A0[1][i] = 0;
                        D_800EB878[1][i] = 1;
                    } else if (D_800EDAD0 == 0) {
                        D_800ED660[i]++;
                    }
                }
            }
            if (D_800ECA40[i] < D_800ED67C[i]) {
                D_800ED67C[i] = D_800ECA40[i];
                if (D_800ED678[i] >= 6) {
                    if (D_800ED6A0[1][i] == 2) {
                        if (D_800ED678[i] >= 0x10) {
                            if (D_800EDB00[i] == 0) {
                                D_800EDB08[i].vx = D_800ECF80[i].vx;
                                D_800EDB08[i].vy = D_800ECF80[i].vy;
                                D_800EDB08[i].vz = D_800ECF80[i].vz;
                            }
                            D_800EDB00[i] = 1;
                            D_800ED678[i] = 0x10;
                        } else {
                            goto e1_count;
                        }
                    } else {
                        D_800ED678[i] = 6;
                        D_800ED67C[i] = 0;
                        D_800ED6A0[1][i] = 0;
                        D_800EB878[1][i] = 1;
                    }
                } else {
                e1_count:
                    if (D_800EDAD0 == 0) {
                        D_800ED678[i]++;
                    }
                }
            }
            for (k = 0; k < 2; k++) {
                if (i == 0) {
                    if (k == 0) {
                        obj = &D_800EEE50;
                    } else {
                        obj = &D_800EEE70;
                    }
                } else {
                    if (k == 0) {
                        obj = &D_800EEF90;
                    } else {
                        obj = &D_800EEFB0;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (k == 0) {
                    if (D_800EDAD0 == 0) {
                        D_800ED020.vz += 0xB4;
                    }
                }
                func_80034DD0(&D_800ED020, &rot);
                D_8008C880.vx = D_800C4C20[big[i]][D_800ED678[i]];
                D_8008C880.vz = D_800C4BDC[big[i]][D_800ED678[i]];
                D_8008C880.vy = D_800C4C20[big[i]][D_800ED678[i]];
                func_80034460(&rot, &D_8008C880);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = D_800ECF80[i].vx;
                obj->coord2->coord.t[1] = D_800ECF80[i].vy;
                a = D_800C4C64[D_800ED678[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800ECF80[i].vz + a;
                func_800385E0(obj->coord2, &ls);
                func_80036858(&ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                func_80039020(obj, &D_8005AC80[D_800972FC], 4, (s32 *)0x1F800000);
            }
            func_80017E1C(obj, D_800ECF80[i].vx, D_800ECF80[i].vy, D_800ECF80[i].vz);
            if (D_800EDAD0 == 0) {
                D_800ED798++;
            }
            D_800EB8F8[0].vx = 0;
            D_800EB8F8[0].vy = 0xC8;
            D_800EB8F8[0].vz = 0x15E;
            D_800EB8F8[1].vx = 0;
            D_800EB8F8[1].vy = 0xC8;
            D_800EB8F8[1].vz = -0x32;
            D_800EB8F8[2].vx = 0;
            D_800EB8F8[2].vy = -0xC8;
            D_800EB8F8[2].vz = 0x15E;
            D_800EB8F8[3].vx = 0;
            D_800EB8F8[3].vy = -0xC8;
            D_800EB8F8[3].vz = -0x32;
            a = D_800ED798 & 7;
            gte_ldv3c(&D_800EB8F8[0]);
            gte_rtpt();
            gte_stsxy3_gt3(&D_800ED740[D_800EC322][a]);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                gte_ldv0(&D_800EB8F8[3]);
                gte_rtpt();
                gte_stsxy0(&D_800ED740[D_800EC322][a].x3);
                setaddr(&D_800ED740[D_800EC322][a], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED740[D_800EC322][a]);
            }
            if (D_800ECF30[i] == 0) {
                n = (u16)D_800ED67C[i] * 4;
                if (n >= 0x30) {
                    n = 0x30;
                }
                lim = 0x9C4;
                if ((D_800ED678[i] != 0 && D_800EDB00[i] == 0) || (D_800ED660[i] != 0 && D_800EDB00[i] == 1)) {
                    t = D_800ED660[i];
                    if (D_800ED660[i] == 0) {
                        t = D_800ED678[i];
                    }
                    if (t >= 12) {
                        t = 12;
                    }
                    lim = 0x9C4 - (t << 7);
                    t = D_800ECF80[i].vz - D_800EDB08[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                } else {
                    t = D_800ECF80[i].vz - D_800EDB08[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                    if (D_800EDB00[i] == 1) {
                        lim += 0xFA;
                    }
                }
                for (k = 1; k < n; k++) {
                    t = D_800EBC18[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t >= 12) {
                        t = 0;
                    }
                    D_800EBC18[i][k] = t;
                    c = t & 1;
                    w = t * 3;
                    sx = D_800C5A8C[k][w];
                    sy = D_800C5A8C[k][w + 1];
                    sz = D_800C5A8C[k][w + 2];
                    if (D_800EDB00[i] == 1) {
                        sz = -sz + 0xFA;
                    } else {
                        sz = sz + 0x32;
                    }
                    if (dy != 0 && dz != 0) {
                        sy += dy * sz / dz;
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = sz;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED720[D_800EC322][c][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r = D_800C689C[k] * 1000 / (z + 1000);
                        p = &D_800ED720[D_800EC322][c][k];
                        px = p->x0;
                        py = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                        ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                        ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                        ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                        if (sz < 0) {
                            sz = -sz;
                        }
                        if (sz < lim) {
                            a = ((lim - sz) << 8) / lim;
                        } else {
                            a = 0;
                        }
                        g = a + (a << 8) + (a << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED720[D_800EC322][c][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED720[D_800EC322][c][k]);
                    }
                }
            } else {
                sc = 6;
                n = 13;
                lim = D_800C4AE6;
                t = D_800ECF80[i].vz - D_800EDB08[i].vz;
                if (t < 0) {
                    t = -t;
                }
                if (t < lim) {
                    lim = t;
                    if (t < 0x50) {
                        lim = 0x50;
                    }
                }
                for (k = 0; k < n; k++) {
                    t = D_800EBC18[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t > n - 1) {
                        t = 0;
                    }
                    D_800EBC18[i][k] = t;
                    if (D_800EDAD0 == 0) {
                        D_800EC898[i][k] += 0x50;
                    }
                    a = D_8005509C[D_800EBE08[i][k] & 0xFFF].c * sc;
                    b = D_8005509C[D_800EC898[i][k] & 0xFFF].s * sc;
                    sx = (u32)(a * t) >> 12;
                    sy = (u32)(b * t) >> 13;
                    sz = D_800C4ACC[t];
                    if (D_800EDB00[i] == 1) {
                        sz = -sz;
                    }
                    w = 0x100;
                    if ((D_800ED678[i] != 0 && D_800EDB00[i] == 0) || (D_800ED660[i] != 0 && D_800EDB00[i] == 1)) {
                        t = D_800ED660[i];
                        if (D_800ED660[i] == 0) {
                            t = D_800ED678[i];
                        }
                        d = lim - (lim - 0x50) * t / 16;
                        w = (d << 8) / lim;
                        sz = sz * d / lim;
                    }
                    c = -sz;
                    px = c + 0xFA;
                    if (D_800EDB00[i] == 1) {
                        px = c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (sz < lim) {
                            sy -= dy * sz / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = px;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (sz < 0) {
                            sz = -sz;
                        }
                        r = ((D_800EBC18[i][k] * (w * 14) >> 8) + 10);
                        r = r * 1000 / (z + 1000);
                        py = ((D_800EBC18[i][k] * (w * 8) >> 8) + 0x1E);
                        py = py * 1000 / (z + 1000);
                        p = &D_800ED010[D_800EC322][k];
                        sx = p->x0;
                        sy = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (sx - r) + ((sy + py) << 16);
                        ((u32 *)p)[4] = (sx - r) + ((sy - py) << 16);
                        ((u32 *)p)[6] = (sx + r) + ((sy + py) << 16);
                        ((u32 *)p)[8] = (sx + r) + ((sy - py) << 16);
                        if (sz < lim / 3) {
                            cg = (sz << 7) / (s16)(lim / 3);
                            a = 0x80;
                        } else {
                            if (sz >= lim * 2 / 3) {
                                if (sz < lim) {
                                    a = ((s16)(sz - lim * 2 / 3) << 7) / (s16)(lim / 3);
                                } else {
                                    a = 0;
                                }
                            } else {
                                a = 0x80;
                            }
                            cg = 0;
                        }
                        g = a + (cg << 8) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED010[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][k]);
                    }
                }
            }
        }
    }
    /* END E1 BODY */
    /* BEGIN E2 BODY */
    /* Effect 2: 0x800A1960-0x800A30EC */
    if (D_800ED6A0[2][i] != 0) {
        if (D_800ECF30[i] == 3) {
            if (D_800EC0F8[i] == 0) {
                if (D_800EB878[11][i] == 0 && D_800ED6A0[11][i] == 0) {
                    D_800ED6A0[11][i] = 1;
                } else if (D_800EB878[11][i] == 1) {
                    D_800ECF78[i] = 0;
                    D_800ED6A0[2][i] = 0;
                    D_800EB878[2][i] = 1;
                }
                goto e2_end;
            } else if (D_800EC0F8[i] == 1) {
                if (D_800EB878[12][i] == 0 && D_800ED6A0[12][i] == 0) {
                    D_800ED6A0[12][i] = 1;
                } else if (D_800EB878[12][i] == 1) {
                    D_800ECF78[i] = 0;
                    D_800ED6A0[2][i] = 0;
                    D_800EB878[2][i] = 1;
                }
                goto e2_end;
            } else if (D_800EC0F8[i] == 2) {
                if (D_800EB878[13][i] == 0 && D_800ED6A0[13][i] == 0) {
                    D_800ED6A0[13][i] = 1;
                } else if (D_800EB878[13][i] == 1) {
                    D_800ECF78[i] = 0;
                    D_800ED6A0[2][i] = 0;
                    D_800EB878[2][i] = 1;
                }
                goto e2_end;
            }
        }
        if (D_800EDAD0 == 0) {
            D_800ED772 += 0x14;
        }
        if (D_800ED6A0[2][i] != 4) {
            func_80017E1C(obj, D_8008BB00[i].vx, D_8008BB00[i].vy, D_8008BB00[i].vz + 0x28);
            if (D_800ECF30[i] != 0) {
                w = D_800ECF78[i] * 90 / 37;
            } else {
                w = D_800ECF78[i] * 60 / 37;
            }
            D_800EB8F8[0].vx = 0;
            D_800EB8F8[0].vy = 0;
            D_800EB8F8[0].vz = 0;
            gte_ldv3(D_800EB8F8, D_800EB8F8, D_800EB8F8);
            gte_rtpt();
            gte_avsz3();
            gte_stszotz(&otz);
            if (D_800ED6A0[2][i] == 1) {
                gte_stsxy0(&D_800ED7A0[D_800EC322]->x0);
                z = otz;
                otz = z >> 4;
                if ((u32)otz < 0x400) {
                    r = w * 1000 / (z + 1000);
                    p = D_800ED7A0[D_800EC322];
                    px = p->x0;
                    py = p->y0;
                    ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                    ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                    ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                    ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                    a = D_800ECF78[i] * 200 / 37 + 0x38;
                    ((u32 *)p)[1] = a + (a << 8) + (a << 16) + 0x2E000000;
                    setaddr(D_800ED7A0[D_800EC322], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED7A0[D_800EC322]);
                }
            } else if (D_800ED6A0[2][i] == 2) {
                gte_stsxy0(&D_800ED778[D_800EC322][1]->x0);
                z = otz;
                otz = z >> 4;
                if ((u32)otz < 0x400) {
                    r = w * 1000 / (z + 1000);
                    p = D_800ED778[D_800EC322][1];
                    px = p->x0;
                    py = p->y0;
                    ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                    ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                    ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                    ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                    a = D_800ECF78[i] * 200 / 37 + 0x38;
                    ((u32 *)p)[1] = a + (a << 8) + (a << 16) + 0x2E000000;
                    setaddr(D_800ED778[D_800EC322][1], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED778[D_800EC322][1]);
                }
            } else if (D_800ED6A0[2][i] == 3) {
                gte_stsxy0(&D_800ED750[D_800EC322][0]->x0);
                z = otz;
                otz = z >> 4;
                if ((u32)otz < 0x400) {
                    r = w * 1000 / (z + 1000);
                    p = D_800ED750[D_800EC322][0];
                    px = p->x0;
                    py = p->y0;
                    ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                    ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                    ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                    ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                    a = D_800ECF78[i] * 200 / 37 + 0x38;
                    ((u32 *)p)[1] = a + (a << 8) + (a << 16) + 0x2E000000;
                    setaddr(D_800ED750[D_800EC322][0], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED750[D_800EC322][0]);
                }
            }
        }
        func_80017E1C(obj, D_8008BB00[i].vx, D_8008BB00[i].vy, D_8008BB00[i].vz);
        if (D_800ED6A0[2][i] != 4) {
            t = D_800ECF78[i];
            if (t >= 19) {
                t -= 19;
            }
            c = t * 118 / 19 + 10;
            g = t * 128 / 19;
            if (D_800ECF78[i] < 38) {
                if (D_800ECF30[i] == 2 || D_800ECF30[i] == 4) {
                    for (k = 0; k < D_800EC05C; k++) {
                        f = (19 - t) * 3;
                        D_800EB8F8[k].vx = D_800ECA48[k].vx * f / 19;
                        D_800EB8F8[k].vy = D_800ECA48[k].vy * f / 19;
                        D_800EB8F8[k].vz = D_800ECA48[k].vz * f / 19;
                    }
                    D_800EB8F4 = D_800EC998;
                    for (k = 0; k < D_800EC058; k++) {
                        gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
                        gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
                        gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&D_800ECFF8[D_800EC322][k]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
                            gte_rtpt();
                            gte_stsxy0(&D_800ECFF8[D_800EC322][k].w[11]);
                            addPrim(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECFF8[D_800EC322][k]);
                        }
                        D_800EB8F4 += 26;
                    }
                } else if (D_800ECF30[i] == 1) {
                    for (k = 0; k < D_800EC060; k++) {
                        f = (19 - t) * 3;
                        D_800EB8F8[k].vx = D_800ECE30[k].vx * f / 19;
                        D_800EB8F8[k].vy = D_800ECE30[k].vy * f / 19;
                        D_800EB8F8[k].vz = D_800ECE30[k].vz * f / 19;
                    }
                    D_800EB8F4 = D_800ECA3C;
                    for (k = 0; k < D_800EC05A; k++) {
                        gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
                        gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
                        gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&D_800ED638[D_800EC322][k]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
                            gte_rtpt();
                            gte_stsxy0(&D_800ED638[D_800EC322][k].w[11]);
                            if (D_800ED6A0[2][i] == 1) {
                                x = c + 0x3E000000;
                                y = g + 0x3E000000;
                            } else if (D_800ED6A0[2][i] == 3) {
                                x = c + (c << 8) + (c << 16) + 0x3E000000;
                                y = g + (g << 8) + (c << 16) + 0x3E000000;
                            } else {
                                x = (c << 16) + 0x3E000000;
                                y = x;
                            }
                            e2gt = &D_800ED638[D_800EC322][k];
                            e2gt->w[1] = x;
                            e2gt->w[7] = x;
                            e2gt->w[4] = y;
                            e2gt->w[10] = y;
                            setaddr(&D_800ED638[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                            D_800EC6F0 = (POLY_FT4 *)e2gt;
                            setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED638[D_800EC322][k]);
                        }
                        D_800EB8F4 += 26;
                    }
                }
            }
        }
        if (D_800ECF78[i] < 38) {
            D_800EC320 = (38 - D_800ECF78[i]) * 10;
            if (D_800ED6A0[2][i] == 4) {
                D_800EC320 = 0;
            }
            for (k = 0; k < 16; k++) {
                e2ang = D_800C4BBC[k] + D_800EC200[i][k];
                n = D_800ECB50[i][k];
                a = *(s32 *)&D_8005509C[e2ang & 0xFFF];
                e2sin = a >> 16;
                e2cos = a;
                if (D_800EDAD0 == 0) {
                    D_800ECB50[i][k] = n + 1;
                }
                px = D_800C4B7C[k] * (19 - n) / 19;
                if (px < D_800EC320) {
                    D_800ECB50[i][k] = 0;
                    if (D_800EDAD0 == 0) {
                        D_800EC200[i][k] += 0x1000;
                    }
                    n = 0;
                    px = D_800C4B7C[k] * (19 - n) / 19;
                    e2ang = D_800C4BBC[k] + D_800EC200[i][k];
                }
                py = D_800C4B9C[k] * (19 - n) / 19;
                D_800EB8F8[0].vx = px * e2sin >> 12;
                D_800EB8F8[0].vy = px * e2cos >> 12;
                D_800EB8F8[0].vz = 0;
                D_800EB8F8[1].vx = py * e2sin >> 12;
                D_800EB8F8[1].vy = py * e2cos >> 12;
                D_800EB8F8[1].vz = 0;
                e2s = D_8005509C[(e2ang + 0x1E) & 0xFFF].c;
                e2c = D_8005509C[(e2ang + 0x1E) & 0xFFF].s;
                D_800EB8F8[2].vx = px * e2s >> 12;
                D_800EB8F8[2].vy = px * e2c >> 12;
                D_800EB8F8[2].vz = 0;
                D_800EB8F8[3].vx = py * e2s >> 12;
                D_800EB8F8[3].vy = py * e2c >> 12;
                D_800EB8F8[3].vz = 0;
                gte_ldv3c(D_800EB8F8);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ECA18[D_800EC322][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECA18[D_800EC322][k].x3);
                    a = ((0x488 - py) << 8) / 1160;
                    p = &D_800ECA18[D_800EC322][k];
                    *(u32 *)&p->r0 = a + (a << 8) + (a << 16) + 0x2E000000;
                    setaddr(&D_800ECA18[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA18[D_800EC322][k]);
                }
            }
            if (D_800ED6A0[2][i] != 4) {
                if (D_800EDAD0 == 0) {
                    D_800EC240 += 10;
                }
                x = 0x2E808080;
                e2n = D_800ECF78[i];
                for (k = 0; k < 16; k++) {
                    b = D_800C4B3C[k] + e2n * D_800C4B1C[k];
                    a = *(s32 *)&D_8005509C[b & 0xFFF];
                    D_800EB8F8[0].vx = 0;
                    D_800EB8F8[0].vy = 0;
                    D_800EB8F8[0].vz = 0;
                    e2rad = 0x320;
                    D_800EB8F8[1].vz = 0x12C;
                    D_800EB8F8[1].vx = (a >> 16) * e2rad >> 12;
                    D_800EB8F8[1].vy = (s16)a * e2rad >> 12;
                    e2s = D_8005509C[(b + D_800C4B5C[k]) & 0xFFF].c;
                    e2c = D_8005509C[(b + D_800C4B5C[k]) & 0xFFF].s;
                    D_800EB8F8[3].vz = 0x12C;
                    D_800EB8F8[3].vx = e2s * e2rad >> 12;
                    D_800EB8F8[3].vy = e2c * e2rad >> 12;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ECA28[D_800EC322][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        gte_ldv0(&D_800EB8F8[1]);
                        gte_rtpt();
                        gte_stsxy0(&D_800ECA28[D_800EC322][k].x3);
                        p = &D_800ECA28[D_800EC322][k];
                        *(u32 *)&p->r0 = x;
                        setaddr(&D_800ECA28[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        D_800EC6F0 = p;
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA28[D_800EC322][k]);
                    }
                }
            }
        }
        if (D_800EDAD0 == 0) {
            D_800ECF78[i]++;
        }
        if (D_800ECF78[i] >= 38 || D_800EC0FC[i] >= 38) {
            D_800ECF78[i] = 0;
            D_800ED6A0[2][i] = 0;
            D_800EB878[2][i] = 1;
        }
    }
e2_end:;
    /* END E2 BODY */
    /* BEGIN E3 BODY */
    /* Effect 3: 0x800A30F0-0x800A3B50 */
    if (D_800ED6A0[3][i] != 0) {
        if (D_800ECA10[i] == 0) {
            if (D_8008D5E8[i] == 0) {
                D_800EDAEC[i] = 0;
                goto e3end;
            }
            k = 0x32 / D_8008D5E8[i];
            if (k >= 10) {
                k = 10;
            }
            D_800EDAEC[i] = k;
            D_800EDAE0[i] = 0;
            for (k = 0; k < 0x32; k++) {
                D_800EC118[i][k] = 0;
            }
        }
        func_80017E1C(obj, 0, 0, 0);
        if (D_800ECA10[i] > D_800EDAE0[i] && D_800EDAE0[i] < D_800EDAEC[i]) {
            n = D_800EDAE0[i] * D_8008D5E8[i];
            t = D_800ECA10[i] & 7;
            for (k = 0; k < D_8008D5E8[i]; k++) {
                D_800ECBD8[i][n] = D_8008D030[i][D_8008D68C[i] + k].x;
                D_800ECCA0[i][n] = D_8008D210[i][D_8008D68C[i] + k].x;
                D_800ECD68[i][n] = D_8008D3F0[i][D_8008D68C[i] + k].x;
                D_800EC378[i][n] = D_8008C7E0[i][k].vx * D_800C6930[t] >> 8;
                D_800EC540[i][n] = D_8008C7E0[i][k].vy * D_800C6930[t] >> 8;
                D_800EC608[i][n] = D_8008C7E0[i][k].vz * D_800C6930[t] >> 8;
                n++;
            }
            D_800EDAE0[i]++;
        }
        w = D_800EDAE0[i] * D_8008D5E8[i];
        for (k = 0; k < w; k++) {
            if (D_800EDAD0 == 0) {
                D_800ECBD8[i][k] += D_800EC378[i][k] * D_800C6944[D_800EC118[i][k]] >> 8;
                D_800ECCA0[i][k] += D_800EC540[i][k] * D_800C6944[D_800EC118[i][k]] >> 8;
                D_800ECD68[i][k] += D_800EC608[i][k] * D_800C6944[D_800EC118[i][k]] >> 8;
                if (D_800EC118[i][k] != -1) {
                    D_800EC118[i][k]++;
                }
            }
            if (D_800EC118[i][k] >= D_800EDAEC[i]) {
                a = D_800ECA10[i] & 7;
                n = k - k / D_8008D5E8[i] * D_8008D5E8[i];
                D_800ECBD8[i][k] = D_8008D030[i][D_8008D68C[i] + n].x;
                D_800ECCA0[i][k] = D_8008D210[i][D_8008D68C[i] + n].x;
                D_800ECD68[i][k] = D_8008D3F0[i][D_8008D68C[i] + n].x;
                D_800EC378[i][k] = D_8008C7E0[i][n].vx * D_800C6930[a] >> 8;
                D_800EC540[i][k] = D_8008C7E0[i][n].vy * D_800C6930[a] >> 8;
                D_800EC608[i][k] = D_8008C7E0[i][n].vz * D_800C6930[a] >> 8;
                D_800EC118[i][k] = 0;
                if (D_800ECA10[i] >= 0x1F) {
                    D_800EC118[i][k] = -1;
                }
            }
        }
        for (k = 0; k < w; k++) {
            if (D_800EC118[i][k] != -1) {
                D_800EB8F8[0].vx = D_800ECBD8[i][k];
                D_800EB8F8[0].vy = D_800ECCA0[i][k];
                D_800EB8F8[0].vz = D_800ECD68[i][k];
                gte_ldv0(&D_800EB8F8[0]);
                gte_ldv1(&D_800EB8F8[0]);
                gte_ldv2(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800EC7F8[D_800EC322][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                z = otz;
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    c = D_800EC118[i][k];
                    r = (D_800C6958[c] << 10) / (z + 0x400);
                    p = &D_800EC7F8[D_800EC322][k];
                    px = p->x0;
                    py = p->y0;
                    D_800EC6F0 = p;
                    ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                    ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                    ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                    ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                    ((u32 *)p)[1] = (((D_800C691C[c] << 8) + (D_800C691C[c] & 0xFF)) & 0xFFFFFF) + 0x2E000000;
                    setaddr(&D_800EC7F8[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC7F8[D_800EC322][k]);
                }
            }
        }
        if (D_800EDAD0 == 0) {
            D_800ECA10[i]++;
        }
        if (D_800ECA10[i] >= 0x28) {
        e3end:
            D_800EB878[3][i] = 1;
            D_800ED6A0[3][i] = 0;
            D_800ECA10[i] = 0;
        }
    }
    /* END E3 BODY */
    /* BEGIN E4 BODY */
    if (D_800ED6A0[4][i] != 0) {
        if (D_800ECF30[i] == 2) {
            if (D_800EB878[22][i] == 0 && D_800ED6A0[22][i] == 0) {
                D_800ED6A0[22][i] = D_800ED6A0[4][i];
            } else if (D_800EB878[22][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[4][i] = 0;
                D_800EB878[4][i] = 1;
            }
        } else if (D_800ECF30[i] == 3) {
            if (D_800EB878[19][i] == 0 && D_800ED6A0[19][i] == 0) {
                D_800ED6A0[19][i] = D_800ED6A0[4][i];
            } else if (D_800EB878[19][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[4][i] = 0;
                D_800EB878[4][i] = 1;
            }
        } else if (D_800ECF30[i] == 4) {
            if (D_800EB878[25][i] == 0 && D_800ED6A0[25][i] == 0) {
                D_800ED6A0[25][i] = D_800ED6A0[4][i];
            } else if (D_800EB878[25][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[4][i] = 0;
                D_800EB878[4][i] = 1;
            }
        } else {
            if (D_800ED00C[i] == 0) {
                if (D_800ECF30[i] == 0) {
                    for (k = 0; k < 50; k++) {
                        D_800ED3B8[i][k] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (k = 0; k < 50; k++) {
                        D_800ED3B8[i][k] = k;
                    }
                    big[i] = 1;
                }
                D_800EC1E8[i].vx = D_8008BB00[i].vx;
                D_800EC1E8[i].vy = D_8008BB00[i].vy;
                D_800EC1E8[i].vz = D_8008BB00[i].vz;
                D_800ED650[i].vx = D_800EC1E8[i].vx;
                D_800ED650[i].vy = D_800EC1E8[i].vy;
                D_800ED650[i].vz = D_800EC1E8[i].vz;
                D_800EDAF0[i] = 0;
                if (D_800ED6A0[4][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    ty = D_8008C8A0[other].y;
                    z = D_8008C8A0[other].z;
                    D_800ED648[i] = 13;
                    D_800ED008[i] = 0;
                    D_800EBEAC[i] = 0;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    z = D_8008BAC8[other].vz;
                    D_800ED008[i] = 0;
                    D_800EBEAC[i] = 0;
                    D_800ED648[i] = 10;
                }
                D_800EDAE4[i] = 0;
                tz = depth - z - 0x12C;
            } else {
                if (D_800ED6A0[4][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                    ty = D_8008C8A0[other].y;
                } else if (D_800ED008[i] == 0) {
                    tx = D_8008BAC8[other].vx;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                    ty = D_8008BAC8[other].vy;
                } else if (D_800ED008[i] == 1) {
                    tx = D_8008C8A0[i].x;
                    ty = D_8008C8A0[i].y;
                    tz = D_8008C8A0[i].z;
                }
                if (D_800ED008[i] == 0) {
                    n = D_800ED00C[i];
                } else {
                    n = D_800EBEAC[i];
                }
                n = D_800ED648[i] - n;
                if (n != 0) {
                    if (D_800EDAD0 == 0) {
                        a = (tx - D_800EC1E8[i].vx) / n;
                        b = (ty - D_800EC1E8[i].vy) / n;
                        c = (tz - D_800EC1E8[i].vz) / n;
                        D_800EC1E8[i].vx += a;
                        D_800EC1E8[i].vy += b;
                        D_800EC1E8[i].vz += c;
                    }
                } else {
                    D_800EC1E8[i].vx = tx;
                    D_800EC1E8[i].vy = ty;
                    D_800EC1E8[i].vz = tz;
                }
            }
            dy = ty - D_800ED650[i].vy;
            dz = tz - D_800ED650[i].vz;
            if (D_800ED008[i] == 0) {
                if (D_800EDAD0 == 0) {
                    D_800ED00C[i]++;
                }
            } else {
                if (D_800EDAD0 == 0) {
                    D_800EBEAC[i]++;
                }
                if (D_800EBEAC[i] == D_800ED648[i] + 1) {
                    D_800EBEAC[i] = D_800ED648[i];
                    if (D_800EDAE4[i] >= 6) {
                        D_800ED00C[i] = 0;
                        D_800ED6A0[4][i] = 0;
                        D_800EB878[4][i] = 1;
                    } else if (D_800EDAD0 == 0) {
                        D_800EDAE4[i]++;
                    }
                }
            }
            if (D_800ED648[i] < D_800ED00C[i]) {
                D_800ED00C[i] = D_800ED648[i];
                if (D_800EDAF0[i] >= 6) {
                    if (D_800ED6A0[4][i] == 2) {
                        if (D_800EDAF0[i] >= 0x10) {
                            if (D_800ED008[i] == 0) {
                                D_800ED650[i].vx = D_800EC1E8[i].vx;
                                D_800ED650[i].vy = D_800EC1E8[i].vy;
                                D_800ED650[i].vz = D_800EC1E8[i].vz;
                            }
                            D_800ED008[i] = 1;
                        } else {
                            goto e4_count;
                        }
                    } else {
                        D_800EDAF0[i] = 6;
                        D_800ED00C[i] = 0;
                        D_800ED6A0[4][i] = 0;
                        D_800EB878[4][i] = 1;
                    }
                } else {
                e4_count:
                    if (D_800EDAD0 == 0) {
                        D_800EDAF0[i]++;
                    }
                }
            }
            for (k = 0; k < 2; k++) {
                if (i == 0) {
                    obj = &D_800EEE80;
                    if (k != 0) {
                        obj++;
                    }
                } else {
                    obj = &D_800EEFC0;
                    if (k != 0) {
                        obj++;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (k == 0) {
                    if (D_800EDAD0 == 0) {
                        D_800ED020.vz += 0x118;
                    }
                }
                func_80034DD0(&D_800ED020, &rot);
                D_8008C880.vx = D_800C4C20[big[i]][D_800EDAF0[i]];
                D_8008C880.vz = D_800C4BDC[big[i]][D_800EDAF0[i]];
                D_8008C880.vy = D_800C4C20[big[i]][D_800EDAF0[i]];
                func_80034460(&rot, &D_8008C880);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = D_800EC1E8[i].vx;
                obj->coord2->coord.t[1] = D_800EC1E8[i].vy;
                a = D_800C4C64[D_800EDAF0[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800EC1E8[i].vz + a;
                func_800385E0(obj->coord2, &ls);
                func_80036858(&ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                func_80039020(obj, &D_8005AC80[D_800972FC], 4, (s32 *)0x1F800000);
            }
            func_80017E1C(obj, D_800EC1E8[i].vx, D_800EC1E8[i].vy, D_800EC1E8[i].vz);
            if (D_800ECF30[i] == 0) {
                n = (u16)D_800ED00C[i] * 4;
                if (n >= 0x28) {
                    n = 0x28;
                }
                lim = 0x9C4;
                if ((D_800EDAF0[i] != 0 && D_800ED008[i] == 0) || (D_800EDAE4[i] != 0 && D_800ED008[i] == 1)) {
                    if (D_800EDAE4[i] != 0) {
                        t = (u16)D_800EDAE4[i];
                    } else {
                        t = D_800EDAF0[i];
                    }
                    if (t >= 12) {
                        t = 12;
                    }
                    lim = 0x9C4 - (t << 7);
                    t = D_800EC1E8[i].vz - D_800ED650[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                } else {
                    t = D_800EC1E8[i].vz - D_800ED650[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                    if (D_800ED008[i] == 1) {
                        lim += 0xFA;
                    }
                }
                for (k = 1; k < n; k++) {
                    t = D_800ED3B8[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t >= 14) {
                        t = 0;
                    }
                    c = t & 1;
                    D_800ED3B8[i][k] = t;
                    w = t * 3;
                    sx = D_800C5A8C[k][w] >> 1;
                    sy = D_800C5A8C[k][w + 1] >> 1;
                    px = D_800C5A8C[k][w + 2];
                    if (D_800ED008[i] == 1) {
                        px = -px + 0xFA;
                    } else {
                        px = px + 0x64;
                    }
                    /* sz is not set in this branch: retail reads it so. */
                    if (dy != 0 && dz != 0 && sz < lim) {
                        sy += dy * px / dz;
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = px;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED778[D_800EC322][c][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r = D_800C689C[k] * 1000 / (z + 1000);
                        p = &D_800ED778[D_800EC322][c][k];
                        sx = p->x0;
                        sy = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (sx - r) + ((sy + r) << 16);
                        ((u32 *)p)[4] = (sx - r) + ((sy - r) << 16);
                        ((u32 *)p)[6] = (sx + r) + ((sy + r) << 16);
                        ((u32 *)p)[8] = (sx + r) + ((sy - r) << 16);
                        if (px < 0) {
                            px = -px;
                        }
                        if (px < lim) {
                            a = ((lim - px) << 8) / lim;
                        } else {
                            a = 0;
                        }
                        g = a + (a << 8) + (a << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED778[D_800EC322][c][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED778[D_800EC322][c][k]);
                    }
                }
            } else if (D_800ECF30[i] == 1) {
                sc = 6;
                n = 14;
                lim = D_800C4AE8;
                t = D_800EC1E8[i].vz - D_800ED650[i].vz;
                if (t < 0) {
                    t = -t;
                }
                if (t < lim) {
                    lim = t;
                    if (t < 0x50) {
                        lim = 0x50;
                    }
                }
                for (k = 1; k < n; k++) {
                    t = D_800EC938[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t > n - 1) {
                        t = 0;
                    }
                    D_800EC938[i][k] = t;
                    if (D_800EDAD0 == 0) {
                        D_800EC068[i][k] += 0x50;
                    }
                    a = D_8005509C[D_800EC9A0[i][k] & 0xFFF].c * sc;
                    b = D_8005509C[D_800EC068[i][k] & 0xFFF].s * sc;
                    sx = (u32)(a * t) >> 12;
                    sy = (u32)(b * t) >> 13;
                    sz = D_800C4ACC[t];
                    if (D_800ED008[i] == 1) {
                        sz = -sz;
                    }
                    w = 0x100;
                    if ((D_800EDAF0[i] != 0 && D_800ED008[i] == 0) || (D_800EDAE4[i] != 0 && D_800ED008[i] == 1)) {
                        if (D_800EDAE4[i] != 0) {
                            t = (u16)D_800EDAE4[i];
                        } else {
                            t = D_800EDAF0[i];
                        }
                        d = lim - (lim - 0x50) * t / 16;
                        w = (d << 8) / lim;
                        sz = sz * d / lim;
                    }
                    c = -sz;
                    px = c + 0xFA;
                    if (D_800ED008[i] == 1) {
                        px = c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (sz < lim) {
                            sy -= dy * sz / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = px;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (sz < 0) {
                            sz = -sz;
                        }
                        r = ((D_800EC938[i][k] * (w * 14) >> 8) + 10);
                        r = r * 1000 / (z + 1000);
                        py = ((D_800EC938[i][k] * (w * 7) >> 8) + 0x14);
                        py = py * 1000 / (z + 1000);
                        p = &D_800ED010[D_800EC322][k];
                        x = D_800ED010[D_800EC322][k].x0;
                        y = D_800ED010[D_800EC322][k].y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (x - r) + ((y + py) << 16);
                        ((u32 *)p)[4] = (x - r) + ((y - py) << 16);
                        ((u32 *)p)[6] = (x + r) + ((y + py) << 16);
                        ((u32 *)p)[8] = (x + r) + ((y - py) << 16);
                        if (sz >= lim) {
                            g = 0x2E000000;
                        } else {
                            a = (lim - sz) * 84 / lim;
                            g = (a << 8) + a + ((a + (a >> 2)) << 16) + 0x2E000000;
                        }
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED010[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][k]);
                    }
                }
            }
        }
    }
    /* END E4 BODY */
    /* BEGIN E5 BODY */
    if (D_800ED6A0[5][i] != 0) {
        if (D_800ECF30[i] == 2) {
            if (D_800EB878[23][i] == 0 && D_800ED6A0[23][i] == 0) {
                D_800ED6A0[23][i] = D_800ED6A0[5][i];
            } else if (D_800EB878[23][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[5][i] = 0;
                D_800EB878[5][i] = 1;
            }
        } else if (D_800ECF30[i] == 3) {
            if (D_800EB878[20][i] == 0 && D_800ED6A0[20][i] == 0) {
                D_800ED6A0[20][i] = D_800ED6A0[5][i];
            } else if (D_800EB878[20][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[5][i] = 0;
                D_800EB878[5][i] = 1;
            }
        } else if (D_800ECF30[i] == 4) {
            if (D_800EB878[26][i] == 0 && D_800ED6A0[26][i] == 0) {
                D_800ED6A0[26][i] = D_800ED6A0[5][i];
            } else if (D_800EB878[26][i] == 1) {
                D_800ED67C[i] = 0;
                D_800ED6A0[5][i] = 0;
                D_800EB878[5][i] = 1;
            }
        } else {
            if (D_800ED580[i] == 0) {
                if (D_800ECF30[i] == 0) {
                    for (k = 0; k < 50; k++) {
                        D_800EC258[i][k] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (k = 0; k < 50; k++) {
                        D_800EC258[i][k] = k;
                    }
                    big[i] = 1;
                }
                D_800EC248[i].vx = D_8008BB00[i].vx;
                D_800EC248[i].vy = D_8008BB00[i].vy;
                D_800EC248[i].vz = D_8008BB00[i].vz;
                D_800ED668[i].vx = D_800EC248[i].vx;
                D_800ED668[i].vy = D_800EC248[i].vy;
                D_800ED668[i].vz = D_800EC248[i].vz;
                D_800EDAF4[i] = 0;
                if (D_800ED6A0[5][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    ty = D_8008C8A0[other].y;
                    z = D_8008C8A0[other].z;
                    D_800ED64C[i] = 13;
                    D_800ED4BC[i] = 0;
                    D_800EC054[i] = 0;
                    D_800EDAE8[i] = 0;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    z = D_8008BAC8[other].vz;
                    D_800ED4BC[i] = 0;
                    D_800EC054[i] = 0;
                    D_800ED64C[i] = 10;
                    D_800EDAE8[i] = 0;
                }
                tz = depth - z - 0x12C;
            } else {
                if (D_800ED6A0[5][i] == 1) {
                    tx = D_8008C8A0[other].x;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                    ty = D_8008C8A0[other].y;
                } else if (D_800ED4BC[i] == 0) {
                    tx = D_8008BAC8[other].vx;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                    ty = D_8008BAC8[other].vy;
                } else if (D_800ED4BC[i] == 1) {
                    tx = D_8008C8A0[i].x;
                    ty = D_8008C8A0[i].y;
                    tz = D_8008C8A0[i].z;
                }
                if (D_800ED4BC[i] == 0) {
                    n = D_800ED580[i];
                } else {
                    n = D_800EC054[i];
                }
                n = D_800ED64C[i] - n;
                if (n != 0) {
                    if (D_800EDAD0 == 0) {
                        a = (tx - D_800EC248[i].vx) / n;
                        b = (ty - D_800EC248[i].vy) / n;
                        c = (tz - D_800EC248[i].vz) / n;
                        D_800EC248[i].vx += a;
                        D_800EC248[i].vy += b;
                        D_800EC248[i].vz += c;
                    }
                } else {
                    D_800EC248[i].vx = tx;
                    D_800EC248[i].vy = ty;
                    D_800EC248[i].vz = tz;
                }
            }
            dy = ty - D_800ED668[i].vy;
            dz = tz - D_800ED668[i].vz;
            if (D_800ED4BC[i] == 0) {
                if (D_800EDAD0 == 0) {
                    D_800ED580[i]++;
                }
            } else {
                if (D_800EDAD0 == 0) {
                    D_800EC054[i]++;
                }
                if (D_800EC054[i] == D_800ED64C[i] + 1) {
                    D_800EC054[i] = D_800ED64C[i];
                    if (D_800EDAE8[i] >= 6) {
                        D_800ED580[i] = 0;
                        D_800ED6A0[5][i] = 0;
                        D_800EB878[5][i] = 1;
                    } else if (D_800EDAD0 == 0) {
                        D_800EDAE8[i]++;
                    }
                }
            }
            if (D_800ED64C[i] < D_800ED580[i]) {
                D_800ED580[i] = D_800ED64C[i];
                if (D_800EDAF4[i] >= 6) {
                    if (D_800ED6A0[5][i] == 2) {
                        if (D_800EDAF4[i] >= 0x10) {
                            if (D_800ED4BC[i] == 0) {
                                D_800ED668[i].vx = D_800EC248[i].vx;
                                D_800ED668[i].vy = D_800EC248[i].vy;
                                D_800ED668[i].vz = D_800EC248[i].vz;
                            }
                            D_800ED4BC[i] = 1;
                        } else {
                            goto e5_count;
                        }
                    } else {
                        D_800EDAF4[i] = 6;
                        D_800ED580[i] = 0;
                        D_800ED6A0[5][i] = 0;
                        D_800EB878[5][i] = 1;
                    }
                } else {
                e5_count:
                    if (D_800EDAD0 == 0) {
                        D_800EDAF4[i]++;
                    }
                }
            }
            for (k = 0; k < 2; k++) {
                if (i == 0) {
                    obj = &D_800EEEA0;
                    if (k != 0) {
                        obj++;
                    }
                } else {
                    obj = &D_800EEFE0;
                    if (k != 0) {
                        obj++;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (k == 0) {
                    if (D_800EDAD0 == 0) {
                        D_800ED020.vz += 0x118;
                    }
                }
                func_80034DD0(&D_800ED020, &rot);
                D_8008C880.vx = D_800C4C20[big[i]][D_800EDAF4[i]];
                D_8008C880.vz = D_800C4BDC[big[i]][D_800EDAF4[i]];
                D_8008C880.vy = D_800C4C20[big[i]][D_800EDAF4[i]];
                func_80034460(&rot, &D_8008C880);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = D_800EC248[i].vx;
                obj->coord2->coord.t[1] = D_800EC248[i].vy;
                a = D_800C4C64[D_800EDAF4[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800EC248[i].vz + a;
                func_800385E0(obj->coord2, &ls);
                func_80036858(&ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                func_80039020(obj, &D_8005AC80[D_800972FC], 4, (s32 *)0x1F800000);
            }
            func_80017E1C(obj, D_800EC248[i].vx, D_800EC248[i].vy, D_800EC248[i].vz);
            sc = 6;
            if (D_800ECF30[i] == 0) {
                n = (u16)D_800ED580[i] * 4;
                if (n >= 0x28) {
                    n = 0x28;
                }
                lim = 0x9C4;
                if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                    t = D_800EDAE8[i];
                    if (D_800EDAE8[i] == 0) {
                        t = D_800EDAF4[i];
                    }
                    if (t >= 12) {
                        t = 12;
                    }
                    lim = 0x9C4 - (t << 7);
                    t = D_800EC248[i].vz - D_800ED668[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                } else {
                    t = D_800EC248[i].vz - D_800ED668[i].vz;
                    if (t < 0) {
                        t = -t;
                    }
                    if (t < lim) {
                        lim = t;
                        if (t < 0x50) {
                            lim = 0x50;
                        }
                    }
                    if (D_800ED4BC[i] == 1) {
                        lim += 0xFA;
                    }
                }
                for (k = 1; k < n; k++) {
                    t = D_800EC258[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t >= 14) {
                        t = 0;
                    }
                    D_800EC258[i][k] = t;
                    c = t & 1;
                    w = t * 3;
                    sx = D_800C5A8C[k][w];
                    sy = D_800C5A8C[k][w + 1];
                    sz = D_800C5A8C[k][w + 2];
                    if (D_800ED4BC[i] == 1) {
                        sz = -sz + 0xFA;
                    }
                    if (dy != 0 && dz != 0) {
                        sy += dy * sz / dz;
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = sz;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED750[D_800EC322][c][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r = D_800C689C[k] * 1000 / (z + 1000);
                        p = &D_800ED750[D_800EC322][c][k];
                        px = p->x0;
                        py = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                        ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                        ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                        ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                        if (sz < 0) {
                            sz = -sz;
                        }
                        if (sz < lim) {
                            a = ((lim - sz) << 8) / lim;
                        } else {
                            a = 0;
                        }
                        g = a + (a << 8) + (a << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED750[D_800EC322][c][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED750[D_800EC322][c][k]);
                    }
                }
            } else {
                n = 10;
                lim = D_800C4B08;
                t = D_800EC248[i].vz - D_800ED668[i].vz;
                if (t < 0) {
                    t = -t;
                }
                if (t < lim) {
                    lim = t;
                    if (t < 0x50) {
                        lim = 0x50;
                    }
                }
                for (k = 0; k < n; k++) {
                    t = D_800ED350[i][k];
                    if (D_800EDAD0 == 0) {
                        t++;
                    }
                    if (t > n - 1) {
                        t = 0;
                    }
                    D_800ED350[i][k] = t;
                    if (D_800EDAD0 == 0) {
                        D_800EC738[i][k] += 0x50;
                    }
                    a = D_8005509C[D_800ED4C0[i][k] & 0xFFF].c * sc;
                    b = D_8005509C[D_800EC738[i][k] & 0xFFF].s * sc;
                    sx = (u32)(a * t) >> 12;
                    sy = (u32)(b * t) >> 13;
                    sz = D_800C4AF4[t];
                    if (D_800ED4BC[i] == 1) {
                        sz = -sz;
                    }
                    w = 0x100;
                    if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                        t = D_800EDAE8[i];
                        if (D_800EDAE8[i] == 0) {
                            t = D_800EDAF4[i];
                        }
                        d = lim - (lim - 0x50) * t / 16;
                        w = (d << 8) / lim;
                        sz = sz * d / lim;
                    }
                    c = -sz;
                    px = c + 0xFA;
                    if (D_800ED4BC[i] == 1) {
                        px = c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (sz < lim) {
                            sy -= dy * sz / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx;
                    D_800EB8F8[0].vy = sy;
                    D_800EB8F8[0].vz = px;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (sz < 0) {
                            sz = -sz;
                        }
                        r = ((D_800ED350[i][k] * (w * 20) >> 8) + 10);
                        r = r * 1000 / (z + 1000);
                        py = ((D_800ED350[i][k] * (w * 7) >> 8) + 0x14);
                        py = py * 1000 / (z + 1000);
                        p = &D_800ED010[D_800EC322][k];
                        sx = p->x0;
                        sy = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (sx - r) + ((sy + py) << 16);
                        ((u32 *)p)[4] = (sx - r) + ((sy - py) << 16);
                        ((u32 *)p)[6] = (sx + r) + ((sy + py) << 16);
                        ((u32 *)p)[8] = (sx + r) + ((sy - py) << 16);
                        if (sz >= lim) {
                            g = 0x2E000000;
                        } else {
                            a = (lim - sz) * 84 / lim;
                            g = (a << 1) + (a << 9) + (a << 16) + 0x2E000000;
                        }
                        ((u32 *)D_800EC6F0)[1] = g;
                        setaddr(&D_800ED010[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][k]);
                    }
                }
            }
            if (D_800EDAD0 == 0) {
                D_800ECA38++;
            }
            if (D_800ECA38 >= 5) {
                D_800ECA38 = 0;
            }
            for (k = 0; k < 10; k++) {
                if (D_800EDAD0 == 0) {
                    D_800ED598[i][k] += 0x14;
                }
                if (D_800ECF30[i] != 0) {
                    if (k < 5) {
                        za = -0x12C;
                        zb = -0x32;
                        r = 0x1E;
                        a = 0x32;
                    } else {
                        za = -0x96;
                        zb = 0x32;
                        r = 0x2B;
                        a = 0x28;
                    }
                } else {
                    if (k < 5) {
                        za = -0xC8;
                        zb = -0x21;
                        r = 0x14;
                        a = 0x21;
                    } else {
                        za = -0x64;
                        zb = 0x21;
                        r = 0x1C;
                        a = 0x1A;
                    }
                }
                if (D_800ED4BC[i] == 0) {
                    D_800EB8F8[0].vz = -za;
                    D_800EB8F8[1].vz = -zb;
                } else {
                    D_800EB8F8[0].vz = za + 0x12C;
                    D_800EB8F8[1].vz = zb + 0x12C;
                }
                b = D_800ED598[i][k] & 0xFFF;
                x = D_8005509C[b].c;
                y = D_8005509C[b].s;
                D_800EB8F8[0].vx = r * x >> 10;
                D_800EB8F8[1].vx = a * x >> 10;
                D_800EB8F8[0].vy = r * y >> 10;
                D_800EB8F8[1].vy = a * y >> 10;
                c = (D_800ED598[i][k] + 0x334) & 0xFFF;
                x = D_8005509C[c].c;
                y = D_8005509C[c].s;
                D_800EB8F8[3].vz = D_800EB8F8[1].vz;
                D_800EB8F8[2].vz = D_800EB8F8[0].vz;
                D_800EB8F8[2].vx = r * x >> 10;
                D_800EB8F8[3].vx = a * x >> 10;
                D_800EB8F8[2].vy = r * y >> 10;
                D_800EB8F8[3].vy = a * y >> 10;
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                t = D_800ECA38 + D_800ED480[i][k];
                while (t >= 5) {
                    t -= 5;
                }
                gte_stsxy3_ft4(&D_800ECF98[D_800EC322][t][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECF98[D_800EC322][t][k].x3);
                    setaddr(&D_800ECF98[D_800EC322][t][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECF98[D_800EC322][t][k]);
                }
            }
            lim = 0x7D0;
            if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                t = D_800EDAE8[i];
                if (D_800EDAE8[i] == 0) {
                    t = D_800EDAF4[i];
                }
                lim -= (lim - 0x50) * t / 16;
            }
            t = D_800EC248[i].vz - D_800ED668[i].vz;
            if (t < 0) {
                t = -t;
            }
            if (t < lim) {
                lim = t;
                if (t < 0x50) {
                    lim = 0x50;
                }
            }
            for (k = 10; k < 14; k++) {
                if (D_800ECF30[i] != 0) {
                    q = &tblA.v[(s16)(k - 10) * 6];
                    q0 = q[0];
                    q1 = q[1];
                    q2 = q[2];
                    q3 = q[3];
                    za = q[4];
                    zb = q[5];
                } else {
                    q = &tblB.v[(s16)(k - 10) * 6];
                    q0 = q[0];
                    q1 = q[1];
                    q2 = q[2];
                    q3 = q[3];
                    za = q[4];
                    zb = q[5];
                }
                b = lim * zb >> 10;
                zb = -b;
                if (D_800ED4BC[i] != 0) {
                    za = -za + 0x12C;
                    zb = b + 0x12C;
                }
                if (dy != 0 && dz != 0) {
                    a = dy * za / dz;
                    b = dy * zb / dz;
                    q0 += a;
                    q1 += a;
                    q2 += b;
                    q3 += b;
                }
                D_800EB8F8[0].vx = 0;
                D_800EB8F8[0].vy = q0;
                D_800EB8F8[0].vz = za;
                D_800EB8F8[1].vx = 0;
                D_800EB8F8[1].vy = q1;
                D_800EB8F8[1].vz = za;
                D_800EB8F8[2].vx = 0;
                D_800EB8F8[2].vy = q2;
                D_800EB8F8[2].vz = zb;
                D_800EB8F8[3].vx = 0;
                D_800EB8F8[3].vy = q3;
                D_800EB8F8[3].vz = zb;
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                t = D_800ECA38 + D_800ED480[i][k];
                while (t >= 5) {
                    t -= 5;
                }
                gte_stsxy3_ft4(&D_800ECF98[D_800EC322][t][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECF98[D_800EC322][t][k].x3);
                    setaddr(&D_800ECF98[D_800EC322][t][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECF98[D_800EC322][t][k]);
                }
            }
        }
    }
    /* END E5 BODY */
    /* BEGIN E6 BODY */
    /* Effect 6: 0x800A7468-0x800A7C0C */
    if (D_800ED6A0[6][i] != 0) {
        e6f = D_800ED6A0[6][i];
        if (D_800EC1F8[i] >= 12) {
            a = e6f & 0xFF;
            if (a == 1) {
                if (D_800EB878[15][i] == 0 && D_800ED6A0[15][i] == 0) {
                    D_800ED6A0[15][i] = (e6f & 0xF00) + 1;
                } else if (D_800EB878[15][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            } else if (a == 2) {
                if (D_800EB878[15][i] == 0 && D_800ED6A0[15][i] == 0) {
                    D_800ED6A0[15][i] = (e6f & 0xF00) + 2;
                } else if (D_800EB878[15][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            } else if (a == 3) {
                if (D_800EB878[16][i] == 0 && D_800ED6A0[16][i] == 0) {
                    D_800ED6A0[16][i] = (e6f & 0xF00) + 1;
                } else if (D_800EB878[16][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            } else if (a == 4) {
                if (D_800EB878[16][i] == 0 && D_800ED6A0[16][i] == 0) {
                    D_800ED6A0[16][i] = (e6f & 0xF00) + 2;
                } else if (D_800EB878[16][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            } else if (a == 5) {
                if (D_800EB878[17][i] == 0 && D_800ED6A0[17][i] == 0) {
                    D_800ED6A0[17][i] = (e6f & 0xF00) + 1;
                } else if (D_800EB878[17][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            } else if (a == 6) {
                if (D_800EB878[17][i] == 0 && D_800ED6A0[17][i] == 0) {
                    D_800ED6A0[17][i] = (e6f & 0xF00) + 2;
                } else if (D_800EB878[17][i] == 1) {
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            }
        }
        if (D_800EC1F8[i] < 24) {
            obj = &((E6Obj *)&D_800EEE50)[i].d;
            a = D_800ED6A0[6][i] & 0xFF;
            if (a == 1 || a == 3 || a == 5) {
                e6x = D_8008C8A0[i].x;
                e6y = D_8008C8A0[i].y;
                e6z = D_8008C8A0[i].z;
            } else {
                e6x = -D_8008C8A0[other].x;
                e6y = D_8008C8A0[other].y;
                e6z = depth - D_8008C8A0[other].z - 0xB4;
            }
            func_80017E1C(obj, e6x, e6y, e6z);
            b = D_800EC1F8[i];
            D_800ED718 = 6;
            for (k = 0; k < D_800ED718; k++) {
                e6v = D_800C4CA0[k][b];
                if (e6v != 0xFF) {
                    D_800EB8F8[0].vx = D_800C4C88[k >> 1];
                    D_800EB8F8[0].vy = D_800C4C88[(k >> 1) + 1];
                    D_800EB8F8[0].vz = 0x8C - k * 20;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800EC808[D_800EC322][e6v][k]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    w = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r = D_800C4DD0[k] * 1000 / (w + 0x3E8);
                        e6f = D_800ED6A0[6][i];
                        if ((e6f & 0xF00) == 0x200) {
                            r <<= 1;
                        }
                        e6c = D_800C4D38[k][b];
                        a = 0x3C5C;
                        c = e6f & 0xFF;
                        if (c >= 3) {
                            if (c < 5) {
                                a = 0x3C9F;
                            } else {
                                a = 0x3CDF;
                            }
                        }
                        D_800EC808[D_800EC322][e6v][k].clut = a;
                        p = &D_800EC808[D_800EC322][e6v][k];
                        px = p->x0;
                        py = p->y0;
                        D_800EC6F0 = p;
                        ((u32 *)p)[2] = (px - r) + ((py + r) << 16);
                        ((u32 *)p)[4] = (px - r) + ((py - r) << 16);
                        ((u32 *)p)[6] = (px + r) + ((py + r) << 16);
                        ((u32 *)p)[8] = (px + r) + ((py - r) << 16);
                        D_800EC808[D_800EC322][e6v][k].r0 = e6c;
                        D_800EC808[D_800EC322][e6v][k].g0 = e6c;
                        D_800EC808[D_800EC322][e6v][k].b0 = e6c;
                        setaddr(&D_800EC808[D_800EC322][e6v][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC808[D_800EC322][e6v][k]);
                    }
                }
            }
            if (D_800EDAD0 == 0) {
                D_800EC1F8[i]++;
            }
        }
    }
e6_end:
    /* END E6 BODY */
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
/* BEGIN E10 BODY */
    /* Effect 10: 0x800A8A1C-0x800A9F08 */
    if (D_800ED6A0[10][i] != 0) {
        if (i == 0) {
            obj = &D_800EEE50;
        } else {
            obj = &D_800EEF90;
        }
        func_80017E1C(obj, 0, 0, 0);
        D_800ECBD6 = 4;
        if (D_800ED3B0[i] != 0) {
            D_800ECBD6 = 5;
        }
        D_800ECBD0 = 0xC;
        if (D_800ED6A0[10][i] == 1) {
            if (D_800ECB48[i] == 0) {
                D_800EC6EC[i] = (D_8008D6B0[i].vx - (s16)D_8008C8A0[other].x) * 800 /
                                (depth - (s16)D_8008C8A0[other].z);
            }
            if (D_800ECB48[i] < 8) {
                ty = D_8008C8A0[other].y;
                tx = -D_8008C8A0[other].x - D_800EC6EC[i];
                tz = depth - D_8008C8A0[other].z + 0x320;
                D_800EC6E0[i] = tx;
                D_800EC6E4[i] = ty;
                D_800EC6E8[i] = tz;
            } else {
                tx = D_800EC6E0[i];
                ty = D_800EC6E4[i];
                tz = D_800EC6E8[i];
            }
            w = 0x100;
        } else {
            if (D_800ECB48[i] == 0) {
                D_800EC6EC[i] = (D_8008D6B0[i].vx - (s16)D_8008C8A0[other].x) * 800 /
                                (depth - (s16)D_8008C8A0[other].z);
            }
            ty = D_8008C8A0[other].y;
            tx = -D_8008C8A0[other].x - D_800EC6EC[i];
            tz = depth - D_8008C8A0[other].z + 0x320;
            w = 0x100 - D_800ECB48[i] * 52;
            if (w < 0) {
                w = 0;
            }
        }
        if (D_800ECB48[i] == 0) {
            D_800EC6D0[i].vx = D_8008D6B0[i].vx;
            D_800EC6D0[i].vy = D_8008D6B0[i].vy;
            D_800EC6D0[i].vz = D_8008D6B0[i].vz;
            D_800ED680[i].vx = D_800EC6D0[i].vx;
            D_800ED680[i].vy = D_800EC6D0[i].vy;
            D_800ED680[i].vz = D_800EC6D0[i].vz;
            D_800EC1E0[i] = tz - D_800EC6D0[i].vz;
        } else {
            n = D_800ECBD0 - D_800ECB48[i];
            if (n != 0) {
                if (D_800EDAD0 == 0) {
                    a = (tx - D_800EC6D0[i].vx) / n;
                    b = (ty - D_800EC6D0[i].vy) / n;
                    c = (tz - D_800EC6D0[i].vz) / n;
                    D_800EC6D0[i].vx += a;
                    D_800EC6D0[i].vy += b;
                    D_800EC6D0[i].vz += c;
                }
            } else {
                D_800EC6D0[i].vx = tx;
                D_800EC6D0[i].vy = ty;
                D_800EC6D0[i].vz = tz;
            }
        }
        if (D_800ECF30[i] == 0) {
            for (k = 0; k < D_800ECBD6; k++) {
                if (D_800ECB48[i] == 0) {
                    z = D_800EC6D0[i].vz;
                } else if (D_800ED3B0[i] == 0) {
                    z = D_800EC6D0[i].vz - k * (D_800ECB48[i] * 20 + 100);
                } else {
                    z = D_800EC6D0[i].vz - k * (D_800ECB48[i] * 40 + 100);
                }
                if (z < D_800ED680[i].vz) {
                    z = D_800ED680[i].vz;
                }
                r = z - D_800ED680[i].vz;
                c = (tx - D_800ED680[i].vx) * r / D_800EC1E0[i];
                px = (r << 8) / D_800EC1E0[i];
                g = (ty - D_800ED680[i].vy) * r / D_800EC1E0[i];
                px += 0xC8;
                y = (tx - D_800ED680[i].vx) * (r + px) / D_800EC1E0[i];
                qx = D_800ED680[i].vx + c;
                qy = D_800ED680[i].vy + g;
                qx1 = D_800ED680[i].vx + y;
                py = px;
                if (D_800ED3B0[i] != 0) {
                    py = px * 2;
                }
                if (k == 4) {
                    D_800EB8F8[0].vx = u268 - 0x12C;
                    D_800EB8F8[0].vy = u250;
                    D_800EB8F8[0].vz = u248;
                    D_800EB8F8[1].vx = u260 - 0x12C;
                    D_800EB8F8[1].vy = u258;
                    D_800EB8F8[1].vz = u240;
                    D_800EB8F8[2].vx = u268 + 0x12C;
                    D_800EB8F8[2].vy = u250;
                    D_800EB8F8[2].vz = u248;
                    D_800EB8F8[3].vx = u260 + 0x12C;
                    D_800EB8F8[3].vy = u258;
                    D_800EB8F8[3].vz = u240;
                } else {
                    D_800EB8F8[0].vx = qx1;
                    D_800EB8F8[0].vy = qy + px;
                    D_800EB8F8[0].vz = z + py;
                    D_800EB8F8[1].vx = qx;
                    D_800EB8F8[1].vy = qy + px;
                    D_800EB8F8[1].vz = z;
                    D_800EB8F8[2].vx = qx1;
                    D_800EB8F8[2].vy = qy - px;
                    D_800EB8F8[2].vz = z + py;
                    D_800EB8F8[3].vx = qx;
                    D_800EB8F8[3].vy = qy - px;
                    D_800EB8F8[3].vz = z;
                }
                if (k == 0) {
                    u268 = qx1;
                    u248 = z + py;
                    u238 = z;
                    u250 = qy;
                } else if (k == 3) {
                    u260 = qx;
                    u240 = z;
                    u258 = qy;
                }
                if (D_800ED3B0[i] != 0 && k == 1) {
                    z += py;
                    u238 = z;
                }
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ED588[D_800EC322][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ED588[D_800EC322][k].x3);
                    if (k == 0 || k == 4) {
                        a = 0xB2;
                    } else {
                        a = (D_800ECBD6 - k) * 5 + 0xA;
                    }
                    a = a * w >> 8;
                    a = a + (a << 8) + (a << 16) + 0x2E000000;
                    p = &D_800ED588[D_800EC322][k];
                    ((u32 *)p)[1] = a;
                    D_800EC6F0 = p;
                    if (D_800ED3B0[i] != 0) {
                        D_800ED588[D_800EC322][k].clut = D_800C696C[D_800ECB48[i] & 3];
                    } else {
                        D_800ED588[D_800EC322][k].clut = 0x3D1F;
                    }
                    setaddr(&D_800ED588[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED588[D_800EC322][k]);
                }
            }
        } else {
            for (k = 0; k < D_800ECBD6; k++) {
                if (D_800ECB48[i] == 0) {
                    z = D_800EC6D0[i].vz;
                } else {
                    z = D_800EC6D0[i].vz - k * (D_800ECB48[i] * 20 + 100);
                }
                if (z < D_800ED680[i].vz) {
                    z = D_800ED680[i].vz;
                }
                r = z - D_800ED680[i].vz;
                c = (tx - D_800ED680[i].vx) * r / D_800EC1E0[i];
                px = (r << 8) / D_800EC1E0[i];
                g = (ty - D_800ED680[i].vy) * r / D_800EC1E0[i];
                px += 0xC8;
                py = px * 2;
                y = (tx - D_800ED680[i].vx) * (r + py) / D_800EC1E0[i];
                qx = D_800ED680[i].vx + c;
                qy = D_800ED680[i].vy + g;
                qx1 = D_800ED680[i].vx + y;
                if (k == 4) {
                    D_800EB8F8[0].vx = u268 - 0x12C;
                    D_800EB8F8[0].vy = u250;
                    D_800EB8F8[0].vz = u248;
                    D_800EB8F8[1].vx = u260 - 0x12C;
                    D_800EB8F8[1].vy = u258;
                    D_800EB8F8[1].vz = u240;
                    D_800EB8F8[2].vx = u268 + 0x12C;
                    D_800EB8F8[2].vy = u250;
                    D_800EB8F8[2].vz = u248;
                    D_800EB8F8[3].vx = u260 + 0x12C;
                    D_800EB8F8[3].vy = u258;
                    D_800EB8F8[3].vz = u240;
                } else {
                    D_800EB8F8[0].vx = qx1;
                    D_800EB8F8[0].vy = qy + px;
                    D_800EB8F8[0].vz = z + py;
                    D_800EB8F8[1].vx = qx;
                    D_800EB8F8[1].vy = qy + px;
                    D_800EB8F8[1].vz = z;
                    D_800EB8F8[2].vx = qx1;
                    D_800EB8F8[2].vy = qy - px;
                    D_800EB8F8[2].vz = z + py;
                    D_800EB8F8[3].vx = qx;
                    D_800EB8F8[3].vy = qy - px;
                    D_800EB8F8[3].vz = z;
                }
                if (k == 0) {
                    u268 = qx1;
                    u248 = z + py;
                    u238 = z;
                    u250 = qy;
                } else if (k == 3) {
                    u260 = qx;
                    u240 = z;
                    u258 = qy;
                }
                if (D_800ED3B0[i] != 0 && k == 1) {
                    z += py;
                    u238 = z;
                }
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ED690[D_800EC322][k]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ED690[D_800EC322][k].x3);
                    if (k == 0 || k == 4) {
                        a = 0xB2;
                    } else {
                        a = (D_800ECBD6 - k) * 5 + 0xA;
                    }
                    a = a * w >> 8;
                    a = a + (a << 8) + (a << 16) + 0x2E000000;
                    p = &D_800ED690[D_800EC322][k];
                    ((u32 *)p)[1] = a;
                    D_800EC6F0 = p;
                    if (D_800ED3B0[i] != 0) {
                        D_800ED690[D_800EC322][k].clut = D_800C6974[D_800ECB48[i] & 3];
                    } else {
                        D_800ED690[D_800EC322][k].clut = 0x3D5F;
                    }
                    setaddr(&D_800ED690[D_800EC322][k], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED690[D_800EC322][k]);
                }
            }
        }
        t = 1;
        r = D_800ECB48[i];
        n = D_800C5098[r][0];
        for (k = 0; k < n; k++) {
            D_800EB8F8[0].vy = D_800C5098[r][t++] + u250 - 0x50;
            if (D_800ED6A0[10][i] == 1) {
                D_800EB8F8[0].vz = D_800C5098[r][t++] + u238;
            } else {
                D_800EB8F8[0].vz = u238 + (D_800C5098[r][t++] * 3 >> 2);
            }
            D_800EB8F8[1].vy = D_800EB8F8[0].vy + 0x28;
            D_800EB8F8[2].vy = D_800EB8F8[0].vy + 0xA0;
            D_800EB8F8[3].vy = D_800EB8F8[0].vy + 0x78;
            D_800EB8F8[2].vz = D_800EB8F8[0].vz;
            D_800EB8F8[1].vz = D_800EB8F8[0].vz - 0xA0;
            D_800EB8F8[3].vz = D_800EB8F8[0].vz - 0xA0;
            D_800EB8F8[0].vx = D_800ED680[i].vx + (tx - D_800ED680[i].vx) *
                               (D_800EB8F8[0].vz - D_800ED680[i].vz) / D_800EC1E0[i];
            D_800EB8F8[1].vx = D_800ED680[i].vx + (tx - D_800ED680[i].vx) *
                               (D_800EB8F8[1].vz - D_800ED680[i].vz) / D_800EC1E0[i];
            D_800EB8F8[2].vx = D_800EB8F8[0].vx;
            D_800EB8F8[3].vx = D_800EB8F8[1].vx;
            gte_ldv3c(&D_800EB8F8[0]);
            a = (u8)D_800C5098[r][t++];
            a = a * w >> 8;
            if (D_800ED3B0[i] != 0) {
                if ((r & 3) == 1 || (r & 3) == 3) {
                    a = a + (a << 8) + 0x2E000000;
                } else if ((r & 3) == 2) {
                    a = (a << 8) + 0x2E000000;
                } else {
                    a = (a << 16) + 0x2E000000;
                }
            } else {
                a = a + (a << 8) + (a << 16) + 0x2E000000;
            }
            gte_rtpt();
            gte_stsxy3_ft4(&D_800ECB90[D_800EC322][k & 3][k >> 2]);
            gte_ldv0(&D_800EB8F8[3]);
            gte_rtpt();
            gte_stsxy0(&D_800ECB90[D_800EC322][k & 3][k >> 2].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                p = &D_800ECB90[D_800EC322][k & 3][k >> 2];
                ((u32 *)p)[1] = a;
                setaddr(&D_800ECB90[D_800EC322][k & 3][k >> 2], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                D_800EC6F0 = p;
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECB90[D_800EC322][k & 3][k >> 2]);
            }
        }
        if (D_800EDAD0 == 0) {
            D_800ECB48[i]++;
        }
        if (D_800ECB48[i] > D_800ECBD0) {
            D_800ECB48[i] = 0;
            D_800ED6A0[10][i] = 0;
            D_800EB878[10][i] = 1;
        }
    }
/* END E10 BODY */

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

    /* BEGIN E14 BODY */
    if (D_800ED6A0[14][i] != 0) {
        e14idx = D_800972FC + i * 2;
        if (D_800ED6A0[14][i] == 1) {
            D_800C9230[i] = 0;
            D_800ED6A0[14][i] = 2;
        }
        n = D_800C9230[i] - 8;
        if (n > 0) {
            for (k = 0; k < 2; k++) {
                e14len = 0x28;
                if (k == 0) {
                    e14c = ((0x28 - n) << 7) / e14len;
                    D_800ED028.vy = n * 20 + 0xCC;
                    sc = (n << 12) / e14len;
                } else {
                    e14c = (0x28 - n) * 300 / e14len;
                    if (e14c >= 0x100) {
                        e14c = 0xFF;
                    }
                    D_800ED028.vy = n * 10;
                    sc = n * 0xB00 / e14len;
                }
                D_800ED028.vz = 0;
                D_800ED028.vx = 0;
                func_80034DD0(&D_800ED028, &rot);
                D_8008C880.vx = D_8008C880.vy = D_8008C880.vz = sc;
                func_80034460(&rot, &D_8008C880);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = D_8008D6A0[i].vx;
                obj->coord2->coord.t[1] = D_8008D6A0[i].vy;
                obj->coord2->coord.t[2] = D_8008D6A0[i].vz;
                func_800385E0(obj->coord2, &ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                for (e14j = 0; e14j < 0x1F; e14j += 3) {
                    gte_ldv3c(&D_800C9660[e14j]);
                    gte_rtpt();
                    gte_stsxy3c(&ring[e14j]);
                    gte_stsz3c(&ringxy[e14j]);
                }
                e14col = 0x2E000000 | (e14c << 16) | (e14c << 8) | e14c;
                for (e14j = 0; e14j < 8; e14j++) {
                    for (e14m = 0; e14m < 3; e14m++) {
                        p = &D_800C9650[e14idx][e14j * 3 + e14m];
                        p->x0 = ring[e14j * 4 + e14m + 1].vx;
                        p->y0 = ring[e14j * 4 + e14m + 1].vy;
                        p->x2 = ring[e14j * 4 + e14m + 2].vx;
                        p->y2 = ring[e14j * 4 + e14m + 2].vy;
                        e14z = ringxy[e14j * 4 + e14m + 1] + ringxy[e14j * 4 + e14m + 2];
                        if (e14j == 7) {
                            p->x1 = ring[e14m + 1].vx;
                            p->y1 = ring[e14m + 1].vy;
                            p->x3 = ring[e14m + 2].vx;
                            p->y3 = ring[e14m + 2].vy;
                            e14z += ringxy[e14m + 1] + ringxy[e14m + 2];
                        } else {
                            p->x1 = ring[e14j * 4 + e14m + 5].vx;
                            p->y1 = ring[e14j * 4 + e14m + 5].vy;
                            p->x3 = ring[e14j * 4 + e14m + 6].vx;
                            p->y3 = ring[e14j * 4 + e14m + 6].vy;
                            e14z += ringxy[e14j * 4 + e14m + 5] + ringxy[e14j * 4 + e14m + 6];
                        }
                        ((u32 *)p)[1] = e14col;
                        otz = e14z >> 8;
                        if ((u32)otz < 0x400) {
                            func_80035440(p, &D_8005AC80[D_800972FC], otz);
                        }
                    }
                }
                e14col = 0x26000000 | (e14c << 16) | (e14c << 8) | e14c;
                for (e14j = 0; e14j < 8; e14j++) {
                    e14p3 = &D_800C9640[e14idx][e14j];
                    e14p3->x0 = ring[0].vx;
                    e14p3->y0 = ring[0].vy;
                    e14p3->x1 = ring[e14j * 4 + 1].vx;
                    e14p3->y1 = ring[e14j * 4 + 1].vy;
                    e14z = ringxy[0] + ringxy[e14j * 4 + 1];
                    if (e14j == 7) {
                        e14p3->x2 = ring[1].vx;
                        e14p3->y2 = ring[1].vy;
                        e14z += ringxy[1];
                    } else {
                        e14p3->x2 = ring[e14j * 4 + 5].vx;
                        e14p3->y2 = ring[e14j * 4 + 5].vy;
                        e14z += ringxy[e14j * 4 + 5];
                    }
                    ((u32 *)e14p3)[1] = e14col;
                    otz = (e14z >> 6) / 3;
                    if ((u32)otz < 0x400) {
                        func_80035440(e14p3, &D_8005AC80[D_800972FC], otz);
                    }
                }
            }
        }
        a = D_800C9230[i];
        if (a > 0) {
            e14len = 0x30;
            sc = (a << 12) / e14len;
            e14c2 = (0x30 - a) * 100 / 0x30;
            D_800ED028.vx = 0;
            D_800ED028.vy = a << 6;
            D_800ED028.vz = 0;
            func_80034DD0(&D_800ED028, &rot);
            D_8008C880.vx = D_8008C880.vy = D_8008C880.vz = sc;
            func_80034460(&rot, &D_8008C880);
            obj->coord2->coord = rot;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = D_8008D6A0[i].vx;
            obj->coord2->coord.t[1] = D_8008D6A0[i].vy;
            obj->coord2->coord.t[2] = D_8008D6A0[i].vz;
            func_800385E0(obj->coord2, &ls);
            func_800388A0(obj->coord2, &ls);
            func_8003682C(&ls);
            e14col = 0x2E000000 | (e14c2 << 16) | (e14c2 << 8) | e14c2;
            func_800B06F4(D_800C9770, D_800C9650[e14idx] + 24, e14col);
        }
        if (D_800EDAD0 == 0) {
            D_800C9230[i]++;
        }
        if (D_800C9230[i] >= 0x30) {
            D_800ED6A0[14][i] = 0;
            D_800EB878[14][i] = 1;
        }
    }
    /* END E14 BODY */
/* BEGIN E15 BODY */
    /* One frame: each of the 30 parts is a textured quad around one
     * projected point. x, y: offset from the point; a: half width at the
     * top; b: half width at the bottom; c: half height; w: brightness. */
    if (D_800ED6A0[15][i] != 0) {
        buf = D_800972FC + i * 2;
        if (D_800ED6A0[15][i] > 0) {
            D_800C9234[i] = 0;
            D_800C9238[i] = i ^ ((D_800ED6A0[15][i] & 0xF) - 1);
            D_800C923C[i] = (D_800ED6A0[15][i] >> 8) + 4;
            D_800ED6A0[15][i] = -1;
        }
        rot = D_800C4770;
        mdl = &((E15Model *)&D_800EEE50)[D_800C9238[i]].obj;
        mdl->coord2->coord = rot;
        mdl->coord2->flg = 0;
        mdl->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C9238[i]].x;
        mdl->coord2->coord.t[1] = (s16)D_8008C8A0[D_800C9238[i]].y;
        mdl->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C9238[i]].z;
        func_800385E0(mdl->coord2, &ls);
        func_800388A0(mdl->coord2, &ls);
        func_8003682C(&ls);
        for (k = 0; k < 30; k++) {
            t = D_800C9234[i] - D_800C697C[k].start;
            if (t >= 0 && t < D_800C697C[k].end) {
                p = &D_800C97F0[buf][k];
                do {
                    if (t < D_800C697C[k].fade) {
                        w = 0x80;
                        break;
                    }
                    sc = ((D_800C697C[k].end - t) << 7) / (D_800C697C[k].end - D_800C697C[k].fade);
                    w = sc;
                } while (0);
                v15b.vx = 0;
                v15b.vy = (s8)D_800C697C[k].rise * t;
                v15b.vz = 0;
                gte_ldv0(&v15b);
                gte_rtps();
                gte_stsxy(&v15a);
                gte_stsz(&otz);
                g = otz >> 6;
                if (g >= 11) {
                    g -= 10;
                }
                r = (t + D_800C697C[k].phase) % 8;
                *(u16 *)&p->u0 = D_800C47F8[r][0];
                *(u16 *)&p->u1 = D_800C47F8[r][1];
                *(u16 *)&p->u2 = D_800C47F8[r][2];
                *(u16 *)&p->u3 = D_800C47F8[r][3];
                x = D_800C697C[k].ox * D_800C923C[i] * 125 / (e15d = otz / 4 + 500);
                y = D_800C697C[k].oy * D_800C923C[i] * 125 / e15d;
                a = D_800C697C[k].wtop * D_800C923C[i] * 125 / e15d;
                b = D_800C697C[k].wbot * D_800C923C[i] * 125 / e15d;
                c = D_800C697C[k].h * D_800C923C[i] * 125 / e15d;
                p->x0 = v15a.vx + x - a;
                p->y0 = v15a.vy + y - c;
                p->x1 = v15a.vx + x + a;
                p->y1 = v15a.vy + y - c;
                p->x2 = v15a.vx + x - b;
                p->y2 = v15a.vy + y + c;
                p->x3 = v15a.vx + x + b;
                p->y3 = v15a.vy + y + c;
                ((u32 *)p)[1] = w | (w << 8) | (w << 16) | 0x2E000000;
                if ((u32)g < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g], p);
                }
            }
        }
        if (D_800EDAD0 == 0) {
            D_800C9234[i]++;
        }
        if (D_800C9234[i] >= 0x18) {
            D_800ED6A0[15][i] = 0;
            D_800EB878[15][i] = 1;
        }
    }
/* END E15 BODY */
/* BEGIN E16 BODY */
    /* One frame: each of the 20 parts is a textured quad that stands on one
     * projected point. a: half width; c: height; w: brightness. A part that
     * goes below the ground stays at y = 0, moves in z and turns its UVs. */
    if (D_800ED6A0[16][i] != 0) {
        buf = D_800972FC + i * 2;
        if (D_800ED6A0[16][i] > 0) {
            D_800C9240[i] = 0;
            D_800C9244[i] = i ^ ((D_800ED6A0[16][i] & 0xF) - 1);
            D_800C9248[i] = (D_800ED6A0[16][i] >> 8) + 4;
            D_800ED6A0[16][i] = -1;
        }
        for (k = 0; k < 20; k++) {
            t = D_800C9240[i] - D_800C6AE4[k].start;
            if (t >= 0 && t < D_800C6AE4[k].end) {
                p = &D_800C97F0[buf][k];
                w = 0x80;
                if (t >= D_800C6AE4[k].fade) {
                    w = ((D_800C6AE4[k].end - t) << 7) / (D_800C6AE4[k].end - D_800C6AE4[k].fade);
                }
                D_800ED028.vx = 0;
                D_800ED028.vz = 0;
                D_800ED028.vy = D_800C6AE4[k].ang;
                func_80034DD0(&D_800ED028, &rot);
                y = (s16)D_8008C8A0[D_800C9244[i]].y + D_800C6AE4[k].oy * D_800C9248[i] / 4
                    - D_800C6AE4[k].rise * D_800C9248[i] * t / 4;
                if (y < 0) {
                    D_800C9250.vz = D_800C6AE4[k].oz - y / 2;
                    y = 0;
                    r = (t * 7 + D_800C6AE4[k].phase) % 8;
                    *(u16 *)&p->u0 = D_800C47B8[r][0];
                    *(u16 *)&p->u1 = D_800C47B8[r][1];
                    *(u16 *)&p->u2 = D_800C47B8[r][2];
                    *(u16 *)&p->u3 = D_800C47B8[r][3];
                } else {
                    D_800C9250.vz = D_800C6AE4[k].oz;
                    r = (t + D_800C6AE4[k].phase) % 8;
                    *(u16 *)&p->u0 = D_800C47B8[r][2];
                    *(u16 *)&p->u1 = D_800C47B8[r][3];
                    *(u16 *)&p->u2 = D_800C47B8[r][0];
                    *(u16 *)&p->u3 = D_800C47B8[r][1];
                }
                D_800C9250.vx = 0;
                D_800C9250.vy = 0;
                mdl = &((E15Model *)&D_800EEE50)[D_800C9244[i]].obj;
                mdl->coord2->coord = rot;
                mdl->coord2->flg = 0;
                mdl->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C9244[i]].x;
                mdl->coord2->coord.t[1] = y;
                mdl->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C9244[i]].z;
                func_800385E0(mdl->coord2, &ls);
                func_800388A0(mdl->coord2, &ls);
                func_8003682C(&ls);
                gte_ldv0(&D_800C9250);
                gte_rtps();
                gte_stsxy(&v16);
                gte_stsz(&otz);
                g = otz >> 6;
                if (g >= 11) {
                    g -= 10;
                }
                a = D_800C6AE4[k].w * D_800C9248[i] * 125;
                e15d = otz / 4 + 500;
                c = D_800C9248[i] * 2;
                c = D_800C6AE4[k].h * c * 125;
                a /= e15d;
                c /= e15d;
                p->x0 = v16.vx - a;
                p->y0 = v16.vy - c;
                p->x1 = v16.vx + a;
                p->y1 = v16.vy - c;
                p->x2 = v16.vx - a;
                p->y2 = v16.vy;
                p->x3 = v16.vx + a;
                p->y3 = v16.vy;
                f = w;
                ((u32 *)p)[1] = (f << 16) | ((f << 8) | 0x2E000000) | f;
                if ((u32)g < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g], p);
                }
            }
        }
        if (D_800EDAD0 == 0) {
            D_800C9240[i]++;
        }
        if (D_800C9240[i] >= 0x18) {
            D_800ED6A0[16][i] = 0;
            D_800EB878[16][i] = 1;
        }
    }
/* END E16 BODY */
/* BEGIN E17 BODY */
    /* Up to 8 parts run at a time. D_800C9270 holds the part index of each
     * slot, or -1. A part starts when the timer is at its start value. */
    if (D_800ED6A0[17][i] != 0) {
        buf = D_800972FC + i * 2;
        if (D_800ED6A0[17][i] > 0) {
            D_800C9258[i] = 0;
            D_800C925C[i] = i ^ ((D_800ED6A0[17][i] & 0xF) - 1);
            D_800C9260[i] = (D_800ED6A0[17][i] >> 8) + 4;
            D_800ED6A0[17][i] = -1;
            for (n = 0; n < 8; n++) {
                D_800C9270[i][n] = -1;
            }
        }
        for (k = 0; k < 8; k++) {
            if (D_800C9270[i][k] != -1) {
                if ((s16)(D_800C9258[i] - D_800C6BFC[D_800C9270[i][k]].start) >= D_800C6BFC[D_800C9270[i][k]].end) {
                    D_800C9270[i][k] = -1;
                }
            }
        }
        if (D_800C6D1C[i] != D_800C9258[i]) {
            for (k = 0; k < 24; k++) {
                if (D_800C9258[i] == D_800C6BFC[k].start) {
                    for (n = 0; n < 8; n++) {
                        if (D_800C9270[i][n] == -1) {
                            D_800C9270[i][n] = k;
                            break;
                        }
                    }
                }
            }
        }
        rot = D_800C4770;
        mdl = &((E15Model *)&D_800EEE50)[D_800C925C[i]].obj;
        mdl->coord2->coord = rot;
        mdl->coord2->flg = 0;
        mdl->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C925C[i]].x;
        mdl->coord2->coord.t[1] = (s16)D_8008C8A0[D_800C925C[i]].y;
        mdl->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C925C[i]].z;
        func_800385E0(mdl->coord2, &ls);
        func_800388A0(mdl->coord2, &ls);
        func_8003682C(&ls);
        gte_ldv0(&D_800C6D20);
        gte_rtps();
        gte_stsxy(&v17);
        gte_stsz(&otz);
        g = otz >> 6;
        if (g >= 11) {
            g -= 10;
        }
        for (k = 0; k < 8; k++) {
            if (D_800C9270[i][k] != -1) {
                e = &D_800C6BFC[D_800C9270[i][k]];
                t = D_800C9258[i] - e->start;
                w = (e->end - t) * 80 / e->end;
                x = e->ox * D_800C9260[i] * 125 / (e15d = otz / 4 + 500);
                a = e->w * D_800C9260[i] * 125 / e15d;
                y = e->oy * D_800C9260[i] * 125 / e15d;
                c = e->h * D_800C9260[i] * 125 / e15d;
                p = &D_800C97F0[buf][k];
                p->x0 = v17.vx + x - a;
                p->y0 = v17.vy + y - c;
                p->x1 = v17.vx + x + a;
                p->y1 = v17.vy + y - c;
                p->x2 = v17.vx + x - a;
                p->y2 = v17.vy + y + c;
                p->x3 = v17.vx + x + a;
                p->y3 = v17.vy + y + c;
                r = (t + e->phase) % 5;
                if (e->flip != 0) {
                    *(u16 *)&p->u0 = D_800C4790[r][1];
                    *(u16 *)&p->u1 = D_800C4790[r][3];
                    *(u16 *)&p->u2 = D_800C4790[r][0];
                    *(u16 *)&p->u3 = D_800C4790[r][2];
                } else {
                    *(u16 *)&p->u0 = D_800C4790[r][3];
                    *(u16 *)&p->u1 = D_800C4790[r][1];
                    *(u16 *)&p->u2 = D_800C4790[r][2];
                    *(u16 *)&p->u3 = D_800C4790[r][0];
                }
                b = w;
                x = b << 16;
                x |= (b << 8) | 0x2E000000;
                x |= b;
                ((u32 *)p)[1] = x;
                if ((u32)g < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g], p);
                }
            }
        }
        D_800C6D1C[i] = D_800C9258[i];
        if (D_800EDAD0 == 0) {
            D_800C9258[i]++;
        }
        if (D_800C9258[i] >= 0x18) {
            D_800C6D1C[i] = -1;
            D_800ED6A0[17][i] = 0;
            D_800EB878[17][i] = 1;
        }
    }
/* END E17 BODY */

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
