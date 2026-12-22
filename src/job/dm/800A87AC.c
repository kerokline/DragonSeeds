#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s32 unk34;
} S87AC;

/* US 0x800A87AC (JOB/DM.X) */
void Movie_InitBuffers(S87AC *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk0 = 0x8012F800;
    arg0->unk4 = 0x80157800;
    arg0->unk8 = 0;
    arg0->unkC = 0x8017F800;
    arg0->unk10 = 0x80182500;
    arg0->unk14 = 0;
    arg0->unk18 = arg1;
    arg0->unk1A = arg2;
    arg0->unk20 = arg3;
    arg0->unk22 = arg4;
    arg0->unk28 = 0;
    arg0->unk2C = arg1;
    arg0->unk2E = arg2;
    arg0->unk30 = 0x18;
    arg0->unk34 = 0;
}
