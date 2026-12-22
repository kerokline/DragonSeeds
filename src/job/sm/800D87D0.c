#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortPoly(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 gMiniGameTextBox;
extern Unk24 D_8010DDF0;
extern Unk24 D_8010DEA8;
extern Unk24 D_8010DE60;
extern Unk24 D_8010DF18;
extern Unk24 D_8010DC50[];
extern s16 D_800972FC;
extern u8 gOt3[][20];

/* US 0x800D87D0 */
void MuscleGame_DrawCandles(void) {
    GsSortPoly(&gMiniGameTextBox, gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DDF0, gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DEA8, gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DE60, gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DF18, gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DC50[2], gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DC50[1], gOt3[D_800972FC], 1);
    GsSortFastSprite(&D_8010DC50[0], gOt3[D_800972FC], 1);
}
