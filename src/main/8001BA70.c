#include "common.h"
#include "exe.h"

void Battle_RunFrame(void) IN_IMAGE(vs);
void Gfx_InitView(void);

/* US 0x8001BA70 */
void StoryMode_RunFirstBattle(void) {
    if (gStoryState.s.unk2 != 0) {
        gStoryState.s.unk2 = 0;
    }
    Battle_RunFrame();
    if (gBattleSetup.unk4 != 0) {
        gStoryState.w = 0x10004;
        Gfx_InitView();
    }
}
