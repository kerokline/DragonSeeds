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

extern Unk24 gMiniGameTextBox;
extern Unk24 gMiniGameRoundSprite;
extern UnkAE40 gMiniGame;
extern Unk8 gMiniGameRects[];

/* US 0x800DCE64 */
void SpecialGame_DrawRound(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[D_800972FC], 0);
    gMiniGameRoundSprite.u = gMiniGameRects[gMiniGame.unk0].unk0;
    gMiniGameRoundSprite.v = gMiniGameRects[gMiniGame.unk0].unk2;
    gMiniGameRoundSprite.w = gMiniGameRects[gMiniGame.unk0].unk4;
    gMiniGameRoundSprite.h = gMiniGameRects[gMiniGame.unk0].unk6;
    GsSortFastSprite(&gMiniGameRoundSprite, &gOt2[D_800972FC], 0);
}
