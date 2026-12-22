#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortPoly(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Unk8;

extern s16 D_800972FC;
extern Unk24 gMiniGameTextBox;
extern Unk24 gMiniGameRoundSprite;
extern UnkAE40 gMiniGame;
extern Unk8 gMiniGameRects[];
extern u8 gOt3[][20];
extern u8 gOt2[][20];

/* US 0x800DCE64 */
void SpecialGame_DrawRound(void) {
    GsSortPoly(&gMiniGameTextBox, gOt3[D_800972FC], 0);
    gMiniGameRoundSprite.unkE = gMiniGameRects[gMiniGame.unk0].unk0;
    gMiniGameRoundSprite.unkF = gMiniGameRects[gMiniGame.unk0].unk2;
    gMiniGameRoundSprite.unk8 = gMiniGameRects[gMiniGame.unk0].unk4;
    gMiniGameRoundSprite.unkA = gMiniGameRects[gMiniGame.unk0].unk6;
    GsSortFastSprite(&gMiniGameRoundSprite, gOt2[D_800972FC], 0);
}
