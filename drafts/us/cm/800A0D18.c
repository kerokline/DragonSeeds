/* CM 0x800A0D18 near miss: 75 diffs (556 vs 560). Switches match. First diff: selection loop keeps &D_800A815C[i+4] in s0 across calls and hoists 0x1E0 into fp; retail recomputes base+off after each call. Last loop: retail computes (0x60 - 0x10) from a spilled y each outer pass; ours folds to 80. */
#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A76C_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} D_800A815C_t;

typedef struct {
    u8 unk0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0xD];
} D_80092170_t;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A76C_t D_8008A76C;
extern s32 D_800A8518;
extern s32 D_800A8480;
extern s16 D_8008A756;
extern s32 D_8008A938;
extern s32 gPad2Pressed;
extern s32 D_8009385C;
extern s8 D_800884C0;
extern s32 gMode;
extern s32 gDmModeState;
extern s32 D_800A8430;
extern D_800A815C_t D_800A815C[];
extern D_80092170_t D_80092170[];
extern s16 D_800972FC;
extern D_8008A7B0_t D_8008A7B0[];
extern D_8008A7B0_t D_8008A7D8[];
extern s32 gPadPaused;
extern s32 D_800A8458;
extern s16 D_800A80B0[];

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A09E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A0D18 (JOB/CM.X) */
void func_800A0D18(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 xx;
    s32 y;
    u8 c;

    if (D_8008A76C.unk2 != 0) {
        D_800A8518 = 0;
        D_800A8480 = 0;
        D_8008A76C.unk2 = 0;
    }
    switch (D_800A8480) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8480++;
        goto common;
    case 2:
        D_800A8480++;
    case 3:
        if ((D_8008A938 & 0x5000) || (gPad2Pressed & 0x5000)) {
            func_8001A6DC(0);
            D_800A8518 = (D_800A8518 + 1) & 1;
        } else if ((D_8008A938 & 0x40) || (gPad2Pressed & 0x40)) {
            func_8001A6DC(1);
            D_800A8480++;
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        if (D_800A8518 != 0) {
            func_8001A840(1, 0, 0x10E, 0x1E);
        }
        D_800A8480++;
    case 1:
    case 5:
    common:
        if (D_8008A756 == 0) {
            D_800A8480++;
        }
        break;
    default:
        if (D_800A8518 == 0) {
            *(s32 *)&D_8008A76C = 0x10001;
        } else {
            D_8009385C = 1;
            D_800884C0 = 1;
            gMode = 0x10002;
            gDmModeState = 0;
        }
        break;
    }
    switch (D_800A8430) {
    case 0:
        k = 7;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k].unk0, D_800A815C[k].unk2, D_800A815C[k].unk4,
                      D_800A815C[k].unk6, D_800A815C[k].unk8, D_800A815C[k].unkA, 0x3B0, 0x1E1);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k + 1].unk0 + 0xA0, D_800A815C[k + 1].unk2,
                      D_800A815C[k + 1].unk4, D_800A815C[k + 1].unk6, D_800A815C[k + 1].unk8,
                      D_800A815C[k + 1].unkA, 0x3B0, 0x1E2);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    case 1:
        k = 7;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k + 1].unk0, D_800A815C[k + 1].unk2,
                      D_800A815C[k + 1].unk4, D_800A815C[k + 1].unk6, D_800A815C[k + 1].unk8,
                      D_800A815C[k + 1].unkA, 0x3B0, 0x1E2);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k].unk0 + 0xA0, D_800A815C[k].unk2, D_800A815C[k].unk4,
                      D_800A815C[k].unk6, D_800A815C[k].unk8, D_800A815C[k].unkA, 0x3B0, 0x1E1);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    default:
        k = 9;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k].unk0, D_800A815C[k].unk2, D_800A815C[k].unk4,
                      D_800A815C[k].unk6, D_800A815C[k].unk8, D_800A815C[k].unkA, 0x3B0, 0x1E3);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    }
    if (gPadPaused == 0) {
        D_800A8458++;
    }
    if (D_800A8458 >= 14) {
        D_800A8458 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (i == D_800A8518) {
            func_800A09E0(1, D_800A815C[i + 4].unk0, D_800A815C[i + 4].unk2, D_800A815C[i + 4].unkC);
        } else {
            func_800A09E0(0, D_800A815C[i + 4].unk0, D_800A815C[i + 4].unk2, D_800A815C[i + 4].unkC);
        }
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[i + 4].unk0, D_800A815C[i + 4].unk2,
                      D_800A815C[i + 4].unk4, D_800A815C[i + 4].unk6, D_800A815C[i + 4].unk8,
                      D_800A815C[i + 4].unkA, 0x3B0, 0x1E0);
        if (i == D_800A8518) {
            c = 0xA0;
        } else {
            c = 0x30;
        }
        D_80092170[6].unk16 = c;
        D_80092170[6].unk15 = c;
        D_80092170[6].unk14 = c;
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0, D_800A815C[i + 4].unk0, D_800A815C[i + 4].unk2,
                      D_800A815C[i + 4].unk4, D_800A815C[i + 4].unk6, D_800A815C[i + 4].unk8,
                      D_800A815C[i + 4].unkA, 0x3B0, 0x1E0);
        D_80092170[6].unk16 = 0x40;
        D_80092170[6].unk15 = 0x40;
        D_80092170[6].unk14 = 0x40;
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    }
    y = 0x60;
    for (i = 0; i < 2; i++) {
        func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        func_8001B490(i + 0x5B7, i * 0xA0 + 0x10, 0x50, 3);
        for (j = 0, xx = 8; j < 15; j++) {
            func_8001B490(D_800A80B0[j], (s16)(i * 0xA0 + 0x10) + xx, y - 0x10, 3);
            xx += 8;
        }
    }
    func_800A09E0(1, 0x20, 0x10, 1);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0, 0x3A0, 0x1E0);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_80092170[9], &D_8008A7D8[D_800972FC], 1);
}
