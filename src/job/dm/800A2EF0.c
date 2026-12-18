#include "common.h"

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    u8 unkE;
    u8 unkF;
} S2170;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} S0AF4;

typedef struct {
    u8 data[0x14];
} S5AC58;

extern S2170 D_80092170;
extern S0AF4 D_800B0AF4[];
extern S5AC58 D_8005AC58[];
extern s16 D_800972FC;
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001B324(s32 *, s32 *);
void func_80035610(S2170 *, S5AC58 *, s32);

/* US 0x800A2EF0 (JOB/DM.X) */
void func_800A2EF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 digits[8];
    s32 n;
    s32 lim;
    s32 k;

    func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    n = arg0;
    func_8001B324(&n, digits);
    lim = 8 - arg3;
    if (lim > 0) {
        for (n = 0; n < lim; n++) {
            digits[n] = 0;
        }
    }
    for (n = lim, k = 0; n < 8; n++, k++) {
        if (n == 0 && digits[0] == 0) {
            continue;
        }
        if (n == 1 && digits[1] == 0 && digits[0] == 0) {
            continue;
        }
        if (n == 2 && digits[2] == 0 && digits[1] == 0 && digits[0] == 0) {
            continue;
        }
        if (n == 3 && digits[3] == 0 && digits[2] == 0 && digits[1] == 0) {
            continue;
        }
        if (n == 4 && digits[4] == 0 && digits[3] == 0 && digits[2] == 0 && digits[1] == 0 && digits[0] == 0) {
            continue;
        }
        if (n == 5 && digits[5] == 0 && digits[4] == 0 && digits[3] == 0 && digits[2] == 0 && digits[1] == 0 && digits[0] == 0) {
            continue;
        }
        if (n == 6 && digits[6] == 0 && digits[5] == 0 && digits[4] == 0 && digits[3] == 0 && digits[2] == 0 && digits[1] == 0 && digits[0] == 0) {
            continue;
        }
        D_80092170.unk4 = arg1 - 0xA0 + k * 8;
        D_80092170.unk6 = arg2 - 0x78;
        D_80092170.unkE = D_800B0AF4[digits[n]].unk0;
        D_80092170.unkF = D_800B0AF4[digits[n]].unk2;
        func_80035610(&D_80092170, &D_8005AC58[D_800972FC], 3);
    }
}
