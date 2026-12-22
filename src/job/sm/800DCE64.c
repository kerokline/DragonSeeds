#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800DCE64 */
void SpecialGame_DrawRound(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[D_800972FC], 0);
    gMiniGameRoundSprite.u = gMiniGameRects[gMiniGame.unk0].x;
    gMiniGameRoundSprite.v = gMiniGameRects[gMiniGame.unk0].y;
    gMiniGameRoundSprite.w = gMiniGameRects[gMiniGame.unk0].w;
    gMiniGameRoundSprite.h = gMiniGameRects[gMiniGame.unk0].h;
    GsSortFastSprite(&gMiniGameRoundSprite, &gOt2[D_800972FC], 0);
}
