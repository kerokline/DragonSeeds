// 77 aligned (sdiff) with q = &D_8010DAE0 set at the outer body top and again before func_800C3EE0 (base form: 84). First: +0x2A0 retail sets s6 = &D_8010DAE0 at the outer-loop top (inner preheader), and keeps %hi(D_8010D34C)/&D_800F8920 inside the inner loop (loop.c: not desirable). In base, &DAE0 is also not desirable (life 2, savings 2, 52 insns); a pointer local q is hoisted out of the outer loop unless set twice. Variants in c42/ (g* goto inner loop: worse; h* pointer local; basee/h2e D_8010DAE4 symbol: worse).
#include "sm.h"

void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_8001B490(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_800C3EE0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 func_800D701C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

extern u8 gWeaponShopSale;
extern u8 D_800F874D;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern UnkDAE0 D_8010DAE0;
extern s16 D_8010DAE4;
extern s16 D_8010DAFC;
extern Unk24 D_8010DAF8;
extern Unk24 D_8010D328;
extern s16 D_8010D2C8[];
extern s16 D_8010D2D0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[];
extern s16 D_800F6E2C[][12];
extern s16 D_800F778C[][12];
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];

/* US 0x800C4228 */
void WeaponShop_DrawStock(s32 arg0) {
    Unk24 p;
    float scale;
    UnkDAE0 *r;
    UnkDAE0 *q;
    s16 i;
    s16 j;
    s32 idx;

    scale = 1.0f;
    if (gWeaponShopSale != 0) {
        scale = 0.8f;
    }
    D_8010DAE0.unkD = 0x32;
    D_8010DAE0.unkC = 0;
    D_8010DAE0.unkE = 0x96;
    D_8010DAE0.unk4 = func_800D701C(arg0, 0, D_8010D322, -0x90);
    func_800D6FCC(&p, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    p.unkE = 0x90;
    p.unk8 = 0x48;
    p.unkA = 0x10;
    p.unk6 = -0x60;
    D_8010DAFC = p.unk4 = D_8010DAE0.unk4 + 0x28;
    p.unkF = (D_800F874D & 1) * 32 + 0x60;
    func_80035E30(&p, D_8008A7B0[D_800972FC], 1);
    p.unkE = -0x10 - (D_8010D34C & 1) * 16;
    if (D_8010D34C == 0) {
        p.unkF = 0x40;
    } else {
        p.unkF = 0x50;
    }
    p.unk8 = 0x10;
    p.unkA = 0x10;
    p.unk4 = D_8010DAE0.unk4 + 0x68;
    func_80035E30(&p, D_8008A7B0[D_800972FC], 1);
    func_800D6FCC(&D_8010DAF8, 0, 0x1E, 0xB0, 0x38, 0x390, 0x1E5);
    D_8010DAF8.unk8 = 0x50;
    D_8010DAF8.unkA = 0x10;
    D_8010DAF8.unk6 = -0x60;
    func_80035E30(&D_8010DAF8, D_8008A7B0[D_800972FC], 1);
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (D_800F874D & 1) {
        case 0:
            for (i = 0; i < D_8010D2C8[D_8010D34C] + 2; i++) {
                q = &D_8010DAE0;
                for (j = 0; j < 12; j++) {
                    func_8001B490(D_800F6E2C[idx = (D_800F8750[D_8010D34C][i] + D_800F8920[D_8010D34C]) * 2][j],
                                  q->unk4 + (j * 8 + 0xA4), i * 16 + 0x28, 0x20001);
                }
                q = &D_8010DAE0;
                func_800C3EE0(D_800F7EDC[idx = (D_800F8750[D_8010D34C][i] + D_800F8920[D_8010D34C]) * 2][0] * scale,
                              (s16)(D_8010DAE0.unk4 + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
        case 1:
            for (i = 0; i < D_8010D2D0[D_8010D34C] + 1; i++) {
                q = &D_8010DAE0;
                for (j = 0; j < 12; j++) {
                    func_8001B490(D_800F778C[idx = (D_800F8768[D_8010D34C][i] + D_800F8920[D_8010D34C + 3]) * 2][j],
                                  q->unk4 + (j * 8 + 0xA4), i * 16 + 0x28, 0x20001);
                }
                q = &D_8010DAE0;
                func_800C3EE0(D_800F8398[idx = (D_800F8768[D_8010D34C][i] + D_800F8920[D_8010D34C + 3]) * 2][0] * scale,
                              (s16)(D_8010DAE0.unk4 + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
    }
    r = &D_8010DAE0;
    r->unk6 = -0x58;
    r->unk8 = 0xA0;
    r->unkA = 0x88;
    func_80035360(r, D_8008A7D8[D_800972FC], 0);
    r->unk4 = D_8010D328.unk4 = func_800D701C(arg0, 1, D_8010D322, 0x28);
    func_80035E30(&D_8010D328, D_8008A7B0[D_800972FC], 1);
    r->unk6 = -0x48;
    r->unkA = 0x68;
    r->unk8 = 0x68;
    func_80035360(r, D_8008A7D8[D_800972FC], 0);
}
