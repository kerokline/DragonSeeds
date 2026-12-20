#include "common.h"
typedef struct { s16 unk0; s16 unk2; } S;
extern S gStoryState;
extern s32 D_80092138;
extern s32 D_800AFCC4[];
/* US 0x800A713C (JOB/DM.X) */
void func_800A713C(void) {
    s32 i;
    if (gStoryState.unk2 != 0) gStoryState.unk2 = 0;
    i = D_80092138 & 1;
    *(s32 *)&gStoryState = D_800AFCC4[i];
}
