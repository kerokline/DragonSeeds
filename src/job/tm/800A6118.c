#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} D_800A8B98_t;

extern s32 D_800A8B30[];
extern D_800A8B98_t D_800A8B98[];

/* US 0x800A6118 (JOB/TM.X) */
void func_800A6118(s32 arg0) {
#ifndef VERSION_JP
    D_800A8B30[arg0] = 0;
#endif
    D_800A8B98[arg0].unk8 = 0;
    D_800A8B98[arg0].unk0 = 0;
    D_800A8B98[arg0].unk10 = 0;
    D_800A8B98[arg0].unk18 = 0;
    D_800A8B98[arg0].unk1C = 0;
}
