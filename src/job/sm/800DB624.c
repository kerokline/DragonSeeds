#include "common.h"

extern s16 gTileCells[8];
extern s16 gMiniGame[];

/* US 0x800DB624 */
void SpecialGame_ClearRound(void) {
    gTileCells[0] = 0;
    gTileCells[1] = 0;
    gTileCells[2] = 0;
    gTileCells[3] = 0;
    gTileCells[4] = 0;
    gTileCells[6] = 0;
    gTileCells[7] = 0;
    gMiniGame[3] = 0;
    *(s32 *)&gMiniGame[14] = 0;
}
