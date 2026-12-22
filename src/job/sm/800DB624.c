#include "sm.h"

/* US 0x800DB624 */
void SpecialGame_ClearRound(void) {
    gTileCells[0] = 0;
    gTileCells[1] = 0;
    gTileCells[2] = 0;
    gTileCells[3] = 0;
    gTileCells[4] = 0;
    gTileCells[6] = 0;
    gTileCells[7] = 0;
    gMiniGame.unk6 = 0;
    gMiniGame.unk1C = 0;
}
