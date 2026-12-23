#include "dm.h"

/* US 0x800A87AC (JOB/DM.X) */
void Movie_InitBuffers(MovieWork *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk0[0] = PS1_ADDR(0x8012F800);
    arg0->unk0[1] = PS1_ADDR(0x80157800);
    arg0->unk8 = 0;
    arg0->unkC[0] = PS1_ADDR(0x8017F800);
    arg0->unkC[1] = PS1_ADDR(0x80182500);
    arg0->unk14 = 0;
    arg0->unk18[0].x = arg1;
    arg0->unk18[0].y = arg2;
    arg0->unk18[1].x = arg3;
    arg0->unk18[1].y = arg4;
    arg0->unk28 = 0;
    arg0->unk2C.x = arg1;
    arg0->unk2C.y = arg2;
    arg0->unk2C.w = 0x18;
    arg0->unk34 = 0;
}
