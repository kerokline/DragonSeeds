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

extern S16 gBoxes[];

/* US 0x8001AF50 */
void Box_Set(s32 arg0, s32 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8) {
    gBoxes[arg0].unk0 = arg1;
    gBoxes[arg0].unk4 = arg2;
    gBoxes[arg0].unk6 = arg3;
    gBoxes[arg0].unk8 = arg4;
    gBoxes[arg0].unkA = arg5;
    gBoxes[arg0].unkC = arg6;
    gBoxes[arg0].unkD = arg7;
    gBoxes[arg0].unkE = arg8;
}
