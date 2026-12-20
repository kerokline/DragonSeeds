#include "common.h"

typedef struct {
    u8 data[0x14];
} S8A7B0;

extern s32 gPadPaused;
extern s32 D_800C2548;
extern u8 D_80092248[];
extern s16 D_800972FC;
extern S8A7B0 D_8008A7B0[];
extern u8 D_800AFE20[];
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(u8 *, S8A7B0 *, s32);

/* US 0x8009F30C (JOB/DM.X) */
void func_8009F30C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx;

#ifdef VERSION_JP
    if (arg0 != 0) { /* JP does not test gPadPaused. */
#else
    if (arg0 != 0 && gPadPaused == 0) {
#endif
        idx = D_800C2548;
    } else {
        idx = 2;
    }
    func_8001AE4C(6, 0, 0x340, 0, 0, arg1, arg2 - 8, 0x50, 0x10, 0x50, 0x60, 0x3A0, 0x1E1);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, arg1, arg2 + 0x10 + arg3 * 32, 0x50, 0x10, 0x50, 0x70, 0x3A0, 0x1E1);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    if (arg3 == 0) {
        func_8001AE4C(6, 0, 0x340, 0, 0x50000000, arg1, arg2, 8, 0x18, 0xB0, 0, 0x3A0, D_800AFE20[idx] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x340, 0, 0x40000000, arg1 + 0x48, arg2, 8, 0x18, 0xB0, 0x18, 0x3A0, D_800AFE20[idx] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    } else {
        func_8001AE4C(6, 0, 0x340, 0, 0x50000000, arg1, arg2, 8, 0x38, 0xA0, 0, 0x3A0, D_800AFE20[idx] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x340, 0, 0x40000000, arg1 + 0x48, arg2, 8, 0x38, 0xA8, 0, 0x3A0, D_800AFE20[idx] + 0x1E2);
        func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    }
}
