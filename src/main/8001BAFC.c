#include "common.h"
#include "exe.h"

s32 Load_Vs(void);

/* US 0x8001BAFC */
void StoryMode_LoadBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        D_8008A748 = 1;
        gStoryState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gStoryState.w = 0x1000A;
    }
}
