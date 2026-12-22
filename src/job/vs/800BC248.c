#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
    s32 unk1C;
    s32 unk20;
} Struct_800EEDF8;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s32 unk34;
    u8 pad38[8];
} Struct_800EE5B8;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x2C];
} Struct_80091DF8;

typedef struct {
    u8 pad0[4];
    u16 w, h;
    u8 u, pad9, v, padB;
} Row12;

void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, void *arg1, s32 arg2);
void func_800C1184(s32 arg0);
void func_800C4508(void);
void func_800C4680(s32 arg0, s32 arg1);
s32 func_80049D70(void);

extern s32 D_800F0518;
extern s32 D_800EDC00;
extern s32 D_800EDB68[2][2];
extern s32 D_800EDB78;
extern s32 D_800C8D5C[];
extern s32 D_8008D660;
extern Struct_800EEDF8 D_800EEDF8[];
extern s16 D_80084342;
extern GsSPRITE D_80092170[];
extern Row12 D_8009E3BC[];
extern s32 D_800EDB90[2][2];
extern u8 D_8005AC58[][0x14];
extern s16 D_800972FC;
extern s32 D_8008D610[];
extern s32 D_800EDB38[];
extern s32 D_800C7968[];
extern s32 D_800C8D78[];
extern Struct_80091DF8 D_80091DF8[];
extern s32 D_800C8D44[];
extern s32 D_800C8DDC[];
extern s32 D_800EDBA8[][2];
extern s32 D_800C8D94[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800C8DCC[];
extern s32 gBattleCtx[];
extern s32 D_800EDBB8[][5];
extern s32 D_800C8DE4[];
extern s32 D_800EF890[];
extern s32 D_800C8DEC[];
extern s16 D_800EDB7C[];
extern s32 D_800C8DB0[];
extern u16 D_800C8DF4[];
extern s16 D_80092028[];
extern s32 D_800C8DD4[];
extern s32 D_800EDB58;

#ifdef VERSION_JP
#define NAME_X2 0x64
#else
#define NAME_X2 0x94
#endif

/* US 0x800BC248 */
void func_800BC248(void) {
    s32 i;
    s32 s0;
    s32 a;
    s32 b;
    s32 n;
    s32 dmg;
    s32 h;

    if (D_800F0518 < 0) {
        D_800EDC00 |= 3;
        D_800F0518 &= 0x7FFFFFFF;
        a = D_800C8D5C[D_800EDB68[0][D_800EDB78]];
        b = D_800C8D5C[D_800EDB68[1][D_800EDB78]];
        if (b < a) {
            a = b;
        }
        D_8008D660 = a;
        func_800C1184(0);
        D_800EEDF8[0].unk20 = D_800EEDF8[0].unk0;
        D_800EEDF8[1].unk20 = D_800EEDF8[1].unk0;
    }
    if (D_80084342 == 0) {
        s0 = -0x98;
        for (i = 0; i < 2; i++) {
            func_8001E1E8(0, &D_80092170[0], 0, 0);
            D_80092170[0].x = s0;
#ifndef VERSION_JP
            if (i == 1) {
                D_80092170[0].x = s0 - D_8009E3BC[D_800EDB90[1][D_800EDB78] - 1].w;
            }
#endif
            D_80092170[0].y = -0x46;
            D_80092170[0].w = D_8009E3BC[D_800EDB90[i][D_800EDB78] - 1].w;
            D_80092170[0].h = D_8009E3BC[D_800EDB90[i][D_800EDB78] - 1].h;
            D_80092170[0].u += D_8009E3BC[D_800EDB90[i][D_800EDB78] - 1].u;
            D_80092170[0].v += D_8009E3BC[D_800EDB90[i][D_800EDB78] - 1].v;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
            s0 = NAME_X2;
        }
    }
    for (i = 0; i < 2; i++) {
        if (!(D_800EDC00 & D_800C7968[i]) && D_800EDB38[i] != -1
            && D_8008D610[20] == D_800C8D78[D_800EDB68[i ^ 1][D_800EDB78]]) {
            D_800EDC00 &= ~D_800C7968[i];
            D_80091DF8[i].unk20 += D_8008D610[D_800C8D44[i]];
            D_8008D610[D_800C8D44[i]] = 0;
            s0 = func_80049D70() & 1;
            func_800C4680(i, D_800C8DDC[s0]);
            D_800EDBA8[i][0] = D_800C8D94[D_800EDB68[i ^ 1][D_800EDB78]];
            b = D_800EEDF8[i].unk0;
            D_800EE5B8[i].unk34 = D_800EDB38[i];
            D_800EEDF8[i].unk0 -= D_800EDB38[i];
            s0 = D_800EE5B8[0].unkC;
            if (s0 < D_800EE5B8[1].unkC) {
                s0 = D_800EE5B8[1].unkC;
            }
            if (D_800EEDF8[i].unk0 <= 0) {
                D_800EEDF8[i].unk0 = 0;
                dmg = b * 100;
            } else {
                dmg = D_800EDB38[i] * 100;
            }
            D_800EDC00 |= D_800C8DCC[i];
            a = dmg / s0;
            D_800EDB38[i] = a;
            h = D_800EEDF8[0].unk0;
            if (h <= 0) {
                D_800EDBA8[0][0] = 3;
                D_800F0518 = 0x80000006;
                D_800EDC00 &= ~0x4000;
                gBattleCtx[8] = 1;
                /* REFACTOR(weight): dead store. It ends the life of the value
                   in cse2, so that the player-1 block loads unk0 again. */
                h = 0;
            }
            if (D_800EEDF8[1].unk0 <= 0) {
                D_800EDBA8[1][0] = 3;
                D_800F0518 = 0x80000006;
                gBattleCtx[9] = 1;
                if (D_800EEDF8[0].unk0 <= 0) {
                    D_800EDC00 |= 0x8000;
                } else {
                    D_800EDC00 |= 0x4000;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_800EDBB8[i][0] != 7 && D_800EDBB8[i][0] != 10) {
            s0 = D_800EDB68[i][D_800EDB78];
            if (D_8008D610[20] == D_800C8D5C[s0]) {
                if (s0 == 3) {
                    a = func_80049D70() & 1;
                    s0 = D_800C8DE4[a];
                }
                func_800C4680(i, s0);
                if (D_800EDBB8[i][0] == 6) {
                    D_800EF890[i] = D_800C8DEC[i];
                    D_800EDB7C[i] = 0x8003;
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (D_8008D610[20] == D_800C8DB0[n = D_800EDB68[i][D_800EDB78]] && D_800EDB7C[i] == -1) {
            D_800EDB7C[i] = D_800C8DF4[n];
        }
    }
    a = D_800C8D5C[D_800EDB68[0][D_800EDB78]];
    b = D_800C8D5C[D_800EDB68[1][D_800EDB78]];
    if (a < b) {
        a = b;
    }
    if (a < D_8008D610[20] && D_800EDBB8[0][0] == 0 && D_800EDBB8[1][0] == 0
        && D_800EDB38[0] == -1 && D_800EDB38[1] == -1 && D_80092028[5] == 0
        && D_80092028[1] == 0x800) {
        D_800F0518 = 0x80000004;
        D_800EDB68[0][D_800EDB78] = -1;
        D_800EDB68[1][D_800EDB78] = -1;
        if (D_800EDB78 == 1) {
            D_800EDB90[0][0] = -1;
            D_800EDB90[0][1] = -1;
            D_800EDB90[1][0] = -1;
            D_800EDB90[1][1] = -1;
            D_800F0518 = 0x80000003;
        }
        if (D_8008D610[0] <= 0) {
            D_800F0518 = 0x80000006;
            D_800EDC00 &= ~0x4000;
            if (D_800EEDF8[0].unk0 == D_800EEDF8[1].unk0) {
                D_800EDC00 |= 0x8000;
            } else if (D_800EEDF8[1].unk0 < D_800EEDF8[0].unk0) {
                D_800EDC00 |= 0x4000;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if ((D_800EDBB8[i][0] == 7 || D_800EDBB8[i][0] == 10) && D_800EDBB8[i][1] == 10) {
            D_800EF890[i] = D_800C8DD4[i];
        }
    }
    D_8008D610[20]++;
    if (--D_8008D610[0] < 0) {
        D_8008D610[0] = 0;
    }
    if (D_800EDB58 != 0) {
        func_800C4508();
    }
}
