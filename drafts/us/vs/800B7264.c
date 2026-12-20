// 256 differences (register cascade), first: frame 0x118 vs 0x120. r5: (s16) u2/u3 stores fixed (2). See 800B7264_i1.c: goto k loop and goto inner 4-loops (retail does not hoist step*2 nor strength-reduce; k and br spilled at 0xE0/0xD8), xy = sxy pointer kept in s7 by retail; that file is 311 by count but structurally closer: frame 0x110, retail has caller-save slots 0xE8-0xF0 for a3=br, t0=0x3E000000, t1=7 across the 7-loop call.
#include "common.h"
#include "gte.h"

#ifndef gte_avsz3
/* AVSZ3 is not in include/gte.h yet: add it there when this matches. */
#define gte_avsz3()                                                           \
    __asm__ volatile("nop\n\t"                                                \
                     "nop\n\t"                                                \
                     "cop2 0x158002D")
#endif

/* PsyQ libgte/libgs/libgpu layouts. */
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

typedef struct {
    u32 unk0;
    GsCOORDINATE2 *coord2;
    u8 pad[0x138];
} Struct_800EEE50;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_8008C8A0;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

typedef struct {
    u8 pad[0x6C];
    s16 unk6C[2];
} Struct_800ED6A0;

extern Struct_800ED6A0 D_800ED6A0;
extern s32 D_800C9328[];
extern Struct_800EEE50 D_800EEE50[];
extern MATRIX D_800C4770;
extern Struct_8008C8A0 D_8008C8A0[];
extern Struct_8005AC80 D_8005AC80[];
extern s16 D_800972FC;
extern s32 D_800EDAD0;

s16 func_800340D0(s32 arg0);
s16 func_800341A0(s32 arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_8003682C(MATRIX *arg0);
void func_80035440(void *arg0, void *arg1, u16 arg2);

/* US 0x800B7264 */
void func_800B7264(s32 arg0) {
    DVECTOR sxy[16];
    s32 z[4];
    MATRIX m;
    POLY_GT4 p;
    SVECTOR sv[4];
    Struct_800EEE50 *obj;
    s32 n;
    s16 br;
    s32 r1;
    s32 r2;
    s32 rr;
    s32 v;
    s32 k;
    s32 i;
    s32 step;
    s32 start;
    s32 ang;
    s16 c;
    s16 s;
    s32 a;
    s32 b;
    s32 col;
    s32 sz;
    s16 e;

    if (D_800ED6A0.unk6C[arg0] > 0) {
        D_800C9328[arg0] = 0;
        D_800ED6A0.unk6C[arg0] = -1;
    }
    obj = &D_800EEE50[arg0];
    obj->coord2->coord = D_800C4770;
    obj->coord2->coord.t[0] = D_8008C8A0[arg0].unk0;
    obj->coord2->coord.t[1] = D_8008C8A0[arg0].unk2;
    obj->coord2->coord.t[2] = D_8008C8A0[arg0].unk4;
    obj->coord2->flg = 0;
    func_800385E0(obj->coord2, &m);
    func_800388A0(obj->coord2, &m);
    func_8003682C(&m);
    p.tag = 0x0C000000;
    *(u32 *)&p.u1 = 0x2880BE;
    *(s16 *)&p.u2 = -0x4077;
    *(s16 *)&p.u3 = -0x404A;
    n = D_800C9328[arg0];
    if (n < 6) {
        br = 0x7F;
        r1 = n * 150;
        r2 = n * 700 / 6;
    } else {
        br = (24 - n) * 127 / 18;
        r2 = (n - 6) * 200 / 18;
        r1 = r2 + 900;
        r2 = r2 + 700;
    }
    v = 0x3F5F0000;
    if (n >= 12) {
        v = 0x3F9F0000;
        if (n >= 18) {
            v = 0x3FDF0000;
        }
    }
    *(u32 *)&p.u0 = v | 0x8082;
    rr = r1 + r2;
    for (k = 0; k < 2; k++) {
        if (k == 0) {
            step = 0x100;
            start = -0x200;
            sv[3].vx = 0;
            sv[2].vx = 0;
            sv[1].vx = 0;
            sv[0].vx = 0;
            for (i = 0; i < 4; i++) {
                ang = step * 2 * i + start;
                c = func_800341A0(ang);
                s = func_800340D0(ang);
                sv[0].vz = rr * c / 4096;
                sv[0].vy = rr * s / 4096;
                sv[1].vz = r1 * c / 4096;
                sv[1].vy = r1 * s / 4096;
                ang = step * (i * 2 + 1) + start;
                c = func_800341A0(ang);
                s = func_800340D0(ang);
                sv[2].vz = rr * c / 4096;
                sv[2].vy = rr * s / 4096;
                sv[3].vz = r1 * c / 4096;
                sv[3].vy = r1 * s / 4096;
                gte_ldv3c(sv);
                gte_rtpt();
                gte_stsxy3c(&sxy[i * 4]);
                gte_avsz3();
                gte_stsz(&z[i]);
                gte_ldv0(&sv[3]);
                gte_rtps();
                gte_stsxy(&sxy[i * 4 + 3]);
            }
        } else {
            step = 0x100;
            start = 0x480;
            sv[3].vy = 0;
            sv[2].vy = 0;
            sv[1].vy = 0;
            sv[0].vy = 0;
            for (i = 0; i < 4; i++) {
                ang = step * 2 * i + start;
                c = func_800341A0(ang);
                s = func_800340D0(ang);
                sv[0].vz = rr * c / 4096;
                sv[0].vx = rr * s / 4096;
                sv[1].vz = r1 * c / 4096;
                sv[1].vx = r1 * s / 4096;
                ang = step * (i * 2 + 1) + start;
                c = func_800341A0(ang);
                s = func_800340D0(ang);
                sv[2].vz = rr * c / 4096;
                sv[2].vx = rr * s / 4096;
                sv[3].vz = r1 * c / 4096;
                sv[3].vx = r1 * s / 4096;
                gte_ldv3c(sv);
                gte_rtpt();
                gte_stsxy3c(&sxy[i * 4]);
                gte_avsz3();
                gte_stsz(&z[i]);
                gte_ldv0(&sv[3]);
                gte_rtps();
                gte_stsxy(&sxy[i * 4 + 3]);
            }
        }
        e = 7;
        for (i = 0; i < 7; i++) {
            p.x0 = sxy[i * 2].vx;
            p.y0 = sxy[i * 2].vy;
            p.x1 = sxy[i * 2 + 2].vx;
            p.y1 = sxy[i * 2 + 2].vy;
            p.x2 = sxy[i * 2 + 1].vx;
            p.y2 = sxy[i * 2 + 1].vy;
            p.x3 = sxy[i * 2 + 3].vx;
            p.y3 = sxy[i * 2 + 3].vy;
            a = i;
            if (i >= 4) {
                a = e - i;
            }
            b = i + 1;
            col = (s16)(br * a / 3);
            col = 0x3E000000 | (col << 16) | (col << 8) | col;
            *(u32 *)&p.r0 = col;
            *(u32 *)&p.r2 = col;
            if (b >= 4) {
                b = e - b;
            }
            col = (s16)(br * b / 3);
            col = 0x3E000000 | (col << 16) | (col << 8) | col;
            *(u32 *)&p.r1 = col;
            *(u32 *)&p.r3 = col;
            sz = z[i >> 1] >> 6;
            if ((u32)sz < 0x400) {
                func_80035440(&p, &D_8005AC80[D_800972FC], sz);
            }
        }
    }
    if (D_800EDAD0 == 0) {
        D_800C9328[arg0]++;
    }
    if (D_800C9328[arg0] >= 25) {
        D_800ED6A0.unk6C[arg0] = 0;
    }
}
