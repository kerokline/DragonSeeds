#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800DCF14 */
void SpecialGame_DrawTotal(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[D_800972FC], 0);
    gMiniGameRoundSprite.u = gMiniGameRects[2].x;
    gMiniGameRoundSprite.v = gMiniGameRects[2].y;
    gMiniGameRoundSprite.w = gMiniGameRects[2].w;
    gMiniGameRoundSprite.h = gMiniGameRects[2].h;
    GsSortFastSprite(&gMiniGameRoundSprite, &gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DD30[1], &gOt2[D_800972FC], 0);
    if ((u16)gMiniGame.unk14 < 10) {
        D_8010DD30[0].u = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].x;
        D_8010DD30[0].v = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].y;
        D_8010DD30[0].w = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].w;
        D_8010DD30[0].h = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].h;
        GsSortFastSprite(&D_8010DD30[0], &gOt2[D_800972FC], 0);
    } else if ((u16)gMiniGame.unk14 == 10) {
        D_8010DD30[0].u = gMiniGameRects[D_8010CDF0[0]].x;
        D_8010DD30[0].v = gMiniGameRects[D_8010CDF0[0]].y;
        D_8010DD30[0].w = gMiniGameRects[D_8010CDF0[0]].w;
        D_8010DD30[0].h = gMiniGameRects[D_8010CDF0[0]].h;
        GsSortFastSprite(&D_8010DD30[0], &gOt2[D_800972FC], 0);
        GsSortFastSprite(&D_8010DDA0, &gOt2[D_800972FC], 0);
    } else if ((u16)gMiniGame.unk14 == 20) {
        D_8010DD30[0].u = gMiniGameRects[D_8010CDF0[0]].x;
        D_8010DD30[0].v = gMiniGameRects[D_8010CDF0[0]].y;
        D_8010DD30[0].w = gMiniGameRects[D_8010CDF0[0]].w;
        D_8010DD30[0].h = gMiniGameRects[D_8010CDF0[0]].h;
        GsSortFastSprite(&D_8010DD30[0], &gOt2[D_800972FC], 0);
        GsSortFastSprite(&D_8010DE60[0], &gOt2[D_800972FC], 0);
    }
}
