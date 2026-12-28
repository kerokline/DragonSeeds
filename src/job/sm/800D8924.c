#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D8924 */
void MuscleGame_DrawResult(void) {
    /* The candles can go past the right edge of the retail picture. */
    WIDE_DO(Wide_CoverSides(&gOt2[gActiveBuffer], 1););
    GsSortFastSprite(&D_8010DDA0, &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&D_8010DDF0, &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&D_8010DEA8[0], &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&D_8010DE60[0], &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&D_8010DF18[0], &gOt2[gActiveBuffer], 1);
    SMOOTH_PLACE(2011, 0, 0);
    SMOOTH_SPRITE(&D_8010DEA8[1], 0, D_8010DEA8[1].x);
    GsSortFastSprite(&D_8010DEA8[1], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DE60[1], 1, D_8010DE60[1].x);
    GsSortFastSprite(&D_8010DE60[1], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&D_8010DF18[1], 2, D_8010DF18[1].x);
    GsSortFastSprite(&D_8010DF18[1], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&gMuscleFlameSprites[0], 3, gMuscleFlameSprites[0].x);
    GsSortFastSprite(&gMuscleFlameSprites[0], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&gMuscleFlameSprites[1], 4, gMuscleFlameSprites[1].x);
    GsSortFastSprite(&gMuscleFlameSprites[1], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&gMuscleFlameSprites[2], 5, gMuscleFlameSprites[2].x);
    GsSortFastSprite(&gMuscleFlameSprites[2], &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&gMiniGameScoreSprites[1], &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&D_8010DBC0[1], &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&D_8010DBC0[0], &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&D_8010DBC0[2], &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&D_8010DBC0[3], &gOt2[gActiveBuffer], 0);
    if (gMuscleGameState == 8) {
        gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[0]].x;
        gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[0]].y;
        gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[0]].w;
        gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[0]].h;
        GsSortFastSprite(&gMiniGameScoreSprites[0], &gOt2[gActiveBuffer], 0);
        GsSortFastSprite(&gMiniGameScoreSprites[2], &gOt2[gActiveBuffer], 0);
    } else {
        GsSortFastSprite(&gMiniGameScoreSprites[0], &gOt2[gActiveBuffer], 0);
    }
}
