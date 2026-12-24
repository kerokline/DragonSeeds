#include "sm.h"

/* Functions in the US exe. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800DCF14 */
void SpecialGame_DrawTotal(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[gActiveBuffer], 0);
    gMiniGameRoundSprite.u = gMiniGameRects[2].x;
    gMiniGameRoundSprite.v = gMiniGameRects[2].y;
    gMiniGameRoundSprite.w = gMiniGameRects[2].w;
    gMiniGameRoundSprite.h = gMiniGameRects[2].h;
    GsSortFastSprite(&gMiniGameRoundSprite, &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&gMiniGameScoreSprites[1], &gOt2[gActiveBuffer], 0);
    if ((u16)gMiniGame.unk14 < 10) {
        gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].x;
        gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].y;
        gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].w;
        gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk14]].h;
        GsSortFastSprite(&gMiniGameScoreSprites[0], &gOt2[gActiveBuffer], 0);
    } else if ((u16)gMiniGame.unk14 == 10) {
        gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[0]].x;
        gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[0]].y;
        gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[0]].w;
        gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[0]].h;
        GsSortFastSprite(&gMiniGameScoreSprites[0], &gOt2[gActiveBuffer], 0);
        GsSortFastSprite(&D_8010DDA0, &gOt2[gActiveBuffer], 0);
    } else if ((u16)gMiniGame.unk14 == 20) {
        gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[0]].x;
        gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[0]].y;
        gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[0]].w;
        gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[0]].h;
        GsSortFastSprite(&gMiniGameScoreSprites[0], &gOt2[gActiveBuffer], 0);
        GsSortFastSprite(&D_8010DE60[0], &gOt2[gActiveBuffer], 0);
    }
}
