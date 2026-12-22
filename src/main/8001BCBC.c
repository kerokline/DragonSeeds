#include "common.h"
#include "exe.h"

/* US 0x8001BCBC */
void CmMode_Start(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gCmModeState.w = 0x10001;
}
