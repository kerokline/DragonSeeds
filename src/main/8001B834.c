#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x10];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} S800937F8;

extern S800937F8 D_800937F8;

/* US 0x8001B834 */
void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8) {
    D_800937F8.unk0 = arg0;
    D_800937F8.unk14 = arg1;
    D_800937F8.unk15 = arg2;
    D_800937F8.unk16 = arg3;
    D_800937F8.unk18 = arg4;
    D_800937F8.unk1A = arg5;
    D_800937F8.unk1C = arg6;
    D_800937F8.unk1E = arg7;
    D_800937F8.unk20 = arg8;
}
