#include "common.h"
#include "exe.h"

s32 Load_Vs(void);

/* US 0x8001BCE0 */
void CmMode_LoadBattle(void) {
    if (gCmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gCmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gCmModeState.w = 0x10004;
    }
}
