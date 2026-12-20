#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkD05C;

extern s16 gTileCells[3];
extern UnkD05C gTileCellPos[];
extern Unk24 D_8010DBC0[];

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
    D_8010DBC0[0].unk4 = gTileCellPos[a].unk0;
    D_8010DBC0[0].unk6 = gTileCellPos[a].unk2;
    D_8010DBC0[1].unk4 = gTileCellPos[b].unk0;
    D_8010DBC0[1].unk6 = gTileCellPos[b].unk2;
    D_8010DBC0[2].unk4 = gTileCellPos[c].unk0;
    D_8010DBC0[2].unk6 = gTileCellPos[c].unk2;
}
