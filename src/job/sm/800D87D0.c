#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D87D0 */
void MuscleGame_DrawCandles(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[gActiveBuffer], 0);
    /* The candles come in from the right of the retail picture. */
    WIDE_DO(Wide_CoverSides(&gOt3[gActiveBuffer], 1););
    SMOOTH_PLACE(2010, 0, 0);
    SMOOTH_SPRITE(&D_8010DDF0, 0, D_8010DDF0.x);
    GsSortFastSprite(&D_8010DDF0, &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DEA8[0], 1, D_8010DEA8[0].x);
    GsSortFastSprite(&D_8010DEA8[0], &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DE60[0], 2, D_8010DE60[0].x);
    GsSortFastSprite(&D_8010DE60[0], &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DF18[0], 3, D_8010DF18[0].x);
    GsSortFastSprite(&D_8010DF18[0], &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DC50[2], 4, D_8010DC50[2].x);
    GsSortFastSprite(&D_8010DC50[2], &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DC50[1], 5, D_8010DC50[1].x);
    GsSortFastSprite(&D_8010DC50[1], &gOt3[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DC50[0], 6, D_8010DC50[0].x);
    GsSortFastSprite(&D_8010DC50[0], &gOt3[gActiveBuffer], 1);
}
