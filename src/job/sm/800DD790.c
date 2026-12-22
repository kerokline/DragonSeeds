#include "sm.h"

extern Unk24 D_8010DF18[];
extern Unk24 D_8010DCC0[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DEA8[];

/* US 0x800DD790 */
void MuscleGame_CutThreeCandles(void) {
    if (D_8010DF18[1].x < 0x88) {
        D_8010DF18[1].x += 2;
        D_8010DCC0[2].x += 2;
        D_8010DE60[1].x += 2;
        D_8010DCC0[1].x += 2;
        D_8010DEA8[1].x += 2;
        D_8010DCC0[0].x += 2;
        D_8010DF18[1].r -= 16;
        D_8010DF18[1].g -= 16;
        D_8010DF18[1].b -= 16;
        D_8010DCC0[2].r -= 16;
        D_8010DCC0[2].g -= 16;
        D_8010DCC0[2].b -= 16;
        D_8010DE60[1].r -= 16;
        D_8010DE60[1].g -= 16;
        D_8010DE60[1].b -= 16;
        D_8010DCC0[1].r -= 16;
        D_8010DCC0[1].g -= 16;
        D_8010DCC0[1].b -= 16;
        D_8010DEA8[1].r -= 16;
        D_8010DEA8[1].g -= 16;
        D_8010DEA8[1].b -= 16;
        D_8010DCC0[0].r -= 16;
        D_8010DCC0[0].g -= 16;
        D_8010DCC0[0].b -= 16;
    }
}
