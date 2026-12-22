#include "common.h"
#include "exe.h"

/* US 0x8001BBC0 */
void VmMode_Start(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gVmModeState.w = 0x10001;
    gNowLoading = 1;
}
