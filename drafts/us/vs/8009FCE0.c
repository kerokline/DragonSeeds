/* MERGE draft with split locals (round 14, lane v0): one name for each retail register web. See drafts/notes/r14-v0.md. */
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
    u32 w[14];
} PrimWords;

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

    s16 n_Xa;
    s16 K;
    s16 T;
    s16 Z;
    s16 LIM;
    s16 LM2;
    s16 SZ;
    s16 N;
    s16 SY;
    s32 A;
    s32 B;
    s16 N2;

    /* Setup: 0x8009FCE0-0x8009FF24 */
    func_80049D40(big, 0, 4);
    tblA = D_8009D718;
    tblB = D_8009D748;
    n_Xa = 0;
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
        s16 z_1a;
        s16 n_1b;
        s32 a_1a;
        s32 b_1a;
        s32 c_1a;
        s32 a_1b;
        s32 a_1c;
        s32 c_1b;
        s16 w_1a;
        s16 sx_1a;
        s16 z_1b;
        s16 r_1a;
        POLY_FT4 *p_1a;
        s16 px_1a;
        s32 sc_1a;
        s32 a_1e;
        s32 b_1b;
        s16 sx_1b;
        s16 d_1a;
        s32 c_1c;
        s16 px_1b;
        s16 r_1b;
        s16 r_1c;
        s16 py_1b;
        s16 py_1c;
        POLY_FT4 *p_1b;
        s16 sx_1c;
        s32 cg_1a;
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
                    for (K = 0; K < 50; K++) {
                        D_800EBC18[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        D_800EBC18[i][K] = K;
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
                    D_800ECA40[i] = 13;
                    D_800EDB00[i] = 0;
                    D_800EC6F4[i] = 0;
                    D_800ED660[i] = 0;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    D_800EDB00[i] = 0;
                    D_800EC6F4[i] = 0;
                    D_800ECA40[i] = 10;
                    D_800ED660[i] = 0;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                }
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
                    n_1b = D_800ECA40[i] - D_800ED67C[i];
                } else {
                    n_1b = D_800ECA40[i] - D_800EC6F4[i];
                }
                if (n_1b != 0) {
                    if (D_800EDAD0 == 0) {
                        a_1a = (tx - D_800ECF80[i].vx) / n_1b;
                        b_1a = (ty - D_800ECF80[i].vy) / n_1b;
                        c_1a = (tz - D_800ECF80[i].vz) / n_1b;
                        D_800ECF80[i].vx += a_1a;
                        D_800ECF80[i].vy += b_1a;
                        D_800ECF80[i].vz += c_1a;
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
            if (D_800ED67C[i] > D_800ECA40[i]) {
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
                            if (D_800EDAD0 == 0) {
                                D_800ED678[i]++;
                            }
                        }
                    } else {
                        D_800ED678[i] = 6;
                        D_800ED67C[i] = 0;
                        D_800ED6A0[1][i] = 0;
                        D_800EB878[1][i] = 1;
                    }
                } else {
                    if (D_800EDAD0 == 0) {
                        D_800ED678[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    if (K == 0) {
                        obj = &D_800EEE50;
                    } else {
                        obj = &D_800EEE70;
                    }
                } else {
                    if (K == 0) {
                        obj = &D_800EEF90;
                    } else {
                        obj = &D_800EEFB0;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (K == 0) {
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
                a_1b = D_800C4C64[D_800ED678[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800ECF80[i].vz + a_1b;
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
            a_1c = D_800ED798 & 7;
            gte_ldv3c(&D_800EB8F8[0]);
            gte_rtpt();
            gte_stsxy3_gt3(&D_800ED740[D_800EC322][a_1c]);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                gte_ldv0(&D_800EB8F8[3]);
                gte_rtpt();
                gte_stsxy0(&D_800ED740[D_800EC322][a_1c].x3);
                setaddr(&D_800ED740[D_800EC322][a_1c], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED740[D_800EC322][a_1c]);
            }
            if (D_800ECF30[i] == 0) {
                N = (u16)D_800ED67C[i] * 4;
                if (N >= 0x30) {
                    N = 0x30;
                }
                LIM = 0x9C4;
                if ((D_800ED678[i] != 0 && D_800EDB00[i] == 0) || (D_800ED660[i] != 0 && D_800EDB00[i] == 1)) {
                    if (D_800ED660[i] != 0) {
                        T = D_800ED660[i];
                    } else {
                        T = D_800ED678[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = D_800ECF80[i].vz - D_800EDB08[i].vz;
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
                    T = D_800ECF80[i].vz - D_800EDB08[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (D_800EDB00[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N; K++) {
                    T = D_800EBC18[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T >= 12) {
                        T = 0;
                    }
                    D_800EBC18[i][K] = T;
                    c_1b = T & 1;
                    w_1a = T * 3;
                    sx_1a = D_800C5A8C[K][w_1a];
                    SY = D_800C5A8C[K][w_1a + 1];
                    Z = D_800C5A8C[K][w_1a + 2];
                    if (D_800EDB00[i] == 1) {
                        SZ = -Z + 0xFA;
                    } else {
                        SZ = Z + 0x32;
                    }
                    if (dy != 0 && dz != 0) {
                        SY += dy * SZ / dz;
                    }
                    D_800EB8F8[0].vx = sx_1a;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = SZ;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED720[D_800EC322][c_1b][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z_1b = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_1a = D_800C689C[K] * 1000 / (z_1b + 1000);
                        p_1a = &D_800ED720[D_800EC322][c_1b][K];
                        px_1a = p_1a->x0;
                        SY = p_1a->y0;
                        D_800EC6F0 = p_1a;
                        ((u32 *)p_1a)[2] = (px_1a - r_1a) + ((SY + r_1a) << 16);
                        ((u32 *)p_1a)[4] = (px_1a - r_1a) + ((SY - r_1a) << 16);
                        ((u32 *)p_1a)[6] = (px_1a + r_1a) + ((SY + r_1a) << 16);
                        ((u32 *)p_1a)[8] = (px_1a + r_1a) + ((SY - r_1a) << 16);
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        if (SZ < LIM) {
                            A = ((LIM - SZ) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED720[D_800EC322][c_1b][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED720[D_800EC322][c_1b][K]);
                    }
                }
            } else {
                sc_1a = 6;
                N2 = 13;
                LM2 = D_800C4AE6;
                T = D_800ECF80[i].vz - D_800EDB08[i].vz;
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
                    T = D_800EBC18[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    D_800EBC18[i][K] = T;
                    if (D_800EDAD0 == 0) {
                        D_800EC898[i][K] += 0x50;
                    }
                    a_1e = D_8005509C[D_800EBE08[i][K] & 0xFFF].c * sc_1a;
                    b_1b = D_8005509C[D_800EC898[i][K] & 0xFFF].s * sc_1a;
                    sx_1b = (u32)(a_1e * T) >> 12;
                    SY = (u32)(b_1b * T) >> 13;
                    SZ = D_800C4ACC[T];
                    if (D_800EDB00[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((D_800ED678[i] != 0 && D_800EDB00[i] == 0) || (D_800ED660[i] != 0 && D_800EDB00[i] == 1)) {
                        if (D_800ED660[i] != 0) {
                            T = D_800ED660[i];
                        } else {
                            T = D_800ED678[i];
                        }
                        d_1a = LM2 - (LM2 - 0x50) * T / 16;
                        N = (d_1a << 8) / LM2;
                        SZ = SZ * d_1a / LM2;
                    }
                    c_1c = -SZ;
                    px_1b = c_1c + 0xFA;
                    if (D_800EDB00[i] == 1) {
                        px_1b = c_1c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LM2) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx_1b;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = px_1b;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_1b = ((D_800EBC18[i][K] * (N * 14) >> 8) + 10);
                        r_1c = r_1b * 1000 / (Z + 1000);
                        py_1b = ((D_800EBC18[i][K] * (N * 8) >> 8) + 0x1E);
                        py_1c = py_1b * 1000 / (Z + 1000);
                        p_1b = &D_800ED010[D_800EC322][K];
                        sx_1c = p_1b->x0;
                        SY = p_1b->y0;
                        D_800EC6F0 = p_1b;
                        ((u32 *)p_1b)[2] = (sx_1c - r_1c) + ((SY + py_1c) << 16);
                        ((u32 *)p_1b)[4] = (sx_1c - r_1c) + ((SY - py_1c) << 16);
                        ((u32 *)p_1b)[6] = (sx_1c + r_1c) + ((SY + py_1c) << 16);
                        ((u32 *)p_1b)[8] = (sx_1c + r_1c) + ((SY - py_1c) << 16);
                        if (SZ < LM2 / 3) {
                            cg_1a = (SZ << 7) / (s16)(LM2 / 3);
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
                            cg_1a = 0;
                        }
                        A = A + (cg_1a << 8) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED010[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][K]);
                    }
                }
            }
        }
    }
    /* END E1 BODY */
    /* BEGIN E2 BODY */
    /* Effect 2: 0x800A1960-0x800A30EC */
    if (D_800ED6A0[2][i] != 0) {
        s16 w_2a;
        s16 r_2a;
        POLY_FT4 *p_2a;
        s16 px_2a;
        s16 py_2a;
        s16 r_2b;
        POLY_FT4 *p_2b;
        s16 px_2b;
        s16 py_2b;
        s16 r_2c;
        POLY_FT4 *p_2c;
        s16 px_2c;
        s16 py_2c;
        s32 c_2a;
        s32 g_2a;
        s32 f_2a;
        s32 f_2b;
        E2Gt4 *e2gt_2a;
        s16 e2ang_2a;
        s32 a_2d;
        s16 e2sin_2a;
        s16 e2cos_2a;
        s16 px_2d;
        s16 py_2d;
        s32 e2s_2a;
        s32 e2c_2a;
        POLY_FT4 *p_2d;
        u16 e2n_2a;
        s32 b_2a;
        s32 a_2f;
        s32 e2rad_2a;
        s32 e2s_2b;
        s32 e2c_2b;
        POLY_FT4 *p_2e;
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
                w_2a = D_800ECF78[i] * 90 / 37;
            } else {
                w_2a = D_800ECF78[i] * 60 / 37;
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
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2a = w_2a * 1000 / (Z + 1000);
                    p_2a = D_800ED7A0[D_800EC322];
                    px_2a = p_2a->x0;
                    py_2a = p_2a->y0;
                    ((u32 *)p_2a)[2] = (px_2a - r_2a) + ((py_2a + r_2a) << 16);
                    ((u32 *)p_2a)[4] = (px_2a - r_2a) + ((py_2a - r_2a) << 16);
                    ((u32 *)p_2a)[6] = (px_2a + r_2a) + ((py_2a + r_2a) << 16);
                    ((u32 *)p_2a)[8] = (px_2a + r_2a) + ((py_2a - r_2a) << 16);
                    A = D_800ECF78[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2a)[1] = A;
                    setaddr(D_800ED7A0[D_800EC322], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p_2a;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED7A0[D_800EC322]);
                }
            } else if (D_800ED6A0[2][i] == 2) {
                gte_stsxy0(&D_800ED778[D_800EC322][1]->x0);
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2b = w_2a * 1000 / (Z + 1000);
                    p_2b = D_800ED778[D_800EC322][1];
                    px_2b = p_2b->x0;
                    py_2b = p_2b->y0;
                    ((u32 *)p_2b)[2] = (px_2b - r_2b) + ((py_2b + r_2b) << 16);
                    ((u32 *)p_2b)[4] = (px_2b - r_2b) + ((py_2b - r_2b) << 16);
                    ((u32 *)p_2b)[6] = (px_2b + r_2b) + ((py_2b + r_2b) << 16);
                    ((u32 *)p_2b)[8] = (px_2b + r_2b) + ((py_2b - r_2b) << 16);
                    A = D_800ECF78[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2b)[1] = A;
                    setaddr(D_800ED778[D_800EC322][1], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p_2b;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED778[D_800EC322][1]);
                }
            } else if (D_800ED6A0[2][i] == 3) {
                gte_stsxy0(&D_800ED750[D_800EC322][0]->x0);
                Z = otz;
                otz = Z >> 4;
                if ((u32)otz < 0x400) {
                    r_2c = w_2a * 1000 / (Z + 1000);
                    p_2c = D_800ED750[D_800EC322][0];
                    px_2c = p_2c->x0;
                    py_2c = p_2c->y0;
                    ((u32 *)p_2c)[2] = (px_2c - r_2c) + ((py_2c + r_2c) << 16);
                    ((u32 *)p_2c)[4] = (px_2c - r_2c) + ((py_2c - r_2c) << 16);
                    ((u32 *)p_2c)[6] = (px_2c + r_2c) + ((py_2c + r_2c) << 16);
                    ((u32 *)p_2c)[8] = (px_2c + r_2c) + ((py_2c - r_2c) << 16);
                    A = D_800ECF78[i] * 200 / 37 + 0x38;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    ((u32 *)p_2c)[1] = A;
                    setaddr(D_800ED750[D_800EC322][0], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p_2c;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], D_800ED750[D_800EC322][0]);
                }
            }
        }
        func_80017E1C(obj, D_8008BB00[i].vx, D_8008BB00[i].vy, D_8008BB00[i].vz);
        if (D_800ED6A0[2][i] != 4) {
            T = D_800ECF78[i];
            if (T >= 19) {
                T -= 19;
            }
            c_2a = T * 118 / 19 + 10;
            g_2a = T * 128 / 19;
            if (D_800ECF78[i] < 38) {
                if (D_800ECF30[i] == 2 || D_800ECF30[i] == 4) {
                    for (K = 0; K < D_800EC05C; K++) {
                        f_2a = (19 - T) * 3;
                        D_800EB8F8[K].vx = D_800ECA48[K].vx * f_2a / 19;
                        D_800EB8F8[K].vy = D_800ECA48[K].vy * f_2a / 19;
                        D_800EB8F8[K].vz = D_800ECA48[K].vz * f_2a / 19;
                    }
                    D_800EB8F4 = D_800EC998;
                    for (K = 0; K < D_800EC058; K++) {
                        gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
                        gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
                        gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&D_800ECFF8[D_800EC322][K]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
                            gte_rtpt();
                            gte_stsxy0(&D_800ECFF8[D_800EC322][K].w[11]);
                            addPrim(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECFF8[D_800EC322][K]);
                        }
                        D_800EB8F4 += 26;
                    }
                } else if (D_800ECF30[i] == 1) {
                    for (K = 0; K < D_800EC060; K++) {
                        f_2b = (19 - T) * 3;
                        D_800EB8F8[K].vx = D_800ECE30[K].vx * f_2b / 19;
                        D_800EB8F8[K].vy = D_800ECE30[K].vy * f_2b / 19;
                        D_800EB8F8[K].vz = D_800ECE30[K].vz * f_2b / 19;
                    }
                    D_800EB8F4 = D_800ECA3C;
                    for (K = 0; K < D_800EC05A; K++) {
                        gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
                        gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
                        gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
                        gte_rtpt();
                        gte_stsxy3_gt3(&D_800ED638[D_800EC322][K]);
                        gte_avsz3();
                        gte_stszotz(&otz);
                        otz >>= 4;
                        if ((u32)otz < 0x400) {
                            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
                            gte_rtpt();
                            gte_stsxy0(&D_800ED638[D_800EC322][K].w[11]);
                            if (D_800ED6A0[2][i] == 1) {
                                A = c_2a + 0x3E000000;
                                B = g_2a + 0x3E000000;
                            } else if (D_800ED6A0[2][i] == 3) {
                                A = c_2a + (c_2a << 8) + (c_2a << 16) + 0x3E000000;
                                B = g_2a + (g_2a << 8) + (c_2a << 16) + 0x3E000000;
                            } else {
                                A = (c_2a << 16) + 0x3E000000;
                                B = A;
                            }
                            e2gt_2a = &D_800ED638[D_800EC322][K];
                            e2gt_2a->w[1] = A;
                            e2gt_2a->w[7] = A;
                            e2gt_2a->w[4] = B;
                            e2gt_2a->w[10] = B;
                            setaddr(&D_800ED638[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                            D_800EC6F0 = (POLY_FT4 *)e2gt_2a;
                            setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED638[D_800EC322][K]);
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
            for (K = 0; K < 16; K++) {
                e2ang_2a = D_800C4BBC[K] + D_800EC200[i][K];
                T = D_800ECB50[i][K];
                a_2d = *(s32 *)&D_8005509C[e2ang_2a & 0xFFF];
                e2sin_2a = a_2d >> 16;
                e2cos_2a = a_2d;
                if (D_800EDAD0 == 0) {
                    D_800ECB50[i][K] = T + 1;
                }
                px_2d = D_800C4B7C[K] * (19 - T) / 19;
                if (px_2d < D_800EC320) {
                    D_800ECB50[i][K] = 0;
                    if (D_800EDAD0 == 0) {
                        D_800EC200[i][K] += 0x1000;
                    }
                    T = 0;
                    px_2d = D_800C4B7C[K] * (19 - T) / 19;
                    e2ang_2a = D_800C4BBC[K] + D_800EC200[i][K];
                }
                py_2d = D_800C4B9C[K] * (19 - T) / 19;
                D_800EB8F8[0].vx = px_2d * e2sin_2a >> 12;
                D_800EB8F8[0].vy = px_2d * e2cos_2a >> 12;
                D_800EB8F8[0].vz = 0;
                D_800EB8F8[1].vx = py_2d * e2sin_2a >> 12;
                D_800EB8F8[1].vy = py_2d * e2cos_2a >> 12;
                D_800EB8F8[1].vz = 0;
                e2s_2a = D_8005509C[(e2ang_2a + 0x1E) & 0xFFF].c;
                e2c_2a = D_8005509C[(e2ang_2a + 0x1E) & 0xFFF].s;
                D_800EB8F8[2].vx = px_2d * e2s_2a >> 12;
                D_800EB8F8[2].vy = px_2d * e2c_2a >> 12;
                D_800EB8F8[2].vz = 0;
                D_800EB8F8[3].vx = py_2d * e2s_2a >> 12;
                D_800EB8F8[3].vy = py_2d * e2c_2a >> 12;
                D_800EB8F8[3].vz = 0;
                gte_ldv3c(D_800EB8F8);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ECA18[D_800EC322][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECA18[D_800EC322][K].x3);
                    c_2a = ((0x488 - py_2d) << 8) / 1160;
                    p_2d = &D_800ECA18[D_800EC322][K];
                    ((PrimWords *)p_2d)->w[1] = c_2a + (c_2a << 8) + (c_2a << 16) + 0x2E000000;
                    setaddr(&D_800ECA18[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    D_800EC6F0 = p_2d;
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA18[D_800EC322][K]);
                }
            }
            if (D_800ED6A0[2][i] != 4) {
                if (D_800EDAD0 == 0) {
                    D_800EC240 += 10;
                }
                A = 0x2E808080;
                e2n_2a = D_800ECF78[i];
                for (K = 0; K < 16; K++) {
                    b_2a = D_800C4B3C[K] + e2n_2a * D_800C4B1C[K];
                    a_2f = *(s32 *)&D_8005509C[b_2a & 0xFFF];
                    D_800EB8F8[0].vx = 0;
                    D_800EB8F8[0].vy = 0;
                    D_800EB8F8[0].vz = 0;
                    e2rad_2a = 0x320;
                    D_800EB8F8[1].vz = 0x12C;
                    D_800EB8F8[1].vx = (a_2f >> 16) * e2rad_2a >> 12;
                    D_800EB8F8[1].vy = (s16)a_2f * e2rad_2a >> 12;
                    e2s_2b = D_8005509C[(b_2a + D_800C4B5C[K]) & 0xFFF].c;
                    e2c_2b = D_8005509C[(b_2a + D_800C4B5C[K]) & 0xFFF].s;
                    D_800EB8F8[3].vz = 0x12C;
                    D_800EB8F8[3].vx = e2s_2b * e2rad_2a >> 12;
                    D_800EB8F8[3].vy = e2c_2b * e2rad_2a >> 12;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ECA28[D_800EC322][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        gte_ldv0(&D_800EB8F8[1]);
                        gte_rtpt();
                        gte_stsxy0(&D_800ECA28[D_800EC322][K].x3);
                        p_2e = &D_800ECA28[D_800EC322][K];
                        ((PrimWords *)p_2e)->w[1] = A;
                        setaddr(&D_800ECA28[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        D_800EC6F0 = p_2e;
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA28[D_800EC322][K]);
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
        s16 t_3a;
        s16 w_3a;
        s32 a_3a;
        s16 n_3b;
        s32 c_3a;
        s16 r_3a;
        POLY_FT4 *p_3a;
        s16 px_3a;
        if (D_800ECA10[i] == 0) {
            if (D_8008D5E8[i] == 0) {
                D_800EDAEC[i] = 0;
                goto e3end;
            }
            T = 0x32 / D_8008D5E8[i];
            if (T >= 10) {
                T = 10;
            }
            D_800EDAEC[i] = T;
            D_800EDAE0[i] = 0;
            for (T = 0; T < 0x32; T++) {
                D_800EC118[i][T] = 0;
            }
        }
        func_80017E1C(obj, 0, 0, 0);
        if (D_800ECA10[i] > D_800EDAE0[i] && D_800EDAE0[i] < D_800EDAEC[i]) {
            K = D_800EDAE0[i] * D_8008D5E8[i];
            t_3a = D_800ECA10[i] & 7;
            for (T = 0; T < D_8008D5E8[i]; T++) {
                D_800ECBD8[i][K] = D_8008D030[i][D_8008D68C[i] + T].x;
                D_800ECCA0[i][K] = D_8008D210[i][D_8008D68C[i] + T].x;
                D_800ECD68[i][K] = D_8008D3F0[i][D_8008D68C[i] + T].x;
                D_800EC378[i][K] = D_8008C7E0[i][T].vx * D_800C6930[t_3a] >> 8;
                D_800EC540[i][K] = D_8008C7E0[i][T].vy * D_800C6930[t_3a] >> 8;
                D_800EC608[i][K] = D_8008C7E0[i][T].vz * D_800C6930[t_3a] >> 8;
                K++;
            }
            D_800EDAE0[i]++;
        }
        w_3a = D_800EDAE0[i] * D_8008D5E8[i];
        for (K = 0; K < w_3a; K++) {
            if (D_800EDAD0 == 0) {
                D_800ECBD8[i][K] += D_800EC378[i][K] * D_800C6944[D_800EC118[i][K]] >> 8;
                D_800ECCA0[i][K] += D_800EC540[i][K] * D_800C6944[D_800EC118[i][K]] >> 8;
                D_800ECD68[i][K] += D_800EC608[i][K] * D_800C6944[D_800EC118[i][K]] >> 8;
                if (D_800EC118[i][K] != -1) {
                    D_800EC118[i][K]++;
                }
            }
            if (D_800EC118[i][K] >= D_800EDAEC[i]) {
                a_3a = D_800ECA10[i] & 7;
                n_3b = K - K / D_8008D5E8[i] * D_8008D5E8[i];
                D_800ECBD8[i][K] = D_8008D030[i][D_8008D68C[i] + n_3b].x;
                D_800ECCA0[i][K] = D_8008D210[i][D_8008D68C[i] + n_3b].x;
                D_800ECD68[i][K] = D_8008D3F0[i][D_8008D68C[i] + n_3b].x;
                D_800EC378[i][K] = D_8008C7E0[i][n_3b].vx * D_800C6930[a_3a] >> 8;
                D_800EC540[i][K] = D_8008C7E0[i][n_3b].vy * D_800C6930[a_3a] >> 8;
                D_800EC608[i][K] = D_8008C7E0[i][n_3b].vz * D_800C6930[a_3a] >> 8;
                D_800EC118[i][K] = 0;
                if (D_800ECA10[i] >= 0x1F) {
                    D_800EC118[i][K] = -1;
                }
            }
        }
        for (K = 0; K < w_3a; K++) {
            if (D_800EC118[i][K] != -1) {
                D_800EB8F8[0].vx = D_800ECBD8[i][K];
                D_800EB8F8[0].vy = D_800ECCA0[i][K];
                D_800EB8F8[0].vz = D_800ECD68[i][K];
                gte_ldv0(&D_800EB8F8[0]);
                gte_ldv1(&D_800EB8F8[0]);
                gte_ldv2(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800EC7F8[D_800EC322][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                Z = otz;
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    c_3a = D_800EC118[i][K];
                    r_3a = (D_800C6958[c_3a] << 10) / (Z + 0x400);
                    p_3a = &D_800EC7F8[D_800EC322][K];
                    px_3a = p_3a->x0;
                    SY = p_3a->y0;
                    D_800EC6F0 = p_3a;
                    ((u32 *)p_3a)[2] = (px_3a - r_3a) + ((SY + r_3a) << 16);
                    ((u32 *)p_3a)[4] = (px_3a - r_3a) + ((SY - r_3a) << 16);
                    ((u32 *)p_3a)[6] = (px_3a + r_3a) + ((SY + r_3a) << 16);
                    ((u32 *)p_3a)[8] = (px_3a + r_3a) + ((SY - r_3a) << 16);
                    A = (((D_800C691C[c_3a] << 8) + (D_800C691C[c_3a] & 0xFF)) & 0xFFFFFF) + 0x2E000000;
                    ((u32 *)p_3a)[1] = A;
                    setaddr(&D_800EC7F8[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC7F8[D_800EC322][K]);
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
        s16 z_4a;
        s16 n_4b;
        s32 a_4a;
        s32 b_4a;
        s32 c_4a;
        s32 a_4b;
        s32 c_4b;
        s16 w_4a;
        s16 sx_4a;
        s16 z_4b;
        s16 r_4a;
        POLY_FT4 *p_4a;
        s16 sx_4b;
        s32 sc_4a;
        s32 a_4d;
        s32 b_4b;
        s16 sx_4c;
        s16 d_4a;
        s32 c_4c;
        s16 px_4c;
        s16 r_4b;
        s16 r_4c;
        s16 py_4a;
        s16 py_4b;
        s32 x_4a;
        s32 y_4a;
        s32 a_4e;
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
                    for (K = 0; K < 50; K++) {
                        D_800ED3B8[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        D_800ED3B8[i][K] = K;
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
                    D_800ED648[i] = 13;
                    D_800ED008[i] = 0;
                    D_800EBEAC[i] = 0;
                    D_800EDAE4[i] = 0;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    D_800ED008[i] = 0;
                    D_800EBEAC[i] = 0;
                    D_800ED648[i] = 10;
                    D_800EDAE4[i] = 0;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                }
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
                    n_4b = D_800ED648[i] - D_800ED00C[i];
                } else {
                    n_4b = D_800ED648[i] - D_800EBEAC[i];
                }
                if (n_4b != 0) {
                    if (D_800EDAD0 == 0) {
                        a_4a = (tx - D_800EC1E8[i].vx) / n_4b;
                        b_4a = (ty - D_800EC1E8[i].vy) / n_4b;
                        c_4a = (tz - D_800EC1E8[i].vz) / n_4b;
                        D_800EC1E8[i].vx += a_4a;
                        D_800EC1E8[i].vy += b_4a;
                        D_800EC1E8[i].vz += c_4a;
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
            if (D_800ED00C[i] > D_800ED648[i]) {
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
                            if (D_800EDAD0 == 0) {
                                D_800EDAF0[i]++;
                            }
                        }
                    } else {
                        D_800EDAF0[i] = 6;
                        D_800ED00C[i] = 0;
                        D_800ED6A0[4][i] = 0;
                        D_800EB878[4][i] = 1;
                    }
                } else {
                    if (D_800EDAD0 == 0) {
                        D_800EDAF0[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    obj = &D_800EEE80;
                    if (K != 0) {
                        obj++;
                    }
                } else {
                    obj = &D_800EEFC0;
                    if (K != 0) {
                        obj++;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (K == 0) {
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
                a_4b = D_800C4C64[D_800EDAF0[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800EC1E8[i].vz + a_4b;
                func_800385E0(obj->coord2, &ls);
                func_80036858(&ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                func_80039020(obj, &D_8005AC80[D_800972FC], 4, (s32 *)0x1F800000);
            }
            func_80017E1C(obj, D_800EC1E8[i].vx, D_800EC1E8[i].vy, D_800EC1E8[i].vz);
            if (D_800ECF30[i] == 0) {
                N = (u16)D_800ED00C[i] * 4;
                if (N >= 0x28) {
                    N = 0x28;
                }
                LIM = 0x9C4;
                if ((D_800EDAF0[i] != 0 && D_800ED008[i] == 0) || (D_800EDAE4[i] != 0 && D_800ED008[i] == 1)) {
                    if (D_800EDAE4[i] != 0) {
                        T = (u16)D_800EDAE4[i];
                    } else {
                        T = D_800EDAF0[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = D_800EC1E8[i].vz - D_800ED650[i].vz;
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
                    T = D_800EC1E8[i].vz - D_800ED650[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (D_800ED008[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N; K++) {
                    T = D_800ED3B8[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T >= 14) {
                        T = 0;
                    }
                    c_4b = T & 1;
                    D_800ED3B8[i][K] = T;
                    w_4a = T * 3;
                    sx_4a = D_800C5A8C[K][w_4a] >> 1;
                    SY = D_800C5A8C[K][w_4a + 1] >> 1;
                    Z = D_800C5A8C[K][w_4a + 2];
                    if (D_800ED008[i] == 1) {
                        Z = -Z + 0xFA;
                    } else {
                        Z = Z + 0x64;
                    }
                    /* sz is not set in this branch: retail reads it so. */
                    if (dy != 0 && dz != 0 && SZ < LIM) {
                        SY += dy * Z / dz;
                    }
                    D_800EB8F8[0].vx = sx_4a;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = Z;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED778[D_800EC322][c_4b][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z_4b = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_4a = D_800C689C[K] * 1000 / (z_4b + 1000);
                        p_4a = &D_800ED778[D_800EC322][c_4b][K];
                        sx_4b = p_4a->x0;
                        SY = p_4a->y0;
                        D_800EC6F0 = p_4a;
                        ((u32 *)p_4a)[2] = (sx_4b - r_4a) + ((SY + r_4a) << 16);
                        ((u32 *)p_4a)[4] = (sx_4b - r_4a) + ((SY - r_4a) << 16);
                        ((u32 *)p_4a)[6] = (sx_4b + r_4a) + ((SY + r_4a) << 16);
                        ((u32 *)p_4a)[8] = (sx_4b + r_4a) + ((SY - r_4a) << 16);
                        if (Z < 0) {
                            Z = -Z;
                        }
                        if (Z < LIM) {
                            A = ((LIM - Z) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED778[D_800EC322][c_4b][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED778[D_800EC322][c_4b][K]);
                    }
                }
            } else if (D_800ECF30[i] == 1) {
                sc_4a = 6;
                N2 = 14;
                LM2 = D_800C4AE8;
                T = D_800EC1E8[i].vz - D_800ED650[i].vz;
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
                    T = D_800EC938[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    D_800EC938[i][K] = T;
                    if (D_800EDAD0 == 0) {
                        D_800EC068[i][K] += 0x50;
                    }
                    a_4d = D_8005509C[D_800EC9A0[i][K] & 0xFFF].c * sc_4a;
                    b_4b = D_8005509C[D_800EC068[i][K] & 0xFFF].s * sc_4a;
                    sx_4c = (u32)(a_4d * T) >> 12;
                    SY = (u32)(b_4b * T) >> 13;
                    SZ = D_800C4ACC[T];
                    if (D_800ED008[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((D_800EDAF0[i] != 0 && D_800ED008[i] == 0) || (D_800EDAE4[i] != 0 && D_800ED008[i] == 1)) {
                        if (D_800EDAE4[i] != 0) {
                            T = (u16)D_800EDAE4[i];
                        } else {
                            T = D_800EDAF0[i];
                        }
                        d_4a = LM2 - (LM2 - 0x50) * T / 16;
                        N = (d_4a << 8) / LM2;
                        SZ = SZ * d_4a / LM2;
                    }
                    c_4c = -SZ;
                    px_4c = c_4c + 0xFA;
                    if (D_800ED008[i] == 1) {
                        px_4c = c_4c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LM2) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx_4c;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = px_4c;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_4b = ((D_800EC938[i][K] * (N * 14) >> 8) + 10);
                        r_4c = r_4b * 1000 / (Z + 1000);
                        py_4a = ((D_800EC938[i][K] * (N * 7) >> 8) + 0x14);
                        py_4b = py_4a * 1000 / (Z + 1000);
                        D_800EC6F0 = &D_800ED010[D_800EC322][K];
                        x_4a = D_800ED010[D_800EC322][K].x0;
                        y_4a = D_800ED010[D_800EC322][K].y0;
                        ((u32 *)D_800EC6F0)[2] = (x_4a - r_4c) + ((y_4a + py_4b) << 16);
                        ((u32 *)D_800EC6F0)[4] = (x_4a - r_4c) + ((y_4a - py_4b) << 16);
                        ((u32 *)D_800EC6F0)[6] = (x_4a + r_4c) + ((y_4a + py_4b) << 16);
                        ((u32 *)D_800EC6F0)[8] = (x_4a + r_4c) + ((y_4a - py_4b) << 16);
                        if (SZ >= LM2) {
                            A = 0x2E000000;
                        } else {
                            a_4e = (LM2 - SZ) * 84 / LM2;
                            A = (a_4e << 8) + a_4e + ((a_4e + (a_4e >> 2)) << 16) + 0x2E000000;
                        }
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED010[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][K]);
                    }
                }
            }
        }
    }
    /* END E4 BODY */
    /* BEGIN E5 BODY */
    if (D_800ED6A0[5][i] != 0) {
        s16 z_5a;
        s16 n_5b;
        s32 a_5a;
        s32 b_5a;
        s32 c_5a;
        s32 a_5b;
        s32 sc_5a;
        s32 c_5b;
        s16 w_5a;
        s16 sx_5a;
        s16 z_5b;
        s16 r_5a;
        POLY_FT4 *p_5a;
        s16 px_5a;
        s32 a_5d;
        s32 b_5b;
        s16 sx_5b;
        s16 d_5a;
        s32 c_5c;
        s16 px_5b;
        s16 r_5b;
        s16 r_5c;
        s16 py_5b;
        s16 py_5c;
        POLY_FT4 *p_5b;
        s16 sx_5c;
        s32 a_5e;
        s16 za_5a;
        s16 zb_5a;
        s16 r_5d;
        s32 a_5f;
        s32 b_5c;
        s32 x_5a;
        s32 y_5a;
        s32 c_5d;
        s32 x_5b;
        s32 y_5b;
        s16 *q_5a;
        s16 q0_5a;
        s16 q1_5a;
        s16 q2_5a;
        s16 q3_5a;
        s16 za_5b;
        s16 zb_5b;
        s16 *q_5b;
        s32 b_5d;
        s16 zb_5c;
        s32 a_5g;
        s32 b_5e;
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
                    for (K = 0; K < 50; K++) {
                        D_800EC258[i][K] = 0;
                    }
                    big[i] = 0;
                } else {
                    for (K = 0; K < 50; K++) {
                        D_800EC258[i][K] = K;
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
                    D_800ED64C[i] = 13;
                    D_800ED4BC[i] = 0;
                    D_800EC054[i] = 0;
                    D_800EDAE8[i] = 0;
                    tz = depth - D_8008C8A0[other].z - 0x12C;
                } else {
                    tx = D_8008BAC8[other].vx;
                    ty = D_8008BAC8[other].vy;
                    D_800ED4BC[i] = 0;
                    D_800EC054[i] = 0;
                    D_800ED64C[i] = 10;
                    D_800EDAE8[i] = 0;
                    tz = depth - D_8008BAC8[other].vz - 0x12C;
                }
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
                    n_5b = D_800ED64C[i] - D_800ED580[i];
                } else {
                    n_5b = D_800ED64C[i] - D_800EC054[i];
                }
                if (n_5b != 0) {
                    if (D_800EDAD0 == 0) {
                        a_5a = (tx - D_800EC248[i].vx) / n_5b;
                        b_5a = (ty - D_800EC248[i].vy) / n_5b;
                        c_5a = (tz - D_800EC248[i].vz) / n_5b;
                        D_800EC248[i].vx += a_5a;
                        D_800EC248[i].vy += b_5a;
                        D_800EC248[i].vz += c_5a;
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
            if (D_800ED580[i] > D_800ED64C[i]) {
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
                            if (D_800EDAD0 == 0) {
                                D_800EDAF4[i]++;
                            }
                        }
                    } else {
                        D_800EDAF4[i] = 6;
                        D_800ED580[i] = 0;
                        D_800ED6A0[5][i] = 0;
                        D_800EB878[5][i] = 1;
                    }
                } else {
                    if (D_800EDAD0 == 0) {
                        D_800EDAF4[i]++;
                    }
                }
            }
            for (K = 0; K < 2; K++) {
                if (i == 0) {
                    obj = &D_800EEEA0;
                    if (K != 0) {
                        obj++;
                    }
                } else {
                    obj = &D_800EEFE0;
                    if (K != 0) {
                        obj++;
                    }
                }
                D_800ED020.vx = 0;
                D_800ED020.vy = 0;
                if (K == 0) {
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
                a_5b = D_800C4C64[D_800EDAF4[i]] + 0x96;
                obj->coord2->coord.t[2] = D_800EC248[i].vz + a_5b;
                func_800385E0(obj->coord2, &ls);
                func_80036858(&ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                func_80039020(obj, &D_8005AC80[D_800972FC], 4, (s32 *)0x1F800000);
            }
            func_80017E1C(obj, D_800EC248[i].vx, D_800EC248[i].vy, D_800EC248[i].vz);
            sc_5a = 6;
            if (D_800ECF30[i] == 0) {
                N = (u16)D_800ED580[i] * 4;
                if (N >= 0x28) {
                    N = 0x28;
                }
                LIM = 0x9C4;
                if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                    if (D_800EDAE8[i] != 0) {
                        T = D_800EDAE8[i];
                    } else {
                        T = D_800EDAF4[i];
                    }
                    if (T >= 12) {
                        T = 12;
                    }
                    LIM -= T << 7;
                    T = D_800EC248[i].vz - D_800ED668[i].vz;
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
                    T = D_800EC248[i].vz - D_800ED668[i].vz;
                    if (T < 0) {
                        T = -T;
                    }
                    if (T < LIM) {
                        LIM = T;
                        if (T < 0x50) {
                            LIM = 0x50;
                        }
                    }
                    if (D_800ED4BC[i] == 1) {
                        LIM += 0xFA;
                    }
                }
                for (K = 1; K < N; K++) {
                    T = D_800EC258[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T >= 14) {
                        T = 0;
                    }
                    D_800EC258[i][K] = T;
                    c_5b = T & 1;
                    w_5a = T * 3;
                    sx_5a = D_800C5A8C[K][w_5a];
                    SY = D_800C5A8C[K][w_5a + 1];
                    Z = D_800C5A8C[K][w_5a + 2];
                    if (D_800ED4BC[i] == 1) {
                        Z = -Z + 0xFA;
                    }
                    if (dy != 0 && dz != 0) {
                        SY += dy * Z / dz;
                    }
                    D_800EB8F8[0].vx = sx_5a;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = Z;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED750[D_800EC322][c_5b][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    z_5b = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_5a = D_800C689C[K] * 1000 / (z_5b + 1000);
                        p_5a = &D_800ED750[D_800EC322][c_5b][K];
                        px_5a = p_5a->x0;
                        SY = p_5a->y0;
                        D_800EC6F0 = p_5a;
                        ((u32 *)p_5a)[2] = (px_5a - r_5a) + ((SY + r_5a) << 16);
                        ((u32 *)p_5a)[4] = (px_5a - r_5a) + ((SY - r_5a) << 16);
                        ((u32 *)p_5a)[6] = (px_5a + r_5a) + ((SY + r_5a) << 16);
                        ((u32 *)p_5a)[8] = (px_5a + r_5a) + ((SY - r_5a) << 16);
                        if (Z < 0) {
                            Z = -Z;
                        }
                        if (Z < LIM) {
                            A = ((LIM - Z) << 8) / LIM;
                        } else {
                            A = 0;
                        }
                        A = A + (A << 8) + (A << 16) + 0x2E000000;
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED750[D_800EC322][c_5b][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED750[D_800EC322][c_5b][K]);
                    }
                }
            } else {
                N2 = 10;
                LIM = D_800C4B08;
                T = D_800EC248[i].vz - D_800ED668[i].vz;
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
                    T = D_800ED350[i][K];
                    if (D_800EDAD0 == 0) {
                        T++;
                    }
                    if (T > N2 - 1) {
                        T = 0;
                    }
                    D_800ED350[i][K] = T;
                    if (D_800EDAD0 == 0) {
                        D_800EC738[i][K] += 0x50;
                    }
                    a_5d = D_8005509C[D_800ED4C0[i][K] & 0xFFF].c * sc_5a;
                    b_5b = D_8005509C[D_800EC738[i][K] & 0xFFF].s * sc_5a;
                    sx_5b = (u32)(a_5d * T) >> 12;
                    SY = (u32)(b_5b * T) >> 13;
                    SZ = D_800C4AF4[T];
                    if (D_800ED4BC[i] == 1) {
                        SZ = -SZ;
                    }
                    N = 0x100;
                    if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                        if (D_800EDAE8[i] != 0) {
                            T = D_800EDAE8[i];
                        } else {
                            T = D_800EDAF4[i];
                        }
                        d_5a = LIM - (LIM - 0x50) * T / 16;
                        N = (d_5a << 8) / LIM;
                        SZ = SZ * d_5a / LIM;
                    }
                    c_5c = -SZ;
                    px_5b = c_5c + 0xFA;
                    if (D_800ED4BC[i] == 1) {
                        px_5b = c_5c;
                    }
                    if (dy != 0 && dz != 0) {
                        if (SZ < LIM) {
                            SY -= dy * SZ / dz;
                        }
                    }
                    D_800EB8F8[0].vx = sx_5b;
                    D_800EB8F8[0].vy = SY;
                    D_800EB8F8[0].vz = px_5b;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800ED010[D_800EC322][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        if (SZ < 0) {
                            SZ = -SZ;
                        }
                        r_5b = ((D_800ED350[i][K] * (N * 20) >> 8) + 10);
                        r_5c = r_5b * 1000 / (Z + 1000);
                        py_5b = ((D_800ED350[i][K] * (N * 7) >> 8) + 0x14);
                        py_5c = py_5b * 1000 / (Z + 1000);
                        p_5b = &D_800ED010[D_800EC322][K];
                        sx_5c = p_5b->x0;
                        SY = p_5b->y0;
                        D_800EC6F0 = p_5b;
                        ((u32 *)p_5b)[2] = (sx_5c - r_5c) + ((SY + py_5c) << 16);
                        ((u32 *)p_5b)[4] = (sx_5c - r_5c) + ((SY - py_5c) << 16);
                        ((u32 *)p_5b)[6] = (sx_5c + r_5c) + ((SY + py_5c) << 16);
                        ((u32 *)p_5b)[8] = (sx_5c + r_5c) + ((SY - py_5c) << 16);
                        if (SZ >= LIM) {
                            A = 0x2E000000;
                        } else {
                            a_5e = (LIM - SZ) * 84 / LIM;
                            A = (a_5e << 1) + (a_5e << 9) + (a_5e << 16) + 0x2E000000;
                        }
                        ((u32 *)D_800EC6F0)[1] = A;
                        setaddr(&D_800ED010[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED010[D_800EC322][K]);
                    }
                }
            }
            if (D_800EDAD0 == 0) {
                D_800ECA38++;
            }
            if (D_800ECA38 >= 5) {
                D_800ECA38 = 0;
            }
            for (K = 0; K < 10; K++) {
                if (D_800EDAD0 == 0) {
                    D_800ED598[i][K] += 0x14;
                }
                if (D_800ECF30[i] != 0) {
                    if (K < 5) {
                        za_5a = -0x12C;
                        zb_5a = -0x32;
                        r_5d = 0x1E;
                        a_5f = 0x32;
                    } else {
                        za_5a = -0x96;
                        zb_5a = 0x32;
                        r_5d = 0x2B;
                        a_5f = 0x28;
                    }
                } else {
                    if (K < 5) {
                        za_5a = -0xC8;
                        zb_5a = -0x21;
                        r_5d = 0x14;
                        a_5f = 0x21;
                    } else {
                        za_5a = -0x64;
                        zb_5a = 0x21;
                        r_5d = 0x1C;
                        a_5f = 0x1A;
                    }
                }
                if (D_800ED4BC[i] == 0) {
                    D_800EB8F8[0].vz = -za_5a;
                    D_800EB8F8[1].vz = -zb_5a;
                } else {
                    D_800EB8F8[0].vz = za_5a + 0x12C;
                    D_800EB8F8[1].vz = zb_5a + 0x12C;
                }
                b_5c = D_800ED598[i][K] & 0xFFF;
                x_5a = D_8005509C[b_5c].c;
                y_5a = D_8005509C[b_5c].s;
                D_800EB8F8[0].vx = r_5d * x_5a >> 10;
                D_800EB8F8[1].vx = a_5f * x_5a >> 10;
                D_800EB8F8[0].vy = r_5d * y_5a >> 10;
                D_800EB8F8[1].vy = a_5f * y_5a >> 10;
                c_5d = (D_800ED598[i][K] + 0x334) & 0xFFF;
                x_5b = D_8005509C[c_5d].c;
                y_5b = D_8005509C[c_5d].s;
                D_800EB8F8[3].vz = D_800EB8F8[1].vz;
                D_800EB8F8[2].vz = D_800EB8F8[0].vz;
                D_800EB8F8[2].vx = r_5d * x_5b >> 10;
                D_800EB8F8[3].vx = a_5f * x_5b >> 10;
                D_800EB8F8[2].vy = r_5d * y_5b >> 10;
                D_800EB8F8[3].vy = a_5f * y_5b >> 10;
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                T = D_800ECA38 + D_800ED480[i][K];
                while (T >= 5) {
                    T -= 5;
                }
                gte_stsxy3_ft4(&D_800ECF98[D_800EC322][T][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECF98[D_800EC322][T][K].x3);
                    setaddr(&D_800ECF98[D_800EC322][T][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECF98[D_800EC322][T][K]);
                }
            }
            LIM = 0x7D0;
            if ((D_800EDAF4[i] != 0 && D_800ED4BC[i] == 0) || (D_800EDAE8[i] != 0 && D_800ED4BC[i] == 1)) {
                if (D_800EDAE8[i] != 0) {
                    T = D_800EDAE8[i];
                } else {
                    T = D_800EDAF4[i];
                }
                LIM -= (LIM - 0x50) * T / 16;
            }
            T = D_800EC248[i].vz - D_800ED668[i].vz;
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
                if (D_800ECF30[i] != 0) {
                    q_5a = &tblA.v[(s16)(K - 10) * 6];
                    q0_5a = q_5a[0];
                    q1_5a = q_5a[1];
                    q2_5a = q_5a[2];
                    q3_5a = q_5a[3];
                    za_5b = q_5a[4];
                    zb_5b = q_5a[5];
                } else {
                    q_5b = &tblB.v[(s16)(K - 10) * 6];
                    q0_5a = q_5b[0];
                    q1_5a = q_5b[1];
                    q2_5a = q_5b[2];
                    q3_5a = q_5b[3];
                    za_5b = q_5b[4];
                    zb_5b = q_5b[5];
                }
                b_5d = LIM * zb_5b >> 10;
                zb_5c = -b_5d;
                if (D_800ED4BC[i] != 0) {
                    za_5b = -za_5b + 0x12C;
                    zb_5c = b_5d + 0x12C;
                }
                if (dy != 0 && dz != 0) {
                    a_5g = dy * za_5b / dz;
                    b_5e = dy * zb_5c / dz;
                    q0_5a += a_5g;
                    q1_5a += a_5g;
                    q2_5a += b_5e;
                    q3_5a += b_5e;
                }
                D_800EB8F8[0].vx = 0;
                D_800EB8F8[0].vy = q0_5a;
                D_800EB8F8[0].vz = za_5b;
                D_800EB8F8[1].vx = 0;
                D_800EB8F8[1].vy = q1_5a;
                D_800EB8F8[1].vz = za_5b;
                D_800EB8F8[2].vx = 0;
                D_800EB8F8[2].vy = q2_5a;
                D_800EB8F8[2].vz = zb_5c;
                D_800EB8F8[3].vx = 0;
                D_800EB8F8[3].vy = q3_5a;
                D_800EB8F8[3].vz = zb_5c;
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                T = D_800ECA38 + D_800ED480[i][K];
                while (T >= 5) {
                    T -= 5;
                }
                gte_stsxy3_ft4(&D_800ECF98[D_800EC322][T][K]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ECF98[D_800EC322][T][K].x3);
                    setaddr(&D_800ECF98[D_800EC322][T][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECF98[D_800EC322][T][K]);
                }
            }
        }
    }
    /* END E5 BODY */
    /* BEGIN E6 BODY */
    /* Effect 6: 0x800A7468-0x800A7C0C */
    if (D_800ED6A0[6][i] != 0) {
        u16 e6f_6a;
        s32 a_6a;
        s32 a_6b;
        s16 e6y_6a;
        s16 e6z_6a;
        s32 b_6a;
        s16 e6v_6a;
        s16 r_6a;
        u16 e6f_6b;
        s32 a_6c;
        s32 c_6a;
        POLY_FT4 *p_6a;
        s16 px_6a;
        e6f_6a = D_800ED6A0[6][i];
        if (D_800EC1F8[i] >= 12) {
            a_6a = e6f_6a & 0xFF;
            if (a_6a == 1) {
                if (D_800EB878[15][i] == 0 && D_800ED6A0[15][i] == 0) {
                    D_800ED6A0[15][i] = (e6f_6a & 0xF00) + 1;
                } else if (D_800EB878[15][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 2) {
                if (D_800EB878[15][i] == 0 && D_800ED6A0[15][i] == 0) {
                    D_800ED6A0[15][i] = (e6f_6a & 0xF00) + 2;
                } else if (D_800EB878[15][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 3) {
                if (D_800EB878[16][i] == 0 && D_800ED6A0[16][i] == 0) {
                    D_800ED6A0[16][i] = (e6f_6a & 0xF00) + 1;
                } else if (D_800EB878[16][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 4) {
                if (D_800EB878[16][i] == 0 && D_800ED6A0[16][i] == 0) {
                    D_800ED6A0[16][i] = (e6f_6a & 0xF00) + 2;
                } else if (D_800EB878[16][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 5) {
                if (D_800EB878[17][i] == 0 && D_800ED6A0[17][i] == 0) {
                    D_800ED6A0[17][i] = (e6f_6a & 0xF00) + 1;
                } else if (D_800EB878[17][i] == 1) {
                    goto e6_kill;
                }
            } else if (a_6a == 6) {
                if (D_800EB878[17][i] == 0 && D_800ED6A0[17][i] == 0) {
                    D_800ED6A0[17][i] = (e6f_6a & 0xF00) + 2;
                } else if (D_800EB878[17][i] == 1) {
                e6_kill:
                    D_800ED6A0[6][i] = 0;
                    D_800EB878[6][i] = 1;
                    D_800EC1F8[i] = 0;
                    goto e6_end;
                }
            }
        }
        if (D_800EC1F8[i] < 24) {
            obj = &((E6Obj *)&D_800EEE50)[i].d;
            a_6b = D_800ED6A0[6][i] & 0xFF;
            if (a_6b == 1 || a_6b == 3 || a_6b == 5) {
                T = D_8008C8A0[i].x;
                e6y_6a = D_8008C8A0[i].y;
                e6z_6a = D_8008C8A0[i].z;
            } else {
                T = -D_8008C8A0[other].x;
                e6y_6a = D_8008C8A0[other].y;
                e6z_6a = depth - D_8008C8A0[other].z - 0xB4;
            }
            func_80017E1C(obj, T, e6y_6a, e6z_6a);
            b_6a = D_800EC1F8[i];
            D_800ED718 = 6;
            for (K = 0; K < D_800ED718; K++) {
                e6v_6a = D_800C4CA0[K][b_6a];
                if (e6v_6a != 0xFF) {
                    D_800EB8F8[0].vx = D_800C4C88[K >> 1];
                    D_800EB8F8[0].vy = D_800C4C88[(K >> 1) + 1];
                    D_800EB8F8[0].vz = 0x8C - K * 20;
                    gte_ldv3(&D_800EB8F8[0], &D_800EB8F8[0], &D_800EB8F8[0]);
                    gte_rtpt();
                    gte_stsxy3_ft4(&D_800EC808[D_800EC322][e6v_6a][K]);
                    gte_avsz3();
                    gte_stszotz(&otz);
                    Z = otz;
                    otz >>= 4;
                    if ((u32)otz < 0x400) {
                        r_6a = D_800C4DD0[K] * 1000 / (Z + 0x3E8);
                        e6f_6b = D_800ED6A0[6][i];
                        if ((e6f_6b & 0xF00) == 0x200) {
                            r_6a <<= 1;
                        }
                        T = D_800C4D38[K][b_6a];
                        a_6c = 0x3C5C;
                        c_6a = e6f_6b & 0xFF;
                        if (c_6a >= 3) {
                            if (c_6a < 5) {
                                a_6c = 0x3C9F;
                            } else {
                                a_6c = 0x3CDF;
                            }
                        }
                        D_800EC808[D_800EC322][e6v_6a][K].clut = a_6c;
                        p_6a = &D_800EC808[D_800EC322][e6v_6a][K];
                        px_6a = p_6a->x0;
                        SY = p_6a->y0;
                        D_800EC6F0 = p_6a;
                        ((u32 *)p_6a)[2] = (px_6a - r_6a) + ((SY + r_6a) << 16);
                        ((u32 *)p_6a)[4] = (px_6a - r_6a) + ((SY - r_6a) << 16);
                        ((u32 *)p_6a)[6] = (px_6a + r_6a) + ((SY + r_6a) << 16);
                        ((u32 *)p_6a)[8] = (px_6a + r_6a) + ((SY - r_6a) << 16);
                        D_800EC808[D_800EC322][e6v_6a][K].r0 = T;
                        D_800EC808[D_800EC322][e6v_6a][K].g0 = T;
                        D_800EC808[D_800EC322][e6v_6a][K].b0 = T;
                        setaddr(&D_800EC808[D_800EC322][e6v_6a][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                        setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC808[D_800EC322][e6v_6a][K]);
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
        s32 a_7a;
        s32 g_7a;
        s32 b_7a;
        s32 f_7a;
        s32 x_7a;
        func_80017E1C(obj, D_8008BAC8[other].vx, D_8008BAC8[other].vy,
                      -0x28 - D_8008BAC8[other].vz + depth);
        T = D_800ED774[i];
        if (D_800EDAD0 == 0) {
            T++;
        }
        if (T >= 24) {
            T = 0;
            D_800ED6A0[7][i] = 0;
            D_800EB878[7][i] = 1;
        }
        D_800ED774[i] = T;
        for (K = 0; K < D_800ECF90; K++) {
            D_800EB8F8[K].vx = D_800EBD08[K].vx * T >> 2;
            D_800EB8F8[K].vy = D_800EBD08[K].vy * T >> 2;
            D_800EB8F8[K].vz = D_800EBD08[K].vz * T >> 2;
        }
        D_800EB8F4 = D_800EB8F0;
        for (K = 0; K < D_800ED664; K++) {
            gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
            gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
            gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800EC0E8[D_800EC322][K]);
            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
            gte_rtpt();
            gte_stsxy0(&D_800EC0E8[D_800EC322][K].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a_7a = D_800ED774[i];
                if (a_7a >= 8) {
                    a_7a -= 8;
                    g_7a = 0x28 - (a_7a * 5 >> 1);
                    b_7a = g_7a >> 1;
                    A = 0x9E - (a_7a * 79 >> 3);
                } else {
                    A = 0x9E;
                    g_7a = 0x28;
                    b_7a = 0x14;
                }
                f_7a = D_800ED6A0[7][i];
                if (f_7a == 2) {
                    x_7a = A + (A << 8);
                    B = A << 16;
                } else if (f_7a == 3) {
                    x_7a = A << 8;
                    B = (A << 16) + 1;
                } else {
                    x_7a = A + (g_7a << 8);
                    B = b_7a << 16;
                }
                D_800EC6F0 = &D_800EC0E8[D_800EC322][K];
                A = x_7a + B + 0x2E000000;
                ((PrimWords *)D_800EC6F0)->w[1] = A;
                setaddr(&D_800EC0E8[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800EC0E8[D_800EC322][K]);
            }
            D_800EB8F4 += 26;
        }
    }
    /* Effect 8: 0x800A8050-0x800A8438 */
    if (D_800ED6A0[8][i] != 0) {
        s32 f_8a;
        s32 a_8a;
        func_80017E1C(obj, D_8008BAC8[other].vx, D_8008BAC8[other].vy,
                      -0x28 - D_8008BAC8[other].vz + depth);
        T = D_800EBEA8[i];
        if (D_800EDAD0 == 0) {
            T++;
        }
        if (T >= 24) {
            T = 0;
            D_800ED6A0[8][i] = 0;
            D_800EB878[8][i] = 1;
        }
        D_800EBEA8[i] = T;
        /* Not retail: retail computes t * 3 after the loop-count test (a
         * hoist out of the loop). Written in the loop as vx * (t * 3),
         * fold makes (vx * 3) * t. */
        for (K = 0; K < D_800ED770; K++) {
            f_8a = T * 3;
            D_800EB8F8[K].vx = D_800EC440[K].vx * f_8a >> 4;
            D_800EB8F8[K].vy = D_800EC440[K].vy * f_8a >> 4;
            D_800EB8F8[K].vz = D_800EC440[K].vz * f_8a >> 4;
        }
        D_800EB8F4 = D_800EC1E4;
        for (K = 0; K < D_800EDAF8; K++) {
            gte_ldv0(&D_800EB8F8[D_800EB8F4[0]]);
            gte_ldv1(&D_800EB8F8[D_800EB8F4[1]]);
            gte_ldv2(&D_800EB8F8[D_800EB8F4[2]]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800ECA00[D_800EC322][K]);
            gte_ldv0(&D_800EB8F8[D_800EB8F4[3]]);
            gte_rtpt();
            gte_stsxy0(&D_800ECA00[D_800EC322][K].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                a_8a = D_800EBEA8[i];
                if (a_8a >= 8) {
                    A = 0x80 - (a_8a - 8) * 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                } else {
                    A = 0x2E808080;
                }
                D_800EC6F0 = &D_800ECA00[D_800EC322][K];
                ((PrimWords *)D_800EC6F0)->w[1] = A;
                setaddr(&D_800ECA00[D_800EC322][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECA00[D_800EC322][K]);
            }
            D_800EB8F4 += 26;
        }
    }
    /* Effect 9: 0x800A843C-0x800A8A1C */
    if (D_800ED6A0[9][i] != 0) {
        s32 tm_9a;
        s32 sc_9a;
        s16 px_9a;
        s16 r_9a;
        POLY_FT4 *p_9a;
        if (i == 0) {
            obj = &D_800EEE50;
        } else {
            obj = &D_800EEF90;
        }
        func_80017E1C(obj, 0, 0, 0);
        SZ = 7;
        tm_9a = D_800EDAD4[i];
        for (K = 1; K < 0x30; K++) {
            /* In the loop: loop.c then hoists tm << 8 and its sign (the
             * sra 31 of the divide by 30), as retail does. Set before the
             * loop, the sra stays in the loop. */
            sc_9a = tm_9a << 8;
            if (tm_9a == 0) {
                if (D_800ED3B0[i] == 0) {
                    D_800ED030[i][K].vy = D_800C4E40[K];
                    D_800ED030[i][K].vx = D_800C4DDC[K];
                    D_800ED030[i][K].vz = -D_800C4EA4[K];
                } else {
                    D_800ED030[i][K].vy = D_800C4F6C[K];
                    D_800ED030[i][K].vx = D_800C4F08[K];
                    D_800ED030[i][K].vz = -D_800C4FD0[K];
                }
                D_800ED7B0[i][K].vx = -D_8008C8A0[other].x;
                D_800ED7B0[i][K].vy = (s16)(D_8008C8A0[other].y - 0x78) + K * 10;
                D_800ED7B0[i][K].vz = depth - (D_8008C8A0[other].z - 6);
            }
            if (D_800EDAD0 == 0) {
                D_800ED030[i][K].vy -= 2;
                D_800ED7B0[i][K].vx += D_800ED030[i][K].vx;
                D_800ED7B0[i][K].vy += D_800ED030[i][K].vy;
                D_800ED7B0[i][K].vz += D_800ED030[i][K].vz;
            }
            if (D_800ED7B0[i][K].vy < 0) {
                D_800ED7B0[i][K].vy = 0;
                D_800ED030[i][K].vz >>= 1;
            }
            gte_ldv3(&D_800ED7B0[i][K], &D_800ED7B0[i][K], &D_800ED7B0[i][K]);
            gte_rtpt();
            gte_stsxy3_ft4(&D_800ED720[D_800EC322][1][K]);
            gte_avsz3();
            gte_stszotz(&otz);
            Z = otz;
            px_9a = D_800ED720[D_800EC322][1][K].x0;
            SY = D_800ED720[D_800EC322][1][K].y0;
            otz = Z >> 4;
            if ((u32)otz < 0x400) {
                if (D_800ED3B0[i] != 0) {
                    SZ = D_800C5034[K];
                }
                r_9a = (SZ << 10) / (Z + 0x400);
                p_9a = &D_800ED720[D_800EC322][1][K];
                D_800EC6F0 = p_9a;
                A = 0x100 - sc_9a / 30;
                ((u32 *)p_9a)[2] = (px_9a + r_9a) + ((SY + r_9a) << 16);
                ((u32 *)p_9a)[4] = (px_9a + r_9a) + ((SY - r_9a) << 16);
                ((u32 *)p_9a)[6] = (px_9a - r_9a) + ((SY + r_9a) << 16);
                ((u32 *)p_9a)[8] = (px_9a - r_9a) + ((SY - r_9a) << 16);
                if (D_800EDAD4[i] < K / 2 && D_800ED3B0[i] != 0) {
                    A = A + (A << 8) + (A << 16) + 0x2C000000;
                } else {
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                }
                ((u32 *)D_800EC6F0)[1] = A;
                setaddr(&D_800ED720[D_800EC322][1][K], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED720[D_800EC322][1][K]);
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
        s16 k_10c;
        s16 w_10a;
        s16 n_10a;
        s32 a_10a;
        s32 b_10a;
        s32 c_10a;
        s16 z_10a;
        s16 r_10a;
        s32 c_10b;
        s16 px_10a;
        s32 g_10a;
        s32 y_10a;
        s16 qx_10a;
        s16 qy_10a;
        s16 qx1_10a;
        s16 py_10a;
        POLY_FT4 *p_10a;
        s16 z_10b;
        s16 r_10b;
        s32 c_10c;
        s16 px_10b;
        s32 g_10b;
        s16 py_10b;
        s32 y_10b;
        s16 qx_10b;
        s16 qy_10b;
        s16 qx1_10b;
        POLY_FT4 *p_10b;
        s16 r_10c;
        POLY_FT4 *p_10c;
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
            w_10a = 0x100;
        } else {
            if (D_800ECB48[i] == 0) {
                D_800EC6EC[i] = (D_8008D6B0[i].vx - (s16)D_8008C8A0[other].x) * 800 /
                                (depth - (s16)D_8008C8A0[other].z);
            }
            ty = D_8008C8A0[other].y;
            tx = -D_8008C8A0[other].x - D_800EC6EC[i];
            tz = depth - D_8008C8A0[other].z + 0x320;
            w_10a = 0x100 - D_800ECB48[i] * 52;
            if (w_10a < 0) {
                w_10a = 0;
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
            n_10a = D_800ECBD0 - D_800ECB48[i];
            if (n_10a != 0) {
                if (D_800EDAD0 == 0) {
                    a_10a = (tx - D_800EC6D0[i].vx) / n_10a;
                    b_10a = (ty - D_800EC6D0[i].vy) / n_10a;
                    c_10a = (tz - D_800EC6D0[i].vz) / n_10a;
                    D_800EC6D0[i].vx += a_10a;
                    D_800EC6D0[i].vy += b_10a;
                    D_800EC6D0[i].vz += c_10a;
                }
            } else {
                D_800EC6D0[i].vx = tx;
                D_800EC6D0[i].vy = ty;
                D_800EC6D0[i].vz = tz;
            }
        }
        if (D_800ECF30[i] == 0) {
            for (LIM = 0; LIM < D_800ECBD6; LIM++) {
                if (D_800ECB48[i] == 0) {
                    z_10a = D_800EC6D0[i].vz;
                } else if (D_800ED3B0[i] == 0) {
                    z_10a = D_800EC6D0[i].vz - LIM * (D_800ECB48[i] * 20 + 100);
                } else {
                    z_10a = D_800EC6D0[i].vz - LIM * (D_800ECB48[i] * 40 + 100);
                }
                if (z_10a < D_800ED680[i].vz) {
                    z_10a = D_800ED680[i].vz;
                }
                r_10a = z_10a - D_800ED680[i].vz;
                c_10b = (tx - D_800ED680[i].vx) * r_10a / D_800EC1E0[i];
                px_10a = (r_10a << 8) / D_800EC1E0[i];
                g_10a = (ty - D_800ED680[i].vy) * r_10a / D_800EC1E0[i];
                px_10a += 0xC8;
                y_10a = (tx - D_800ED680[i].vx) * (r_10a + px_10a) / D_800EC1E0[i];
                qx_10a = D_800ED680[i].vx + c_10b;
                qy_10a = D_800ED680[i].vy + g_10a;
                qx1_10a = D_800ED680[i].vx + y_10a;
                py_10a = px_10a;
                if (D_800ED3B0[i] != 0) {
                    py_10a = px_10a * 2;
                }
                if (LIM == 4) {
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
                    D_800EB8F8[0].vx = qx1_10a;
                    D_800EB8F8[0].vy = qy_10a + px_10a;
                    D_800EB8F8[0].vz = z_10a + py_10a;
                    D_800EB8F8[1].vx = qx_10a;
                    D_800EB8F8[1].vy = qy_10a + px_10a;
                    D_800EB8F8[1].vz = z_10a;
                    D_800EB8F8[2].vx = qx1_10a;
                    D_800EB8F8[2].vy = qy_10a - px_10a;
                    D_800EB8F8[2].vz = z_10a + py_10a;
                    D_800EB8F8[3].vx = qx_10a;
                    D_800EB8F8[3].vy = qy_10a - px_10a;
                    D_800EB8F8[3].vz = z_10a;
                }
                if (LIM == 0) {
                    u268 = qx1_10a;
                    u248 = z_10a + py_10a;
                    u238 = z_10a;
                    u250 = qy_10a;
                } else if (LIM == 3) {
                    u260 = qx_10a;
                    u240 = z_10a;
                    u258 = qy_10a;
                }
                if (D_800ED3B0[i] != 0 && LIM == 1) {
                    z_10a += py_10a;
                    u238 = z_10a;
                }
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ED588[D_800EC322][LIM]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ED588[D_800EC322][LIM].x3);
                    if (LIM == 0 || LIM == 4) {
                        A = 0xB2;
                    } else {
                        A = (D_800ECBD6 - LIM) * 5 + 0xA;
                    }
                    A = A * w_10a >> 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    p_10a = &D_800ED588[D_800EC322][LIM];
                    ((u32 *)p_10a)[1] = A;
                    D_800EC6F0 = p_10a;
                    if (D_800ED3B0[i] != 0) {
                        D_800ED588[D_800EC322][LIM].clut = D_800C696C[D_800ECB48[i] & 3];
                    } else {
                        D_800ED588[D_800EC322][LIM].clut = 0x3D1F;
                    }
                    setaddr(&D_800ED588[D_800EC322][LIM], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED588[D_800EC322][LIM]);
                }
            }
        } else {
            for (LIM = 0; LIM < D_800ECBD6; LIM++) {
                if (D_800ECB48[i] == 0) {
                    z_10b = D_800EC6D0[i].vz;
                } else {
                    z_10b = D_800EC6D0[i].vz - LIM * (D_800ECB48[i] * 20 + 100);
                }
                if (z_10b < D_800ED680[i].vz) {
                    z_10b = D_800ED680[i].vz;
                }
                r_10b = z_10b - D_800ED680[i].vz;
                c_10c = (tx - D_800ED680[i].vx) * r_10b / D_800EC1E0[i];
                px_10b = (r_10b << 8) / D_800EC1E0[i];
                g_10b = (ty - D_800ED680[i].vy) * r_10b / D_800EC1E0[i];
                px_10b += 0xC8;
                py_10b = px_10b * 2;
                y_10b = (tx - D_800ED680[i].vx) * (r_10b + py_10b) / D_800EC1E0[i];
                qx_10b = D_800ED680[i].vx + c_10c;
                qy_10b = D_800ED680[i].vy + g_10b;
                qx1_10b = D_800ED680[i].vx + y_10b;
                if (LIM == 4) {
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
                    D_800EB8F8[0].vx = qx1_10b;
                    D_800EB8F8[0].vy = qy_10b + px_10b;
                    D_800EB8F8[0].vz = z_10b + py_10b;
                    D_800EB8F8[1].vx = qx_10b;
                    D_800EB8F8[1].vy = qy_10b + px_10b;
                    D_800EB8F8[1].vz = z_10b;
                    D_800EB8F8[2].vx = qx1_10b;
                    D_800EB8F8[2].vy = qy_10b - px_10b;
                    D_800EB8F8[2].vz = z_10b + py_10b;
                    D_800EB8F8[3].vx = qx_10b;
                    D_800EB8F8[3].vy = qy_10b - px_10b;
                    D_800EB8F8[3].vz = z_10b;
                }
                if (LIM == 0) {
                    u268 = qx1_10b;
                    u248 = z_10b + py_10b;
                    u238 = z_10b;
                    u250 = qy_10b;
                } else if (LIM == 3) {
                    u260 = qx_10b;
                    u240 = z_10b;
                    u258 = qy_10b;
                }
                if (D_800ED3B0[i] != 0 && LIM == 1) {
                    z_10b += py_10b;
                    u238 = z_10b;
                }
                gte_ldv3c(&D_800EB8F8[0]);
                gte_rtpt();
                gte_stsxy3_ft4(&D_800ED690[D_800EC322][LIM]);
                gte_avsz3();
                gte_stszotz(&otz);
                otz >>= 4;
                if ((u32)otz < 0x400) {
                    gte_ldv0(&D_800EB8F8[3]);
                    gte_rtpt();
                    gte_stsxy0(&D_800ED690[D_800EC322][LIM].x3);
                    if (LIM == 0 || LIM == 4) {
                        A = 0xB2;
                    } else {
                        A = (D_800ECBD6 - LIM) * 5 + 0xA;
                    }
                    A = A * w_10a >> 8;
                    A = A + (A << 8) + (A << 16) + 0x2E000000;
                    p_10b = &D_800ED690[D_800EC322][LIM];
                    ((u32 *)p_10b)[1] = A;
                    D_800EC6F0 = p_10b;
                    if (D_800ED3B0[i] != 0) {
                        D_800ED690[D_800EC322][LIM].clut = D_800C6974[D_800ECB48[i] & 3];
                    } else {
                        D_800ED690[D_800EC322][LIM].clut = 0x3D5F;
                    }
                    setaddr(&D_800ED690[D_800EC322][LIM], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                    setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ED690[D_800EC322][LIM]);
                }
            }
        }
        T = 1;
        r_10c = D_800ECB48[i];
        LIM = D_800C5098[r_10c][0];
        for (k_10c = 0; k_10c < LIM; k_10c++) {
            D_800EB8F8[0].vy = D_800C5098[r_10c][T++] + u250 - 0x50;
            if (D_800ED6A0[10][i] == 1) {
                D_800EB8F8[0].vz = D_800C5098[r_10c][T++] + u238;
            } else {
                D_800EB8F8[0].vz = u238 + (D_800C5098[r_10c][T++] * 3 >> 2);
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
            A = (u8)D_800C5098[r_10c][T++];
            A = A * w_10a >> 8;
            if (D_800ED3B0[i] != 0) {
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
            gte_stsxy3_ft4(&D_800ECB90[D_800EC322][k_10c & 3][k_10c >> 2]);
            gte_ldv0(&D_800EB8F8[3]);
            gte_rtpt();
            gte_stsxy0(&D_800ECB90[D_800EC322][k_10c & 3][k_10c >> 2].x3);
            gte_avsz3();
            gte_stszotz(&otz);
            otz >>= 4;
            if ((u32)otz < 0x400) {
                p_10c = &D_800ECB90[D_800EC322][k_10c & 3][k_10c >> 2];
                ((u32 *)p_10c)[1] = A;
                setaddr(&D_800ECB90[D_800EC322][k_10c & 3][k_10c >> 2], getaddr(&D_8005AC80[D_800972FC].unk4[otz]));
                D_800EC6F0 = p_10c;
                setaddr(&D_8005AC80[D_800972FC].unk4[otz], &D_800ECB90[D_800EC322][k_10c & 3][k_10c >> 2]);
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
        s32 e14z_14b;
        s32 a_14a;
        s32 e14len_14b;
        s32 sc_14b;
        s16 e14c2_14a;
        s32 e14col_14c;
        e14idx_14a = D_800972FC + i * 2;
        if (D_800ED6A0[14][i] == 1) {
            D_800C9230[i] = 0;
            D_800ED6A0[14][i] = 2;
        }
        n_14a = D_800C9230[i] - 8;
        if (n_14a > 0) {
            for (k_14a = 0; k_14a < 2; k_14a++) {
                e14len_14a = 0x28;
                if (k_14a == 0) {
                    e14c_14a = ((0x28 - n_14a) << 7) / e14len_14a;
                    D_800ED028.vy = n_14a * 20 + 0xCC;
                    sc_14a = (n_14a << 12) / e14len_14a;
                } else {
                    e14c_14a = (0x28 - n_14a) * 300 / e14len_14a;
                    if (e14c_14a >= 0x100) {
                        e14c_14a = 0xFF;
                    }
                    D_800ED028.vy = n_14a * 10;
                    sc_14a = n_14a * 0xB00 / e14len_14a;
                }
                D_800ED028.vz = 0;
                D_800ED028.vx = 0;
                func_80034DD0(&D_800ED028, &rot);
                D_8008C880.vx = D_8008C880.vy = D_8008C880.vz = sc_14a;
                func_80034460(&rot, &D_8008C880);
                obj->coord2->coord = rot;
                obj->coord2->flg = 0;
                obj->coord2->coord.t[0] = D_8008D6A0[i].vx;
                obj->coord2->coord.t[1] = D_8008D6A0[i].vy;
                obj->coord2->coord.t[2] = D_8008D6A0[i].vz;
                func_800385E0(obj->coord2, &ls);
                func_800388A0(obj->coord2, &ls);
                func_8003682C(&ls);
                for (K = 0; K < 0x1F; K += 3) {
                    gte_ldv3c(&D_800C9660[K]);
                    gte_rtpt();
                    gte_stsxy3c(&ring[K]);
                    gte_stsz3c(&ringxy[K]);
                }
                A = 0x2E000000 | (e14c_14a << 16) | (e14c_14a << 8) | e14c_14a;
                for (K = 0; K < 8; K++) {
                    for (e14m_14a = 0; e14m_14a < 3; e14m_14a++) {
                        p_14a = &D_800C9650[e14idx_14a][K * 3 + e14m_14a];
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
                            func_80035440(p_14a, &D_8005AC80[D_800972FC], otz);
                        }
                    }
                }
                A = 0x26000000 | (e14c_14a << 16) | (e14c_14a << 8) | e14c_14a;
                for (K = 0; K < 8; K++) {
                    e14p3_14a = &D_800C9640[e14idx_14a][K];
                    e14p3_14a->x0 = ring[0].vx;
                    e14p3_14a->y0 = ring[0].vy;
                    e14p3_14a->x1 = ring[K * 4 + 1].vx;
                    e14p3_14a->y1 = ring[K * 4 + 1].vy;
                    e14z_14b = ringxy[0] + ringxy[K * 4 + 1];
                    if (K == 7) {
                        e14p3_14a->x2 = ring[1].vx;
                        e14p3_14a->y2 = ring[1].vy;
                        e14z_14b += ringxy[1];
                    } else {
                        e14p3_14a->x2 = ring[K * 4 + 5].vx;
                        e14p3_14a->y2 = ring[K * 4 + 5].vy;
                        e14z_14b += ringxy[K * 4 + 5];
                    }
                    ((u32 *)e14p3_14a)[1] = A;
                    otz = (e14z_14b >> 6) / 3;
                    if ((u32)otz < 0x400) {
                        func_80035440(e14p3_14a, &D_8005AC80[D_800972FC], otz);
                    }
                }
            }
        }
        a_14a = D_800C9230[i];
        if (a_14a > 0) {
            e14len_14b = 0x30;
            sc_14b = (a_14a << 12) / e14len_14b;
            e14c2_14a = (0x30 - a_14a) * 100 / 0x30;
            D_800ED028.vx = 0;
            D_800ED028.vy = a_14a << 6;
            D_800ED028.vz = 0;
            func_80034DD0(&D_800ED028, &rot);
            D_8008C880.vx = D_8008C880.vy = D_8008C880.vz = sc_14b;
            func_80034460(&rot, &D_8008C880);
            obj->coord2->coord = rot;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = D_8008D6A0[i].vx;
            obj->coord2->coord.t[1] = D_8008D6A0[i].vy;
            obj->coord2->coord.t[2] = D_8008D6A0[i].vz;
            func_800385E0(obj->coord2, &ls);
            func_800388A0(obj->coord2, &ls);
            func_8003682C(&ls);
            e14col_14c = 0x2E000000 | (e14c2_14a << 16) | (e14c2_14a << 8) | e14c2_14a;
            func_800B06F4(D_800C9770, D_800C9650[e14idx_14a] + 24, e14col_14c);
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
        GsDOBJ2 *mdl_15a;
        s16 k_15a;
        s16 t_15a;
        POLY_FT4 *p_15a;
        s16 w_15a;
        s32 sc_15a;
        s32 g_15a;
        s16 r_15a;
        s32 x_15a;
        s32 e15d_15a;
        s32 y_15a;
        s32 a_15a;
        s32 b_15a;
        s32 c_15a;
        N = D_800972FC + i * 2;
        if (D_800ED6A0[15][i] > 0) {
            D_800C9234[i] = 0;
            D_800C9238[i] = i ^ ((D_800ED6A0[15][i] & 0xF) - 1);
            D_800C923C[i] = (D_800ED6A0[15][i] >> 8) + 4;
            D_800ED6A0[15][i] = -1;
        }
        rot = D_800C4770;
        mdl_15a = &((E15Model *)&D_800EEE50)[D_800C9238[i]].obj;
        mdl_15a->coord2->coord = rot;
        mdl_15a->coord2->flg = 0;
        mdl_15a->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C9238[i]].x;
        mdl_15a->coord2->coord.t[1] = (s16)D_8008C8A0[D_800C9238[i]].y;
        mdl_15a->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C9238[i]].z;
        func_800385E0(mdl_15a->coord2, &ls);
        func_800388A0(mdl_15a->coord2, &ls);
        func_8003682C(&ls);
        for (k_15a = 0; k_15a < 30; k_15a++) {
            t_15a = D_800C9234[i] - D_800C697C[k_15a].start;
            if (t_15a >= 0 && t_15a < D_800C697C[k_15a].end) {
                p_15a = &D_800C97F0[N][k_15a];
                do {
                    if (t_15a < D_800C697C[k_15a].fade) {
                        w_15a = 0x80;
                        break;
                    }
                    sc_15a = ((D_800C697C[k_15a].end - t_15a) << 7) / (D_800C697C[k_15a].end - D_800C697C[k_15a].fade);
                    w_15a = sc_15a;
                } while (0);
                v15b.vx = 0;
                v15b.vy = (s8)D_800C697C[k_15a].rise * t_15a;
                v15b.vz = 0;
                gte_ldv0(&v15b);
                gte_rtps();
                gte_stsxy(&v15a);
                gte_stsz(&otz);
                g_15a = otz >> 6;
                if (g_15a >= 11) {
                    g_15a -= 10;
                }
                r_15a = (t_15a + D_800C697C[k_15a].phase) % 8;
                *(u16 *)&p_15a->u0 = D_800C47F8[r_15a][0];
                *(u16 *)&p_15a->u1 = D_800C47F8[r_15a][1];
                *(u16 *)&p_15a->u2 = D_800C47F8[r_15a][2];
                *(u16 *)&p_15a->u3 = D_800C47F8[r_15a][3];
                x_15a = D_800C697C[k_15a].ox * D_800C923C[i] * 125 / (e15d_15a = otz / 4 + 500);
                y_15a = D_800C697C[k_15a].oy * D_800C923C[i] * 125 / e15d_15a;
                a_15a = D_800C697C[k_15a].wtop * D_800C923C[i] * 125 / e15d_15a;
                b_15a = D_800C697C[k_15a].wbot * D_800C923C[i] * 125 / e15d_15a;
                c_15a = D_800C697C[k_15a].h * D_800C923C[i] * 125 / e15d_15a;
                p_15a->x0 = v15a.vx + x_15a - a_15a;
                p_15a->y0 = v15a.vy + y_15a - c_15a;
                p_15a->x1 = v15a.vx + x_15a + a_15a;
                p_15a->y1 = v15a.vy + y_15a - c_15a;
                p_15a->x2 = v15a.vx + x_15a - b_15a;
                p_15a->y2 = v15a.vy + y_15a + c_15a;
                p_15a->x3 = v15a.vx + x_15a + b_15a;
                p_15a->y3 = v15a.vy + y_15a + c_15a;
                ((u32 *)p_15a)[1] = w_15a | (w_15a << 8) | (w_15a << 16) | 0x2E000000;
                if ((u32)g_15a < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g_15a], p_15a);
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
        s16 buf_16a;
        s16 t_16a;
        POLY_FT4 *p_16a;
        s16 w_16a;
        s32 y_16a;
        s16 r_16a;
        s16 r_16b;
        GsDOBJ2 *mdl_16a;
        s32 g_16a;
        s32 a_16a;
        s32 e15d_16a;
        s32 c_16a;
        s32 c_16b;
        s32 f_16a;
        buf_16a = D_800972FC + i * 2;
        if (D_800ED6A0[16][i] > 0) {
            D_800C9240[i] = 0;
            D_800C9244[i] = i ^ ((D_800ED6A0[16][i] & 0xF) - 1);
            D_800C9248[i] = (D_800ED6A0[16][i] >> 8) + 4;
            D_800ED6A0[16][i] = -1;
        }
        for (N = 0; N < 20; N++) {
            t_16a = D_800C9240[i] - D_800C6AE4[N].start;
            if (t_16a >= 0 && t_16a < D_800C6AE4[N].end) {
                p_16a = &D_800C97F0[buf_16a][N];
                w_16a = 0x80;
                if (t_16a >= D_800C6AE4[N].fade) {
                    w_16a = ((D_800C6AE4[N].end - t_16a) << 7) / (D_800C6AE4[N].end - D_800C6AE4[N].fade);
                }
                D_800ED028.vx = 0;
                D_800ED028.vz = 0;
                D_800ED028.vy = D_800C6AE4[N].ang;
                func_80034DD0(&D_800ED028, &rot);
                y_16a = (s16)D_8008C8A0[D_800C9244[i]].y + D_800C6AE4[N].oy * D_800C9248[i] / 4
                    - D_800C6AE4[N].rise * D_800C9248[i] * t_16a / 4;
                if (y_16a < 0) {
                    D_800C9250.vz = D_800C6AE4[N].oz - y_16a / 2;
                    y_16a = 0;
                    r_16a = (t_16a * 7 + D_800C6AE4[N].phase) % 8;
                    *(u16 *)&p_16a->u0 = D_800C47B8[r_16a][0];
                    *(u16 *)&p_16a->u1 = D_800C47B8[r_16a][1];
                    *(u16 *)&p_16a->u2 = D_800C47B8[r_16a][2];
                    *(u16 *)&p_16a->u3 = D_800C47B8[r_16a][3];
                } else {
                    D_800C9250.vz = D_800C6AE4[N].oz;
                    r_16b = (t_16a + D_800C6AE4[N].phase) % 8;
                    *(u16 *)&p_16a->u0 = D_800C47B8[r_16b][2];
                    *(u16 *)&p_16a->u1 = D_800C47B8[r_16b][3];
                    *(u16 *)&p_16a->u2 = D_800C47B8[r_16b][0];
                    *(u16 *)&p_16a->u3 = D_800C47B8[r_16b][1];
                }
                D_800C9250.vx = 0;
                D_800C9250.vy = 0;
                mdl_16a = &((E15Model *)&D_800EEE50)[D_800C9244[i]].obj;
                mdl_16a->coord2->coord = rot;
                mdl_16a->coord2->flg = 0;
                mdl_16a->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C9244[i]].x;
                mdl_16a->coord2->coord.t[1] = y_16a;
                mdl_16a->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C9244[i]].z;
                func_800385E0(mdl_16a->coord2, &ls);
                func_800388A0(mdl_16a->coord2, &ls);
                func_8003682C(&ls);
                gte_ldv0(&D_800C9250);
                gte_rtps();
                gte_stsxy(&v16);
                gte_stsz(&otz);
                g_16a = otz >> 6;
                if (g_16a >= 11) {
                    g_16a -= 10;
                }
                a_16a = D_800C6AE4[N].w * D_800C9248[i] * 125;
                e15d_16a = otz / 4 + 500;
                c_16a = D_800C9248[i] * 2;
                c_16b = D_800C6AE4[N].h * c_16a * 125;
                a_16a /= e15d_16a;
                c_16b /= e15d_16a;
                p_16a->x0 = v16.vx - a_16a;
                p_16a->y0 = v16.vy - c_16b;
                p_16a->x1 = v16.vx + a_16a;
                p_16a->y1 = v16.vy - c_16b;
                p_16a->x2 = v16.vx - a_16a;
                p_16a->y2 = v16.vy;
                p_16a->x3 = v16.vx + a_16a;
                p_16a->y3 = v16.vy;
                f_16a = w_16a;
                ((u32 *)p_16a)[1] = (f_16a << 16) | ((f_16a << 8) | 0x2E000000) | f_16a;
                if ((u32)g_16a < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g_16a], p_16a);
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
        s16 buf_17a;
        s16 n_17a;
        s16 n_17b;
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
        s32 b_17a;
        s32 x_17b;
        buf_17a = D_800972FC + i * 2;
        if (D_800ED6A0[17][i] > 0) {
            D_800C9258[i] = 0;
            D_800C925C[i] = i ^ ((D_800ED6A0[17][i] & 0xF) - 1);
            D_800C9260[i] = (D_800ED6A0[17][i] >> 8) + 4;
            D_800ED6A0[17][i] = -1;
            for (n_17a = 0; n_17a < 8; n_17a++) {
                D_800C9270[i][n_17a] = -1;
            }
        }
        for (SY = 0; SY < 8; SY++) {
            if (D_800C9270[i][SY] != -1) {
                if ((s16)(D_800C9258[i] - D_800C6BFC[D_800C9270[i][SY]].start) >= D_800C6BFC[D_800C9270[i][SY]].end) {
                    D_800C9270[i][SY] = -1;
                }
            }
        }
        if (D_800C6D1C[i] != D_800C9258[i]) {
            for (SY = 0; SY < 24; SY++) {
                if (D_800C9258[i] == D_800C6BFC[SY].start) {
                    for (n_17b = 0; n_17b < 8; n_17b++) {
                        if (D_800C9270[i][n_17b] == -1) {
                            D_800C9270[i][n_17b] = SY;
                            break;
                        }
                    }
                }
            }
        }
        rot = D_800C4770;
        mdl_17a = &((E15Model *)&D_800EEE50)[D_800C925C[i]].obj;
        mdl_17a->coord2->coord = rot;
        mdl_17a->coord2->flg = 0;
        mdl_17a->coord2->coord.t[0] = (s16)D_8008C8A0[D_800C925C[i]].x;
        mdl_17a->coord2->coord.t[1] = (s16)D_8008C8A0[D_800C925C[i]].y;
        mdl_17a->coord2->coord.t[2] = (s16)D_8008C8A0[D_800C925C[i]].z;
        func_800385E0(mdl_17a->coord2, &ls);
        func_800388A0(mdl_17a->coord2, &ls);
        func_8003682C(&ls);
        gte_ldv0(&D_800C6D20);
        gte_rtps();
        gte_stsxy(&v17);
        gte_stsz(&otz);
        g_17a = otz >> 6;
        if (g_17a >= 11) {
            g_17a -= 10;
        }
        for (SY = 0; SY < 8; SY++) {
            if (D_800C9270[i][SY] != -1) {
                e_17a = &D_800C6BFC[D_800C9270[i][SY]];
                t_17a = D_800C9258[i] - e_17a->start;
                w_17a = (e_17a->end - t_17a) * 80 / e_17a->end;
                x_17a = e_17a->ox * D_800C9260[i] * 125 / (e15d_17a = otz / 4 + 500);
                a_17a = e_17a->w * D_800C9260[i] * 125 / e15d_17a;
                y_17a = e_17a->oy * D_800C9260[i] * 125 / e15d_17a;
                c_17a = e_17a->h * D_800C9260[i] * 125 / e15d_17a;
                p_17a = &D_800C97F0[buf_17a][SY];
                p_17a->x0 = v17.vx + x_17a - a_17a;
                p_17a->y0 = v17.vy + y_17a - c_17a;
                p_17a->x1 = v17.vx + x_17a + a_17a;
                p_17a->y1 = v17.vy + y_17a - c_17a;
                p_17a->x2 = v17.vx + x_17a - a_17a;
                p_17a->y2 = v17.vy + y_17a + c_17a;
                p_17a->x3 = v17.vx + x_17a + a_17a;
                p_17a->y3 = v17.vy + y_17a + c_17a;
                r_17a = (t_17a + e_17a->phase) % 5;
                if (e_17a->flip != 0) {
                    *(u16 *)&p_17a->u0 = D_800C4790[r_17a][1];
                    *(u16 *)&p_17a->u1 = D_800C4790[r_17a][3];
                    *(u16 *)&p_17a->u2 = D_800C4790[r_17a][0];
                    *(u16 *)&p_17a->u3 = D_800C4790[r_17a][2];
                } else {
                    *(u16 *)&p_17a->u0 = D_800C4790[r_17a][3];
                    *(u16 *)&p_17a->u1 = D_800C4790[r_17a][1];
                    *(u16 *)&p_17a->u2 = D_800C4790[r_17a][2];
                    *(u16 *)&p_17a->u3 = D_800C4790[r_17a][0];
                }
                b_17a = w_17a;
                x_17b = b_17a << 16;
                x_17b |= (b_17a << 8) | 0x2E000000;
                x_17b |= b_17a;
                ((u32 *)p_17a)[1] = x_17b;
                if ((u32)g_17a < 0x400) {
                    addPrim(&D_8005AC80[D_800972FC].unk4[g_17a], p_17a);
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
