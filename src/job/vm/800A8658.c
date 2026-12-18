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
    s32 unk20;
    s32 unk24;
} S40;

extern s32 D_800AB160[];
extern S40 D_800AB290[];

/* US 0x800A8658 (JOB/VM.X) */
void func_800A8658(s32 arg0) {
#ifndef VERSION_JP
    D_800AB160[arg0] = 0;
#endif
    D_800AB290[arg0].unk8 = 0;
    D_800AB290[arg0].unk0 = 0;
    D_800AB290[arg0].unk10 = 0;
    D_800AB290[arg0].unk18 = 0;
    D_800AB290[arg0].unk1C = 0;
}
