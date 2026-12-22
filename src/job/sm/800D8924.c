#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D8924 */
void MuscleGame_DrawResult(void) {
    GsSortFastSprite(&D_8010DDA0, &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DDF0, &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DEA8[0], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DE60[0], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DF18[0], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DEA8[1], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DE60[1], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DF18[1], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DCC0[0], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DCC0[1], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DCC0[2], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DD30[1], &gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DBC0[1], &gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DBC0[0], &gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DBC0[2], &gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DBC0[3], &gOt2[D_800972FC], 0);
    if (gMuscleGameState == 8) {
        D_8010DD30[0].u = gMiniGameRects[D_8010CDF0[0]].x;
        D_8010DD30[0].v = gMiniGameRects[D_8010CDF0[0]].y;
        D_8010DD30[0].w = gMiniGameRects[D_8010CDF0[0]].w;
        D_8010DD30[0].h = gMiniGameRects[D_8010CDF0[0]].h;
        GsSortFastSprite(&D_8010DD30[0], &gOt2[D_800972FC], 0);
        GsSortFastSprite(&D_8010DD30[2], &gOt2[D_800972FC], 0);
    } else {
        GsSortFastSprite(&D_8010DD30[0], &gOt2[D_800972FC], 0);
    }
}
