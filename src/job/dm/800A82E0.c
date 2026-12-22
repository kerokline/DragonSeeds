#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} S82E0;

/* The JP disc stores 0x80 in unk14-unk16 (JOB/DM.X, JP 0x800A6418). */
#ifdef VERSION_JP
#define UNK14_INIT 0x80
#else
#define UNK14_INIT 0x40
#endif

/* US 0x800A82E0 (JOB/DM.X) */
void Prologue_InitSprite(S82E0 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6) {
    arg0->unk16 = UNK14_INIT;
    arg0->unk15 = UNK14_INIT;
    arg0->unk14 = UNK14_INIT;
    arg0->unk0 = arg1;
    arg0->unkC = arg2;
    arg0->unkE = arg3;
    arg0->unk1A = 0;
    arg0->unk18 = 0;
    arg0->unk1E = 0x1000;
    arg0->unk1C = 0x1000;
    arg0->unk20 = 0;
    arg0->unkF = arg4;
    arg0->unk10 = arg5;
    arg0->unk12 = arg6;
}
