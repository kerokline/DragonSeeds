#include "common.h"

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern s32 D_800A8B38;
extern u8 D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t D_8008A7B0[];
extern u8 D_800A8A74[];

void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);

/* US 0x800A4B60 (JOB/TM.X) */
void func_800A4B60(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 k;

    if (arg0 != 0) {
        k = D_800A8B38;
    } else {
        k = 2;
    }
    func_8001AE4C(6, 0, 0x340, 0, 0, arg1, arg2 - 8, 0x50, 0x10, 0x50, 0x60, 0x3A0, 0x1E1);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, arg1, arg2 + 0x10 + arg3 * 32, 0x50, 0x10, 0x50, 0x70, 0x3A0,
                  0x1E1);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    if (arg3 == 0) {
        func_8001AE4C(6, 0, 0x340, 0, 0x50000000, arg1, arg2, 8, 0x18, 0xB0, 0, 0x3A0,
                      D_800A8A74[k] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x340, 0, 0x40000000, arg1 + 0x48, arg2, 8, 0x18, 0xB0, 0x18, 0x3A0,
                      D_800A8A74[k] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    } else {
        func_8001AE4C(6, 0, 0x340, 0, 0x50000000, arg1, arg2, 8, 0x38, 0xA0, 0, 0x3A0,
                      D_800A8A74[k] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x340, 0, 0x40000000, arg1 + 0x48, arg2, 8, 0x38, 0xA8, 0, 0x3A0,
                      D_800A8A74[k] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    }
}
