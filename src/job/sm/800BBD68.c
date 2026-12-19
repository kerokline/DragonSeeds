#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 D_8008A774;
extern Unk24 D_80092224;
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800BBD68 */
void func_800BBD68(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 f;

    switch (arg0) {
    case 0:
        arg1 += 0x78;
        arg2 += 0x30;
        f = (D_8008A774 >> 1) % 6;
        for (i = 0; i < 3; i++) {
            func_8001AE4C(5, 0, 0x280, 0xA0, 0x40000000, arg1 + i * 32, arg2 + ((i + 1) & 1) * 8,
                          0x18, 0x18, f * 0x18, 0xA0, 0x3A0, 0x1E6);
            func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
            f++;
            f &= 7;
        }
        func_8001AE4C(5, 0, 0x280, 0xA0, 0, arg1 + 8, arg2 + 0x20, 8, 0x38, 0, 0xB8, 0x3A0, 0x1E7);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x280, 0xA0, 0, arg1 + 0x20, arg2 + 0x18, 0x18, 0x40, 8, 0xB8, 0x3A0, 0x1E7);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x280, 0xA0, 0, arg1 + 0x48, arg2 + 0x20, 0x10, 0x38, 0x20, 0xB8, 0x3A0, 0x1E7);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x280, 0xA0, 0, arg1, arg2 + 0x50, 0x58, 0x28, 0x30, 0xB8, 0x3A0, 0x1E8);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        break;
    case 1:
        arg1 += 0x80;
        arg2 += 0x18;
        func_8001AE4C(5, 0, 0x300, 0, 0, arg1, arg2, 0xB0, 0x10, 0, 0x98, 0x3B0, 0x1E0);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0, arg1, arg2 + 0x78, 0xB0, 0x10, 0, 0x88, 0x3B0, 0x1E0);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0, arg1 + 0xA8, arg2 + 0x10, 8, 0x68, 0xB0, 0, 0x3B0, 0x1E0);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0, arg1, arg2 + 0x10, 8, 0x68, 0xB8, 0, 0x3B0, 0x1E0);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 8, 0x28, 0x28, 0xC0, 0x28, 0x3B0, 0x1E2);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 0x30, 0x28, 0x28, 0xC0, 0x50, 0x3B0, 0x1E4);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0x40000000, arg1 + 8, arg2 + 0x58, 0x28, 0x28, 0xC0, 0x78, 0x3B0, 0x1E5);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        func_8001AE4C(5, 0, 0x300, 0, 0, arg1, arg2, 0xB0, 0x88, 0, 0, 0x3B0, 0x1E3);
        func_80035610(&D_80092224, D_8008A7B0[D_800972FC], 1);
        break;
    }
}
