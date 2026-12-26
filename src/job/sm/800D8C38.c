#include "sm.h"

/* US 0x800D8C38 */
void MuscleGame_StepFlames(void) {
    D_8010DC50[2].u = gCandleRects[gCandleFlameFrames2[gMiniGame.unk8 % 24]].x;
    D_8010DC50[2].v = gCandleRects[gCandleFlameFrames2[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[2].w = gCandleRects[gCandleFlameFrames2[gMiniGame.unk8 % 24]].w;
    D_8010DC50[2].h = gCandleRects[gCandleFlameFrames2[gMiniGame.unk8 % 24]].h;
    D_8010DC50[1].u = gCandleRects[gCandleFlameFrames1[gMiniGame.unk8 % 24]].x;
    D_8010DC50[1].v = gCandleRects[gCandleFlameFrames1[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[1].w = gCandleRects[gCandleFlameFrames1[gMiniGame.unk8 % 24]].w;
    D_8010DC50[1].h = gCandleRects[gCandleFlameFrames1[gMiniGame.unk8 % 24]].h;
    D_8010DC50[0].u = gCandleRects[gCandleFlameFrames0[gMiniGame.unk8 % 24]].x;
    D_8010DC50[0].v = gCandleRects[gCandleFlameFrames0[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[0].w = gCandleRects[gCandleFlameFrames0[gMiniGame.unk8 % 24]].w;
    D_8010DC50[0].h = gCandleRects[gCandleFlameFrames0[gMiniGame.unk8 % 24]].h;
    gMuscleFlameSprites[2].u = gMiniGameRects[gMuscleFlameFrames2[gMiniGame.unk8 % 24]].x;
    gMuscleFlameSprites[2].v = gMiniGameRects[gMuscleFlameFrames2[gMiniGame.unk8 % 24]].y;
    gMuscleFlameSprites[2].w = gMiniGameRects[gMuscleFlameFrames2[gMiniGame.unk8 % 24]].w;
    gMuscleFlameSprites[2].h = gMiniGameRects[gMuscleFlameFrames2[gMiniGame.unk8 % 24]].h;
    gMuscleFlameSprites[1].u = gMiniGameRects[gMuscleFlameFrames1[gMiniGame.unk8 % 24]].x;
    gMuscleFlameSprites[1].v = gMiniGameRects[gMuscleFlameFrames1[gMiniGame.unk8 % 24]].y;
    gMuscleFlameSprites[1].w = gMiniGameRects[gMuscleFlameFrames1[gMiniGame.unk8 % 24]].w;
    gMuscleFlameSprites[1].h = gMiniGameRects[gMuscleFlameFrames1[gMiniGame.unk8 % 24]].h;
    gMuscleFlameSprites[0].u = gMiniGameRects[gMuscleFlameFrames0[gMiniGame.unk8 % 24]].x;
    gMuscleFlameSprites[0].v = gMiniGameRects[gMuscleFlameFrames0[gMiniGame.unk8 % 24]].y;
    gMuscleFlameSprites[0].w = gMiniGameRects[gMuscleFlameFrames0[gMiniGame.unk8 % 24]].w;
    gMuscleFlameSprites[0].h = gMiniGameRects[gMuscleFlameFrames0[gMiniGame.unk8 % 24]].h;
}
