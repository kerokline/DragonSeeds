#include "common.h"

extern s32 gBattleCtx[2];
extern s32 gStoryState;

/* US 0x8001BAD0 */
void StoryMode_EnterTown(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gStoryState = 0x10007;
}
