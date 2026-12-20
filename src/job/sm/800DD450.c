#include "sm.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkD05C;

extern u16 gTileCells[3];
extern UnkD05C gTileCellPos[];
extern Unk24 D_8010DBC0[];

/* US 0x800DD450 */
void SpecialGame_FixTiles(void) {
    if (gTileCells[0] == gTileCells[1] || gTileCells[1] == gTileCells[2] ||
        gTileCells[0] == gTileCells[2] ||
        (gTileCells[0] == gTileCells[1]) == gTileCells[2]) {
        gTileCells[0] = 9;
        gTileCells[1] = 10;
        gTileCells[2] = 11;
    }
    D_8010DBC0[0].unk4 = gTileCellPos[gTileCells[0]].unk0;
    D_8010DBC0[0].unk6 = gTileCellPos[gTileCells[0]].unk2;
    D_8010DBC0[1].unk4 = gTileCellPos[gTileCells[1]].unk0;
    D_8010DBC0[1].unk6 = gTileCellPos[gTileCells[1]].unk2;
    D_8010DBC0[2].unk4 = gTileCellPos[gTileCells[2]].unk0;
    D_8010DBC0[2].unk6 = gTileCellPos[gTileCells[2]].unk2;
}
