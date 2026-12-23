#include "common.h"
#include "exe.h"

void func_800B9644(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001BC48 */
void VmMode_RunBattle(void) {
    if (gVmModeState.s.unk2 != 0) {
        gVmModeState.s.unk2 = 0;
    }
    func_800B9644();
    if (gBattleSetup.unk4 != 0) {
        Gfx_InitView();
        gNowLoading = 1;
        gVmModeState.w = 0x10001;
    }
}
