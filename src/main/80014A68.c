#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Unk8008A750;

extern Unk8008A750 D_8008A750;

/* US 0x80014A68 */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_8008A750.unk0 = arg0;
    D_8008A750.unk4 = arg1;
    D_8008A750.unk8 = arg2;
    D_8008A750.unkC = arg3;
    D_8008A750.unk6 = 1;
}
