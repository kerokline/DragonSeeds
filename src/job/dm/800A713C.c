#include "dm.h"
/* US 0x800A713C (JOB/DM.X) */
void Story_SelectStart(void) {
    s32 i;
    if (gStoryState.s.unk2 != 0) gStoryState.s.unk2 = 0;
    i = gTitleItem[0] & 1;
    gStoryState.w = gStoryStartWords[i];
}
