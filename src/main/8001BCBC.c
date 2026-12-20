#include "common.h"

extern s32 gBattleCtx[2];
extern s32 gCmModeState;

/* US 0x8001BCBC */
void func_8001BCBC(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gCmModeState = 0x10001;
}
