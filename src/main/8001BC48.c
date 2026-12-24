#include "common.h"
#include "exe.h"

void Battle_RunFrame(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001BC48 */
void VmMode_RunBattle(void) {
    if (gVmModeState.s.unk2 != 0) {
        gVmModeState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        Gfx_InitView();
        gNowLoading = 1;
        gVmModeState.w = 0x10001;
    }
}
