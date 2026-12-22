#include "sm.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8;

extern Unk24 gMiniGameRoundSprite;
extern Unk24 D_8010DFA8;
extern Unk24 D_8010DD30;
extern Unk24 D_8010DBC0[];
extern UnkAE40 gMiniGame;
extern Unk8 gMiniGameRects[];
extern u16 D_8010CDF0[];
extern u16 D_8010CDFC[];
extern u16 D_8010CE10[];
extern u16 D_8010CE24[];

/* US 0x800DA930 */
void MuscleGame_SetDigits(void) {
    gMiniGameRoundSprite.u = gMiniGameRects[gMiniGame.unk0].unk0;
    gMiniGameRoundSprite.v = gMiniGameRects[gMiniGame.unk0].unk2;
    gMiniGameRoundSprite.w = gMiniGameRects[gMiniGame.unk0].unk4;
    gMiniGameRoundSprite.h = gMiniGameRects[gMiniGame.unk0].unk6;
    D_8010DD30.u = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].unk0;
    D_8010DD30.v = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].unk2;
    D_8010DD30.w = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].unk4;
    D_8010DD30.h = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk4]].unk6;
    D_8010DFA8.u = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk0;
    D_8010DFA8.v = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk2;
    D_8010DFA8.w = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk4;
    D_8010DFA8.h = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk6;
    D_8010DBC0[1].u = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk0;
    D_8010DBC0[1].v = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk2;
    D_8010DBC0[1].w = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk4;
    D_8010DBC0[1].h = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk6;
    D_8010DBC0[0].u = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk0;
    D_8010DBC0[0].v = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk2;
    D_8010DBC0[0].w = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk4;
    D_8010DBC0[0].h = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk6;
}
