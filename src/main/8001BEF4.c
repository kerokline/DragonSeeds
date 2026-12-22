#include "common.h"
#include "exe.h"

/* US 0x8001BEF4 */
void TmMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gTmModeState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    D_8009384C = D_80052380[gTmModeState.s.unk0];
    D_8009384C();
}
