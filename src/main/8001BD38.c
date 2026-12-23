#include "common.h"
#include "exe.h"

void func_800B9644(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001BD38 */
void CmMode_RunBattle(void) {
    if (gCmModeState.s.unk2 != 0) {
        gCmModeState.s.unk2 = 0;
    }
    func_800B9644();
    if (gBattleSetup.unk4 != 0) {
        gCmModeState.w = 0x10001;
        Gfx_InitView();
        gNowLoading = 1;
    }
}
