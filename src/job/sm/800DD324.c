#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);

/* US 0x800DD324 */
void SpecialGame_ShuffleTiles(void) {
    s16 a = Rng_Range(11);
    s16 b = Rng_Range(11);
    s16 c = Rng_Range(11);

    if (a == b) {
        a = 11;
    } else if (b == c) {
        b = 11;
    } else if (a == c) {
        c = 11;
    }
    gTileCells[0] = a;
    gTileCells[1] = b;
    gTileCells[2] = c;
    D_8010DBC0[0].x = gTileCellPos[a].x;
    D_8010DBC0[0].y = gTileCellPos[a].y;
    D_8010DBC0[1].x = gTileCellPos[b].x;
    D_8010DBC0[1].y = gTileCellPos[b].y;
    D_8010DBC0[2].x = gTileCellPos[c].x;
    D_8010DBC0[2].y = gTileCellPos[c].y;
}
