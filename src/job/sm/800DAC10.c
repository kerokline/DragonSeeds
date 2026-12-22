#include "sm.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8;

extern Unk24 gMiniGameRoundSprite;
extern Unk24 D_8010DFA8;
extern Unk24 D_8010DBC0[];
extern UnkAE40 gMiniGame;
extern Unk8 gMiniGameRects[];
extern u16 D_8010CDFC[];
extern u16 D_8010CE10[];
extern u16 D_8010CE24[];

/* US 0x800DAC10 */
void MuscleGame_SetTimeDigits(void) {
    gMiniGameRoundSprite.unkE = gMiniGameRects[gMiniGame.unk0].unk0;
    gMiniGameRoundSprite.unkF = gMiniGameRects[gMiniGame.unk0].unk2;
    gMiniGameRoundSprite.unk8 = gMiniGameRects[gMiniGame.unk0].unk4;
    gMiniGameRoundSprite.unkA = gMiniGameRects[gMiniGame.unk0].unk6;
    D_8010DFA8.unkE = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk0;
    D_8010DFA8.unkF = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk2;
    D_8010DFA8.unk8 = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk4;
    D_8010DFA8.unkA = gMiniGameRects[D_8010CDFC[(u16)gMiniGame.unkE]].unk6;
    D_8010DBC0[1].unkE = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk0;
    D_8010DBC0[1].unkF = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk2;
    D_8010DBC0[1].unk8 = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk4;
    D_8010DBC0[1].unkA = gMiniGameRects[D_8010CE10[(u16)gMiniGame.unkC]].unk6;
    D_8010DBC0[0].unkE = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk0;
    D_8010DBC0[0].unkF = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk2;
    D_8010DBC0[0].unk8 = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk4;
    D_8010DBC0[0].unkA = gMiniGameRects[D_8010CE24[(u16)gMiniGame.unk2]].unk6;
}
