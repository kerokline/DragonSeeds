#include "sm.h"

/* US 0x800D8C38 */
void MuscleGame_StepFlames(void) {
    D_8010DC50[2].u = gCandleRects[D_8010CEC8[gMiniGame.unk8 % 24]].x;
    D_8010DC50[2].v = gCandleRects[D_8010CEC8[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[2].w = gCandleRects[D_8010CEC8[gMiniGame.unk8 % 24]].w;
    D_8010DC50[2].h = gCandleRects[D_8010CEC8[gMiniGame.unk8 % 24]].h;
    D_8010DC50[1].u = gCandleRects[D_8010CEF8[gMiniGame.unk8 % 24]].x;
    D_8010DC50[1].v = gCandleRects[D_8010CEF8[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[1].w = gCandleRects[D_8010CEF8[gMiniGame.unk8 % 24]].w;
    D_8010DC50[1].h = gCandleRects[D_8010CEF8[gMiniGame.unk8 % 24]].h;
    D_8010DC50[0].u = gCandleRects[D_8010CF28[gMiniGame.unk8 % 24]].x;
    D_8010DC50[0].v = gCandleRects[D_8010CF28[gMiniGame.unk8 % 24]].y + 0xA0;
    D_8010DC50[0].w = gCandleRects[D_8010CF28[gMiniGame.unk8 % 24]].w;
    D_8010DC50[0].h = gCandleRects[D_8010CF28[gMiniGame.unk8 % 24]].h;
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
