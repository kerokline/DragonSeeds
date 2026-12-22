#include "common.h"
#include "exe.h"

/* The button mask: JP tests one button less. */
#ifdef VERSION_JP
#define BUTTONS 0x800
#else
#define BUTTONS 0x840
#endif

/* US 0x8001B878 */
void DmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gAttractToggle = 0;
        gDmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    D_80093844 = D_800522F4[gDmModeState.s.unk0];
    D_80093844();
    if (gDmModeState.s.unk0 >= 2 && gDmModeState.s.unk0 < 6 && (gPadPressed & BUTTONS)) {
        gAttractSkip.attractSkip = 1;
    }
    if (gAttractSkip.attractSkip != 0 && gDmModeState.s.unk0 == 2) {
        gDmModeState.w = 0x10006;
    }
}
