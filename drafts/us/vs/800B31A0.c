// 377 differences (aligned; loose 219). US func_800B31A0. First: frame 0xB8 not 0xC0, because loop.c does not hoist arg0*2 (timer index) in the two main loops (retail spill slots 0x88 and 0x90); then e2/d-ext swap s1/s2 in loop 1 and the fade value a is in a1, not v0.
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

/* The 10-word primitive of func_800B06F4: tag, code, then 4 vertices of xy and uv. */
typedef struct {
    u32 tag;
    u32 code;
    s16 x0, y0;
    s16 uv0, w0;
    s16 x1, y1;
    s16 uv1, w1;
    s16 x2, y2;
    s16 uv2, w2;
    s16 x3, y3;
    s16 uv3, w3;
} Poly10;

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

/* 18 bytes. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    s16 unkC;
    u16 unkE;
    s16 unk10;
} Struct_800C705C;

/* 16 bytes. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
} Struct_800C6E5C;

typedef struct {
    u16 f0, f1, f2, f3;
} Struct_800C4790;

typedef struct {
    u8 pad[0x34];
    s16 unk34[2];
} Struct_800ED6A0;

/* Store SXY0, SXY1, SXY2 to the xy fields of a 10-word primitive. */
#define gte_stsxy3_p10(r0)                                                    \
    __asm__ volatile("swc2 $12, 8(%0)\n\t"                                    \
                     "swc2 $13, 16(%0)\n\t"                                   \
                     "swc2 $14, 24(%0)"                                       \
                     :                                                        \
                     : "r"(r0)                                                \
                     : "memory")

#define SPAD ((s32 *)0x1F800000)

void func_80034DD0(SVECTOR *arg0, MATRIX *arg1);
void func_80034460(MATRIX *arg0, VECTOR *arg1);
void func_80034430(MATRIX *arg0, VECTOR *arg1);
s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_8003682C(MATRIX *arg0);
void func_800B06F4(SVECTOR *arg0, Poly10 *arg1, s32 arg2);

extern s16 D_800972FC;
extern Struct_8005AC80 D_8005AC80[];
extern Struct_8008D6A0 D_8008D6A0[];
extern VECTOR D_8008C880;
extern SVECTOR D_800ED028;
extern Struct_800EEE50 D_800EEE50[];
extern s16 D_800ECF78[];
extern s16 D_800C92E0[][8];
extern s16 D_800C9300[][8];
extern s16 D_800C70EC[];
extern u16 D_800C70F0[];
extern Struct_800C705C D_800C705C[];
extern Struct_800C6E5C D_800C6E5C[];
extern Struct_800C4790 D_800C4790[];
extern SVECTOR D_800C9368[];
extern SVECTOR D_800C9410;
extern Poly10 *D_800C9400[];
extern Poly10 *D_800C93F0[];
extern Poly10 (*D_800C93E0[])[8];
extern s32 D_800EDAD0;
extern Struct_800ED6A0 D_800ED6A0;
extern Struct_800ED6A0 D_800EB878;

extern SVECTOR D_800C93D8;
extern SVECTOR D_800C93D0;

/* US 0x800B31A0 */
void func_800B31A0(s32 arg0) {
    VECTOR vec;
    MATRIX m;
    MATRIX lw;
    s32 z;
    s32 sz0;
    s32 sz1;
    u16 len;
    s16 idx;
    s16 base;
    SVECTOR *q;
    SVECTOR *q3;
    Struct_800EEE50 *obj;
    s16 i;
    s16 j;
    s16 k;
    u16 kk;
    s16 w;
    s16 d;
    s16 a;
    s32 t;
    s32 col;
    s32 ang;
    s32 w8;
    s32 sc;
    s16 sc2;
    s16 sc3;
    Struct_800C705C *e;
    Struct_800C705C *e2;
    Struct_800C6E5C *f;
    Struct_800C4790 *uv;
    Poly10 *p;
    Struct_8005AC80 *ot;
    s32 *sp;
    s32 *scr;
    s32 tz;
    s32 u3;
    s32 n19;
    s32 n10;
    s32 n9;

    q = (SVECTOR *)0x1F800020;
    scr = (s32 *)0x1F800000;
    idx = D_800972FC + arg0 * 2;
    obj = &D_800EEE50[arg0];
    if (D_800ECF78[arg0] == 0) {
        for (i = 0; i < 8; i++) {
            D_800C92E0[arg0][i] = -1;
        }
        for (i = 0; i < 8; i++) {
            D_800C9300[arg0][i] = -1;
        }
    }
    for (j = 0; j < 8; j++) {
        s16 *pk = &D_800C92E0[arg0][j];
        if (*pk != -1) {
            if (D_800C705C[*pk].unk1 < (s16)(D_800ECF78[arg0] - D_800C705C[*pk].unk0)) {
                *pk = -1;
            }
        }
    }
    if (D_800C70EC[arg0] != D_800ECF78[arg0]) {
        for (j = 0; j < 8; j++) {
            if (D_800ECF78[arg0] == D_800C705C[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (D_800C92E0[arg0][i] == -1) {
                        D_800C92E0[arg0][i] = j;
                        break;
                    }
                }
            } else if (D_800ECF78[arg0] < D_800C705C[j].unk0) {
                break;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        k = D_800C92E0[arg0][j];
        if (k == -1) {
            continue;
        }
        kk = D_800C92E0[arg0][j];
        e = &D_800C705C[k];
        base = j * 8;
        t = (u16)D_800ECF78[arg0] - e->unk0;
        u3 = e->unk3;
        len = e->unk1;
        w = e->unk4;
        if ((s16)t < e->unk2) {
            a = ((s16)t << 7) / e->unk2;
        } else if (u3 < (s16)t) {
            a = ((len - (s16)t) << 7) / (len - u3);
        } else {
            a = 0x80;
        }
        e2 = &D_800C705C[(s16)kk];
        col = 0x2E000000 | (a << 16) | (a << 8) | a;
        D_800ED028.vz = 0;
        D_800ED028.vx = 0;
        D_800ED028.vy = (e2->unkE + t * e2->unkA) & 0xFFF;
        func_80034DD0(&D_800ED028, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = D_8008D6A0[arg0].x;
        obj->coord2->coord.t[1] = D_8008D6A0[arg0].y;
        obj->coord2->coord.t[2] = D_8008D6A0[arg0].z;
        d = t;
        ang = d * e2->unkC + e2->unk10;
        vec.vx = (w / 8 * func_800341A0(ang)) / 4096;
        vec.vy = e2->unk6 + (e2->unk4 * (d * 50)) / 4096;
        vec.vz = (w / 8 * func_800340D0(ang)) / 4096;
        func_80034430(&obj->coord2->coord, &vec);
        sc = e2->unk4 + (e2->unk4 * d) / len;
        D_8008C880.vy = D_8008C880.vx = D_8008C880.vz = sc;
        i = 0;
        func_80034460(&obj->coord2->coord, &D_8008C880);
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        for (i = 0; i < 8; i++) {
            scr[i] = 0;
        }
        for (i = 0; i < 7; i++) {
            gte_ldv0(&D_800C9368[2 * i]);
            gte_rtps();
            gte_stsxy(&D_800C9400[idx][i + base].x0);
            gte_stsz(&z);
            sp = &scr[i];
            tz = z;
            *sp += tz;
            if (i != 0) {
                sp[-1] += tz;
                D_800C9400[idx][i + base - 1].x1 = D_800C9400[idx][i + base].x0;
                D_800C9400[idx][i + base - 1].y1 = D_800C9400[idx][i + base].y0;
            }
            gte_ldv0(&D_800C9368[2 * i - 1]);
            gte_rtps();
            gte_stsxy(&D_800C9400[idx][i + base].x2);
            gte_stsz(&z);
            tz = z;
            *sp += tz;
            if (i != 0) {
                sp[-1] += tz;
                D_800C9400[idx][i + base - 1].x3 = D_800C9400[idx][i + base].x2;
                D_800C9400[idx][i + base - 1].y3 = D_800C9400[idx][i + base].y2;
            }
            D_800C9400[idx][i + base].code = col;
        }
        gte_ldv0(&D_800C93D8);
        gte_rtps();
        gte_stsxy(&D_800C9400[idx][base + 6].x1);
        gte_stsz(&z);
        scr[6] += z;
        gte_ldv0(&D_800C93D0);
        gte_rtps();
        gte_stsxy(&D_800C9400[idx][base + 6].x3);
        gte_stsz(&z);
        scr[6] += z;
        D_800C9400[idx][base + 6].code = col;
        ot = &D_8005AC80[D_800972FC];
        for (i = 0; i < 7; i++) {
            z = scr[i] >> 8;
            if ((u32)z < 0x400) {
                D_800C9400[idx][i + base].tag =
                    (D_800C9400[idx][i + base].tag & 0xFF000000) | (ot->unk4[z] & 0xFFFFFF);
                ot->unk4[z] =
                    (ot->unk4[z] & 0xFF000000) | ((u32)&D_800C9400[idx][i + base] & 0xFFFFFF);
            }
        }
    }
    for (j = 0; j < 8; j++) {
        s16 *pk = &D_800C9300[arg0][j];
        if (*pk != -1) {
            if (!((s16)(D_800ECF78[arg0] - D_800C6E5C[*pk].unk0) < D_800C6E5C[*pk].unk1)) {
                *pk = -1;
            }
        }
    }
    if (D_800C70EC[arg0] != D_800ECF78[arg0]) {
        for (j = 0; j < 0x20; j++) {
            if (D_800ECF78[arg0] == D_800C6E5C[j].unk0) {
                for (i = 0; i < 8; i++) {
                    if (D_800C9300[arg0][i] == -1) {
                        D_800C9300[arg0][i] = j;
                        break;
                    }
                }
            } else if (D_800ECF78[arg0] < D_800C6E5C[j].unk0) {
                break;
            }
        }
    }
    q3 = q + 3;
    for (j = 0; j < 8; j++) {
        k = D_800C9300[arg0][j];
        if (k == -1) {
            continue;
        }
        f = &D_800C6E5C[k];
        D_800ED028.vx = 0;
        D_800ED028.vz = 0;
        i = (u16)D_800ECF78[arg0] - f->unk0;
        sc = ((f->unk1 - i) << 7) / f->unk1;
        D_800ED028.vy = f->unkE;
        func_80034DD0(&D_800ED028, &m);
        obj->coord2->coord = m;
        obj->coord2->flg = 0;
        obj->coord2->coord.t[0] = D_8008D6A0[arg0].x;
        obj->coord2->coord.t[1] = D_8008D6A0[arg0].y;
        obj->coord2->coord.t[2] = D_8008D6A0[arg0].z;
        func_800385E0(obj->coord2, &lw);
        func_800388A0(obj->coord2, &lw);
        func_8003682C(&lw);
        q[0].vx = q[2].vx = f->unk4 / 2;
        q[1].vx = q[3].vx = -f->unk4 / 2;
        q[0].vy = q[1].vy = f->unk8 + f->unk6;
        q[2].vy = q3->vy = f->unk8;
        q[0].vz = q[1].vz = f->unkA;
        q[2].vz = q3->vz = f->unkC;
        gte_ldv3c(q);
        gte_rtpt();
        gte_stsxy3_p10(&D_800C93F0[idx][j]);
        gte_avsz3();
        gte_stsz(&sz0);
        gte_ldv0(q3);
        gte_rtps();
        gte_stsxy(&D_800C93F0[idx][j].x3);
        gte_stsz(&sz1);
        i = (i + f->unk3) % 5;
        uv = &D_800C4790[i];
        p = &D_800C93F0[idx][j];
        p->uv0 = uv->f3;
        p->uv1 = uv->f1;
        p->uv2 = uv->f2;
        p->uv3 = uv->f0;
        sc3 = sc;
        p->code = 0x2E000000 | (sc3 << 16) | (sc3 << 8) | sc3;
        z = (sz0 * 3 + sz1) / 256;
        if ((u32)z < 0x400) {
            p->tag = (p->tag & 0xFF000000) | (D_8005AC80[D_800972FC].unk4[z] & 0xFFFFFF);
            D_8005AC80[D_800972FC].unk4[z] =
                (D_8005AC80[D_800972FC].unk4[z] & 0xFF000000) | ((u32)p & 0xFFFFFF);
        }
    }
    n19 = 0x13;
    for (i = 0; i < 2; i++) {
        d = D_800ECF78[arg0] - D_800C70F0[i];
        if (d >= 0) {
          if (d < 0x13) {
            if (d < (n10 = 10)) {
                sc2 = (d << 12) / n10;
            } else {
                n9 = 9;
                sc2 = ((0x13 - d) << 12) / n9;
            }
            a = ((n19 - d) * 100) / n19;
            col = 0x2E000000 | (a << 16) | (a << 8) | a;
            D_800ED028.vx = 0;
            D_800ED028.vy = d << 5;
            D_800ED028.vz = 0;
            sc3 = (d << 12) / n19;
            func_80034DD0(&D_800ED028, &m);
            obj->coord2->coord = m;
            obj->coord2->flg = 0;
            obj->coord2->coord.t[0] = D_8008D6A0[arg0].x;
            obj->coord2->coord.t[1] = D_8008D6A0[arg0].y;
            obj->coord2->coord.t[2] = D_8008D6A0[arg0].z;
            D_8008C880.vy = sc2;
            D_8008C880.vz = sc3;
            D_8008C880.vx = sc3;
            func_80034460(&obj->coord2->coord, &D_8008C880);
            func_800385E0(obj->coord2, &lw);
            func_800388A0(obj->coord2, &lw);
            func_8003682C(&lw);
            func_800B06F4(&D_800C9410, D_800C93E0[idx][i], col);
        }
        }
    }
    D_800C70EC[arg0] = D_800ECF78[arg0];
    if (D_800EDAD0 == 0) {
        D_800ECF78[arg0]++;
    }
    if (D_800ECF78[arg0] >= 0x25) {
        D_800C70EC[arg0] = -1;
        D_800ED6A0.unk34[arg0] = 0;
        D_800EB878.unk34[arg0] = 1;
    }
}
