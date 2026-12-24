#include "common.h"
#include "exe.h"

s32 Load_Vs(void);

/* US 0x8001B948 */
void DmMode_LoadBattle(void) {
    if (gDmModeState.s.unk2 != 0) {
        gVsLoadPending = 1;
        gDmModeState.s.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        gDmModeState.w = 0x10005;
    }
}
