#include "common.h"
#include "exe.h"

/* US 0x8001BAD0 */
void StoryMode_EnterTown(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gStoryState.w = 0x10007;
}
