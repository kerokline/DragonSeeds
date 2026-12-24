#include "common.h"
#include "exe.h"

s32 Load_Vs(void);

/* US 0x8001BA18 */
void StoryMode_LoadFirstBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gStoryState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gStoryState.w = 0x10003;
    }
}
