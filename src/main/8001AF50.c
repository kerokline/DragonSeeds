#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
} S16;

extern S16 D_800931F8[];

/* US 0x8001AF50 */
void func_8001AF50(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8) {
    D_800931F8[arg0].unk0 = arg1;
    D_800931F8[arg0].unk4 = arg2;
    D_800931F8[arg0].unk6 = arg3;
    D_800931F8[arg0].unk8 = arg4;
    D_800931F8[arg0].unkA = arg5;
    D_800931F8[arg0].unkC = arg6;
    D_800931F8[arg0].unkD = arg7;
    D_800931F8[arg0].unkE = arg8;
}
