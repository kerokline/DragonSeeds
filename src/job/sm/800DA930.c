#include "sm.h"

/* US 0x800DA930 */
void MuscleGame_SetDigits(void) {
    gMiniGameRoundSprite.u = gMiniGameRects[gMiniGame.unk0].x;
    gMiniGameRoundSprite.v = gMiniGameRects[gMiniGame.unk0].y;
    gMiniGameRoundSprite.w = gMiniGameRects[gMiniGame.unk0].w;
    gMiniGameRoundSprite.h = gMiniGameRects[gMiniGame.unk0].h;
    D_8010DD30[0].u = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].x;
    D_8010DD30[0].v = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].y;
    D_8010DD30[0].w = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].w;
    D_8010DD30[0].h = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].h;
    D_8010DFA8[0].u = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].x;
    D_8010DFA8[0].v = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].y;
    D_8010DFA8[0].w = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].w;
    D_8010DFA8[0].h = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].h;
    D_8010DBC0[1].u = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].x;
    D_8010DBC0[1].v = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].y;
    D_8010DBC0[1].w = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].w;
    D_8010DBC0[1].h = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].h;
    D_8010DBC0[0].u = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].x;
    D_8010DBC0[0].v = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].y;
    D_8010DBC0[0].w = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].w;
    D_8010DBC0[0].h = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].h;
}
