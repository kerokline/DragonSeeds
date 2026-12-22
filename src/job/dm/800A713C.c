#include "common.h"
typedef struct { s16 unk0; s16 unk2; } S;
extern S gStoryState;
extern s32 gTitleItem;
extern s32 D_800AFCC4[];
/* US 0x800A713C (JOB/DM.X) */
void Story_SelectStart(void) {
    s32 i;
    if (gStoryState.unk2 != 0) gStoryState.unk2 = 0;
    i = gTitleItem & 1;
    *(s32 *)&gStoryState = D_800AFCC4[i];
}
