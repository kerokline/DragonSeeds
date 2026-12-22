#include "common.h"
#include "exe.h"

/* US 0x8001BE2C */
void VmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gVmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    D_80093850 = D_80052358[gVmModeState.s.unk0];
    D_80093850();
}
