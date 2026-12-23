#include "common.h"
#include "exe.h"

void func_800B9644(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001BB54 */
void StoryMode_RunBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gStoryState.s.unk2 = 0;
    }
    func_800B9644();
    if (gBattleSetup.unk4 != 0) {
        gStoryState.w = 0x10007;
        Gfx_InitView();
        gNowLoading = 1;
    }
}
