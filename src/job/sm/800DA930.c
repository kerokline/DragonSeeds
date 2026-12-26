#include "sm.h"

/* US 0x800DA930 */
void MuscleGame_SetDigits(void) {
    gMiniGameRoundSprite.u = gMiniGameRects[gMiniGame.unk0].x;
    gMiniGameRoundSprite.v = gMiniGameRects[gMiniGame.unk0].y;
    gMiniGameRoundSprite.w = gMiniGameRects[gMiniGame.unk0].w;
    gMiniGameRoundSprite.h = gMiniGameRects[gMiniGame.unk0].h;
    gMiniGameScoreSprites[0].u = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk4]].x;
    gMiniGameScoreSprites[0].v = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk4]].y;
    gMiniGameScoreSprites[0].w = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk4]].w;
    gMiniGameScoreSprites[0].h = gMiniGameRects[gMiniGameScoreDigits[(u16)gMiniGame.unk4]].h;
    gMuscleTargetSprites[0].u = gMiniGameRects[gMuscleTargetDigits[(u16)gMiniGame.unkE]].x;
    gMuscleTargetSprites[0].v = gMiniGameRects[gMuscleTargetDigits[(u16)gMiniGame.unkE]].y;
    gMuscleTargetSprites[0].w = gMiniGameRects[gMuscleTargetDigits[(u16)gMiniGame.unkE]].w;
    gMuscleTargetSprites[0].h = gMiniGameRects[gMuscleTargetDigits[(u16)gMiniGame.unkE]].h;
    D_8010DBC0[1].u = gMiniGameRects[gMuscleTimeTenthDigits[(u16)gMiniGame.unkC]].x;
    D_8010DBC0[1].v = gMiniGameRects[gMuscleTimeTenthDigits[(u16)gMiniGame.unkC]].y;
    D_8010DBC0[1].w = gMiniGameRects[gMuscleTimeTenthDigits[(u16)gMiniGame.unkC]].w;
    D_8010DBC0[1].h = gMiniGameRects[gMuscleTimeTenthDigits[(u16)gMiniGame.unkC]].h;
    D_8010DBC0[0].u = gMiniGameRects[gMuscleTimeSecondDigits[(u16)gMiniGame.unk2]].x;
    D_8010DBC0[0].v = gMiniGameRects[gMuscleTimeSecondDigits[(u16)gMiniGame.unk2]].y;
    D_8010DBC0[0].w = gMiniGameRects[gMuscleTimeSecondDigits[(u16)gMiniGame.unk2]].w;
    D_8010DBC0[0].h = gMiniGameRects[gMuscleTimeSecondDigits[(u16)gMiniGame.unk2]].h;
}
