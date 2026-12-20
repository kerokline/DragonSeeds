#include "common.h"

void func_80018E8C(void);
s32 func_80049D70(void);
void func_800BFDC8(void);
void func_800BFEB8(void);
void func_800BFFF4(void);
void func_800C0264(void);
void func_800C0508(void);
void func_800C0EF4(void);
void func_800C1464(void);
void func_800C1594(void);
void func_800C276C(void);
void func_800C3218(void);
void func_800C3E58(void);
void func_800C409C(void);

extern s32 gPadPaused;
extern s16 gBattleSetup[];
extern s32 D_800884A4;
extern s16 D_8008A782;
extern s32 gPadPressed;
extern void (*D_800C793C[])(void);
extern s32 D_800EDB18;
extern s32 D_800EDC00;
extern void (*D_800EF0EC)(void);
extern s32 D_800EF890[];
extern s32 D_800F0518;
extern s32 D_800F0570;
extern s32 D_800FBA08;
extern s32 D_800FBA30;

/* US 0x800B9644. The volatile store keeps a store that retail has and that
   GCC deletes as dead. `*(T + i)`, not `T[i]`: the `T[i]` form loads the
   table address first. */
void func_800B9644(void) {
#ifndef VERSION_JP
    s32 a;
    s32 b;
    s32 t;
    s32 c;
#endif

    D_800EF890[0] = -1;
    D_800EF890[1] = -1;
    if (gBattleSetup[0] != 0) {
        gBattleSetup[0] = 0;
        D_8008A782 = 0;
        D_800F0518 = 0x80000000;
    }
#ifndef VERSION_JP
    c = gPadPressed;
    D_800F0570 = c;
    switch (gBattleSetup[1]) {
    case 0:
    case 1:
        D_800F0570 = c & 0xFFFF;
        break;
    case 3:
        D_800F0570 = 0;
        break;
    }
    if (gPadPaused != 0) {
        if (D_800FBA08 == -1) {
            a = D_800F0518;
            D_800F0518 = 0x80000008;
            b = D_800EDB18;
            D_800EDB18 = 0;
            t = D_800EDC00 | 0x100000;
            *(volatile s32 *)&D_800EDC00 = t;
            t &= ~1;
            t &= ~2;
            D_800EDC00 = t;
            D_800FBA08 = a;
            D_800FBA30 = b;
        }
    } else {
        c = D_800FBA08;
        if (c != -1) {
            D_800F0518 = c;
            D_800FBA08 = -1;
            D_800EDC00 &= ~0x100000;
            if ((u16)c != 7) {
                D_800EDC00 |= 3;
                D_800EDB18 = D_800FBA30;
            }
        }
    }
#endif
    D_800EF0EC = *(D_800C793C + D_800F0518);
    D_800EF0EC();
    if (D_800EDC00 & 0x10000) {
        func_800C1594();
        func_800C1464();
        func_800C0264();
        if (D_800884A4 != 0) {
            if (D_800EDC00 & 0x02000000) {
                func_800C276C();
            }
            func_800C3E58();
        }
#ifndef VERSION_JP
        if (!(D_800EDC00 & 0x100000))
#endif
        {
            func_800C3218();
            func_800C0EF4();
            func_800C0508();
            func_800C409C();
        }
        func_800BFFF4();
        func_800BFDC8();
        if (D_800EDC00 & 0x01000000) {
            func_800BFEB8();
        }
    }
    func_80049D70();
    func_80018E8C();
}
