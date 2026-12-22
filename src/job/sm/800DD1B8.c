#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern u16 gTileCells[];
extern Unk24 D_8010DBC0[];
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DEA8;
extern Unk24 D_8010DDF0;
extern s16 D_800972FC;
extern u8 gOt3[][20];
extern u8 gOt2[][20];

/* US 0x800DD1B8 */
void SpecialGame_DrawHitTile(void) {
    switch (gTileCells[3]) {
    case 0:
        GsSortFastSprite(&D_8010DBC0[0], gOt2[D_800972FC], 1);
        break;
    case 1:
        GsSortFastSprite(&D_8010DBC0[1], gOt2[D_800972FC], 1);
        break;
    case 2:
        GsSortFastSprite(&D_8010DBC0[2], gOt2[D_800972FC], 1);
        break;
    }
    GsSortFastSprite(&D_8010DC50[0], gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DC50[1], gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DC50[2], gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DEA8, gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DDF0, gOt3[D_800972FC], 0);
}
