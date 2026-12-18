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
} D_8009E708_t;

extern D_8009E708_t D_8009E708;

/* US 0x8009E2D4 (JOB/O1.X) */
void func_8009E2D4(void) {
    D_8009E708.unk0 = 0;
    D_8009E708.unk10 = 0;
    D_8009E708.unk4 = 0;
    D_8009E708.unk8 = 0;
    D_8009E708.unkC = 0;
    D_8009E708.unk18 = 0;
    D_8009E708.unk1C = 0;
    D_8009E708.unk20 = 0x40;
}
