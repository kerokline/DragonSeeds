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
    D_8010DCC0[2].unk14 = D_8010DCC0[2].unk15 = D_8010DCC0[2].unk16 = 0x80;
    D_8010DCC0[1].unk14 = D_8010DCC0[1].unk15 = D_8010DCC0[1].unk16 = 0x80;
    D_8010DCC0[0].unk14 = D_8010DCC0[0].unk15 = D_8010DCC0[0].unk16 = 0x80;
    D_8010DF18[1].unk14 = D_8010DF18[1].unk15 = D_8010DF18[1].unk16 = 0x80;
    D_8010DE60[1].unk14 = D_8010DE60[1].unk15 = D_8010DE60[1].unk16 = 0x80;
    D_8010DEA8[1].unk14 = D_8010DEA8[1].unk15 = D_8010DEA8[1].unk16 = 0x80;
}
