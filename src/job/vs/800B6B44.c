#include "common.h"
#include "gte.h"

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
    u32 unk0;
    GsCOORDINATE2 *coord2;
    u8 pad[0x138];
} Struct_800EEE50;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u16 unkA;
} Struct_800C49C4;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Struct_800C4844;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_8008D6A0;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_8005AC80;

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);
void func_80035440(void *arg0, void *arg1, u16 arg2);
void func_8003682C(MATRIX *arg0);
void func_800385E0(GsCOORDINATE2 *arg0, MATRIX *arg1);
void func_800388A0(GsCOORDINATE2 *arg0, MATRIX *arg1);
s32 func_80049D70(void);

extern Struct_8005AC80 gOt1[];
extern Struct_8008D6A0 gModelGroundPos[];
extern s16 D_800972FC;
extern u16 gFxAuraType[];
extern MATRIX D_800C4770;
extern Struct_800C4844 D_800C4844[][16];
extern Struct_800C49C4 D_800C49C4[];
extern s16 D_800C78EC[];
extern s32 D_800C78F4[];
extern POLY_FT4 D_800CB820[];
extern s32 gFxPaused;
extern Struct_800EEE50 D_800EEE50[];
extern s32 gBattlePhase;

/* US 0x800B6B44 */
void Fx_DrawAuraMotes(s16 arg0) {
    DVECTOR sxy;
    MATRIX tmp;
    MATRIX m;
    SVECTOR v;
    s32 sz;
    POLY_FT4 *p;
    Struct_800EEE50 *obj;
    Struct_800C49C4 *src;
    s32 a;
    s32 n;
    Struct_800C49C4 *tbl;
    s16 i;
    s16 j;
    s16 ang;
    u16 w;
    s16 b;
    u32 c;
    u32 t;
    s32 r;

    D_800C78F4[arg0] = (D_800C78F4[arg0] + 1) & 0xFFF;
    obj = &D_800EEE50[arg0];
    tmp = D_800C4770;
    obj->coord2->coord = tmp;
    obj->coord2->flg = 0;
    func_800385E0(obj->coord2, &m);
    func_800388A0(obj->coord2, &m);
    func_8003682C(&m);
    p = &D_800CB820[arg0];
    p->tag = 0x09000000;
    p->code = 0x2E;
    w = gFxAuraType[arg0] - 1;
    if (w >= 3) {
        w = 0;
    }
    n = D_800C78EC[(s16)w];
    tbl = D_800C49C4;
    src = &tbl[n];
    *(u32 *)&p->u0 = src->unk0;
    *(u32 *)&p->u1 = src->unk4;
    *(u16 *)&p->u2 = src->unk8;
    *(u16 *)&p->u3 = src->unkA;
    for (i = 0; i < 16; i++) {
        if (D_800C4844[arg0][i].unk4 >= 1000) {
            if (func_80049D70() & 0xF) {
                continue;
            }
            D_800C4844[arg0][i].unk0 = func_80049D70();
            D_800C4844[arg0][i].unk8 = (func_80049D70() % 48 + 24) << 8;
            D_800C4844[arg0][i].unk4 = 0;
            D_800C4844[arg0][i].unk2 = gModelGroundPos[arg0].unk0 + (func_80049D70() & 0x3FF) - 0x200;
            D_800C4844[arg0][i].unk6 = gModelGroundPos[arg0].unk4 + (func_80049D70() & 0x3FF) - 0x200;
            D_800C4844[arg0][i].unkA = func_80049D70() % 4 + 1;
        }
        a = D_800C4844[arg0][i].unk0;
        ang = D_800C4844[arg0][i].unk0;
        v.vx = D_800C4844[arg0][i].unk2 + func_800340D0(a << 6) / 32;
        v.vy = D_800C4844[arg0][i].unk4;
        v.vz = D_800C4844[arg0][i].unk6 + func_800341A0(a << 5) / 32;
        b = D_800C4844[arg0][i].unk4;
        if (b < 0x80) {
            c = b * 2;
        } else if (b < 0x259) {
            c = 0xFF;
        } else {
            c = (1000 - b) * 255 / 400;
        }
        gte_ldv0(&v);
        gte_rtps();
        gte_stsxy(&sxy);
        gte_stsz(&sz);
        w = D_800C4844[arg0][i].unkA;
        p->x0 = sxy.vx;
        p->y0 = sxy.vy;
        p->x1 = sxy.vx + w;
        p->y1 = sxy.vy;
        p->x2 = sxy.vx;
        p->y2 = sxy.vy + w;
        p->x3 = sxy.vx + w;
        p->y3 = sxy.vy + w;
        *(u32 *)&p->r0 = 0x2E000000 | (c << 16) | (c << 8) | c;
        sz >>= 6;
        if ((u32)sz < 0x400) {
            func_80035440(p, &gOt1[D_800972FC], sz);
        }
        for (j = 0; j < 4; j++) {
            r = func_800340D0((ang << 6) - j * 8);
            v.vx = D_800C4844[arg0][i].unk2 + r / 32;
            v.vy = D_800C4844[arg0][i].unk4 - (j + 1) * 20;
            v.vz = D_800C4844[arg0][i].unk6 + func_800341A0((ang << 5) - j * 8) / 32;
            gte_ldv0(&v);
            gte_rtps();
            gte_stsxy(&sxy);
            gte_stsz(&sz);
            w = D_800C4844[arg0][i].unkA;
            p->x0 = sxy.vx;
            p->y0 = sxy.vy;
            p->x1 = sxy.vx + w;
            p->y1 = sxy.vy;
            p->x2 = sxy.vx;
            p->y2 = sxy.vy + w;
            p->x3 = sxy.vx + w;
            p->y3 = sxy.vy + w;
            t = c >> (j + 1);
            *(u32 *)&p->r0 = 0x2E000000 | (t << 16) | (t << 8) | t;
            sz >>= 6;
            if ((u32)sz < 0x400) {
                func_80035440(p, &gOt1[D_800972FC], sz);
            }
        }
#ifdef VERSION_JP
        if ((*(u16 *)&gBattlePhase & 0xF) != 7) {
#else
        if ((gBattlePhase & 0xF) != 7 && gFxPaused == 0) {
#endif
            D_800C4844[arg0][i].unk8 += 0x180;
            D_800C4844[arg0][i].unk4 += D_800C4844[arg0][i].unk8 >> 8;
            D_800C4844[arg0][i].unk0++;
        }
    }
}
