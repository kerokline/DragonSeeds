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
    D_8010DCC0[2].u = gMiniGameRects[D_8010CE98[gMiniGame.unk8 % 24]].x;
    D_8010DCC0[2].v = gMiniGameRects[D_8010CE98[gMiniGame.unk8 % 24]].y;
    D_8010DCC0[2].w = gMiniGameRects[D_8010CE98[gMiniGame.unk8 % 24]].w;
    D_8010DCC0[2].h = gMiniGameRects[D_8010CE98[gMiniGame.unk8 % 24]].h;
    D_8010DCC0[1].u = gMiniGameRects[D_8010CE68[gMiniGame.unk8 % 24]].x;
    D_8010DCC0[1].v = gMiniGameRects[D_8010CE68[gMiniGame.unk8 % 24]].y;
    D_8010DCC0[1].w = gMiniGameRects[D_8010CE68[gMiniGame.unk8 % 24]].w;
    D_8010DCC0[1].h = gMiniGameRects[D_8010CE68[gMiniGame.unk8 % 24]].h;
    D_8010DCC0[0].u = gMiniGameRects[D_8010CE38[gMiniGame.unk8 % 24]].x;
    D_8010DCC0[0].v = gMiniGameRects[D_8010CE38[gMiniGame.unk8 % 24]].y;
    D_8010DCC0[0].w = gMiniGameRects[D_8010CE38[gMiniGame.unk8 % 24]].w;
    D_8010DCC0[0].h = gMiniGameRects[D_8010CE38[gMiniGame.unk8 % 24]].h;
}
