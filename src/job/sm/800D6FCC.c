#include "common.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ s16 unk1E;
    /* 0x20 */ s32 unk20;
} Unk800D6FCC;

/* US 0x800D6FCC */
void func_800D6FCC(Unk800D6FCC *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4,
                   s16 arg5, s16 arg6) {
    arg0->unk14 = arg0->unk15 = arg0->unk16 = 0x80;
    arg0->unk0 = arg1;
    arg0->unkC = arg2;
    arg0->unkE = arg3;
    arg0->unk18 = arg0->unk1A = 0;
    arg0->unk1C = arg0->unk1E = 0x1000;
    arg0->unk20 = 0;
    arg0->unkF = arg4;
    arg0->unk10 = arg5;
    arg0->unk12 = arg6;
}
