#include "sm.h"

/* US 0x800DD450 */
void SpecialGame_FixTiles(void) {
    if (gTileCells[0] == gTileCells[1] || gTileCells[1] == gTileCells[2] ||
        gTileCells[0] == gTileCells[2] ||
        (gTileCells[0] == gTileCells[1]) == gTileCells[2]) {
        gTileCells[0] = 9;
        gTileCells[1] = 10;
        gTileCells[2] = 11;
    }
    D_8010DBC0[0].x = gTileCellPos[gTileCells[0]].x;
    D_8010DBC0[0].y = gTileCellPos[gTileCells[0]].y;
    D_8010DBC0[1].x = gTileCellPos[gTileCells[1]].x;
    D_8010DBC0[1].y = gTileCellPos[gTileCells[1]].y;
    D_8010DBC0[2].x = gTileCellPos[gTileCells[2]].x;
    D_8010DBC0[2].y = gTileCellPos[gTileCells[2]].y;
}
