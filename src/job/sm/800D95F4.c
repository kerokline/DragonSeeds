#include "sm.h"

extern s16 gMiniGame[];
extern Unk24 D_8010DCC0[];
extern Unk24 D_8010DF18[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DEA8[];

/* US 0x800D95F4 */
void MuscleGame_ClearRound(void) {
    gMiniGame[1] = 0;
    gMiniGame[8] = 0;
    gMiniGame[6] = 0;
    gMiniGame[2] = 0;
    *(s32 *)&gMiniGame[16] = 0;
    D_8010DCC0[2].r = D_8010DCC0[2].g = D_8010DCC0[2].b = 0x80;
    D_8010DCC0[1].r = D_8010DCC0[1].g = D_8010DCC0[1].b = 0x80;
    D_8010DCC0[0].r = D_8010DCC0[0].g = D_8010DCC0[0].b = 0x80;
    D_8010DF18[1].r = D_8010DF18[1].g = D_8010DF18[1].b = 0x80;
    D_8010DE60[1].r = D_8010DE60[1].g = D_8010DE60[1].b = 0x80;
    D_8010DEA8[1].r = D_8010DEA8[1].g = D_8010DEA8[1].b = 0x80;
}
