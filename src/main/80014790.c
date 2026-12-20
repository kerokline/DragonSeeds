#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Fade;

typedef struct {
    s32 unk0;
    u8 pad4[8];
    u8 unkC;
    u8 unkD;
    u8 unkE;
} FadePrim;

typedef struct {
    u8 data[20];
} Unk20;

void func_80035360(FadePrim *p, Unk20 *t, s32 arg2);
extern Fade D_8008A750;
extern s32 D_8008A75C;
extern s16 D_8008A756;
extern s32 D_8008A760;
extern FadePrim D_800884F0;
extern s32 D_800884E4;
extern u8 D_800884C0;
extern s32 gPadPaused;
extern u16 D_8008A95C;
extern Unk20 D_8005AC58[];
extern Unk20 D_8005AC80[];
extern Unk20 D_8008A7B0[];
extern Unk20 D_8008A7D8[];

/* US 0x80014790: step the screen fade. The case 1 test of unk6 jumps past
 * the D_8008A756 test after the switch: retail does this jump, and GCC
 * does not find it from an if/else. */
void func_80014790(void) {
    FadePrim *p = &D_800884F0;
    Fade *f = &D_8008A750;

    if (f->unk2 != 0) {
        D_800884E4 = (u8)D_800884E4;
        D_800884F0.unk0 = f->unk8;
        f->unk6 = 1;
        f->unk2 = 0;
        f->unk10 = 1;
    }
    switch (f->unk10) {
    case 0:
        break;
    case 1:
        if (f->unk6 == 0) {
            goto chk;
        }
        if (D_8008A750.unk0 == 0) {
            D_800884C0 = 0;
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                D_800884E4 -= f->unk4;
            }
            if (D_800884E4 <= 0) {
                f->unk10 = 2;
                D_800884E4 = 0;
            }
        } else {
#ifndef VERSION_JP /* JP does not test gPadPaused. */
            if (gPadPaused == 0)
#endif
            {
                D_800884E4 += f->unk4;
            }
            if (D_800884E4 >= 0xFF) {
                f->unk10 = 2;
                D_800884E4 = 0xFF;
            }
        }
        break;
    case 2:
        f->unk6 = 0;
        f->unk10 = 0;
        D_8008A760 = 0;
        break;
    default:
        D_8008A760 = 0;
        break;
    }
    if (D_8008A756 == 0) {
    chk:
        if (D_8008A750.unk0 == 0) {
            return;
        }
    }
    p->unkC = D_800884E4;
    p->unkD = D_800884E4;
    p->unkE = D_800884E4;
    switch (D_8008A75C) {
    case 0:
        func_80035360(p, &D_8005AC58[D_8008A95C], 0);
        break;
    case 1:
        func_80035360(p, &D_8005AC80[D_8008A95C], 0);
        break;
    case 2:
        func_80035360(p, &D_8008A7B0[D_8008A95C], 0);
        break;
    case 3:
        func_80035360(p, &D_8008A7D8[D_8008A95C], 0);
        break;
    }
}
