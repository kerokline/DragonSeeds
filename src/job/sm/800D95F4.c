#include "sm.h"

/* US 0x800D95F4 */
void MuscleGame_ClearRound(void) {
    gMiniGame.unk2 = 0;
    gMiniGame.unk10 = 0;
    gMiniGame.unkC = 0;
    gMiniGame.unk4 = 0;
    gMiniGame.unk20 = 0;
    D_8010DCC0[2].r = D_8010DCC0[2].g = D_8010DCC0[2].b = 0x80;
    D_8010DCC0[1].r = D_8010DCC0[1].g = D_8010DCC0[1].b = 0x80;
    D_8010DCC0[0].r = D_8010DCC0[0].g = D_8010DCC0[0].b = 0x80;
    D_8010DF18[1].r = D_8010DF18[1].g = D_8010DF18[1].b = 0x80;
    D_8010DE60[1].r = D_8010DE60[1].g = D_8010DE60[1].b = 0x80;
    D_8010DEA8[1].r = D_8010DEA8[1].g = D_8010DEA8[1].b = 0x80;
}
