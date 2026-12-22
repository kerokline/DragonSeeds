#include "common.h"
#include "exe.h"

/* US 0x8001BE90 */
void CmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gCmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    D_80093840 = D_8005236C[gCmModeState.s.unk0];
    D_80093840();
}
