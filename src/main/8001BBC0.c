#include "common.h"

extern s32 gBattleCtx[2];
extern s32 gVmModeState;
extern u8 gNowLoading;

/* US 0x8001BBC0 */
void VmMode_Start(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gVmModeState = 0x10001;
    gNowLoading = 1;
}
