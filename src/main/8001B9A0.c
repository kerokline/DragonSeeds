#include "common.h"
#include "exe.h"

void Battle_RunFrame(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001B9A0 */
void DmMode_RunBattle(void) {
    if (gDmModeState.s.unk2 != 0) {
        gDmModeState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gAttractSkip.attractSkip = 1;
        gDmModeState.w = 0x10000;
        Gfx_InitView();
        gNowLoading = 1;
    }
}
