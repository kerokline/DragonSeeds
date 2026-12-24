#include "common.h"
#include "exe.h"

s32 Load_Vs(void);

/* US 0x8001BBF0 */
void VmMode_LoadBattle(void) {
    if (gVmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gVmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gVmModeState.w = 0x10004;
    }
}
