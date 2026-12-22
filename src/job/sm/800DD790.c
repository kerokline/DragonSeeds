#include "sm.h"

extern Unk24 D_8010DF18[];
extern Unk24 D_8010DCC0[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DEA8[];

/* US 0x800DD790 */
void MuscleGame_CutThreeCandles(void) {
    if (D_8010DF18[1].unk4 < 0x88) {
        D_8010DF18[1].unk4 += 2;
        D_8010DCC0[2].unk4 += 2;
        D_8010DE60[1].unk4 += 2;
        D_8010DCC0[1].unk4 += 2;
        D_8010DEA8[1].unk4 += 2;
        D_8010DCC0[0].unk4 += 2;
        D_8010DF18[1].unk14 -= 16;
        D_8010DF18[1].unk15 -= 16;
        D_8010DF18[1].unk16 -= 16;
        D_8010DCC0[2].unk14 -= 16;
        D_8010DCC0[2].unk15 -= 16;
        D_8010DCC0[2].unk16 -= 16;
        D_8010DE60[1].unk14 -= 16;
        D_8010DE60[1].unk15 -= 16;
        D_8010DE60[1].unk16 -= 16;
        D_8010DCC0[1].unk14 -= 16;
        D_8010DCC0[1].unk15 -= 16;
        D_8010DCC0[1].unk16 -= 16;
        D_8010DEA8[1].unk14 -= 16;
        D_8010DEA8[1].unk15 -= 16;
        D_8010DEA8[1].unk16 -= 16;
        D_8010DCC0[0].unk14 -= 16;
        D_8010DCC0[0].unk15 -= 16;
        D_8010DCC0[0].unk16 -= 16;
    }
}
