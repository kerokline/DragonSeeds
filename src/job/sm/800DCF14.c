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
extern Unk24 D_8010DD30[];
extern Unk24 D_8010DDA0;
extern Unk24 D_8010DE60;
extern UnkAE40 gMiniGame;
extern Unk8 gMiniGameRects[];
extern u16 D_8010CDF0[];
extern u8 gOt3[][20];
extern u8 gOt2[][20];

/* US 0x800DCF14 */
void SpecialGame_DrawTotal(void) {
    GsSortPoly(&gMiniGameTextBox, gOt3[D_800972FC], 0);
    gMiniGameRoundSprite.unkE = gMiniGameRects[2].unk0;
    gMiniGameRoundSprite.unkF = gMiniGameRects[2].unk2;
    gMiniGameRoundSprite.unk8 = gMiniGameRects[2].unk4;
    gMiniGameRoundSprite.unkA = gMiniGameRects[2].unk6;
    GsSortFastSprite(&gMiniGameRoundSprite, gOt2[D_800972FC], 0);
    GsSortFastSprite(&D_8010DD30[1], gOt2[D_800972FC], 0);
    if ((u16)gMiniGame.unk14 < 10) {
        D_8010DD30[0].unkE = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk0;
        D_8010DD30[0].unkF = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk2;
        D_8010DD30[0].unk8 = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk4;
        D_8010DD30[0].unkA = gMiniGameRects[D_8010CDF0[(u16)gMiniGame.unk14]].unk6;
        GsSortFastSprite(&D_8010DD30[0], gOt2[D_800972FC], 0);
    } else if ((u16)gMiniGame.unk14 == 10) {
        D_8010DD30[0].unkE = gMiniGameRects[D_8010CDF0[0]].unk0;
        D_8010DD30[0].unkF = gMiniGameRects[D_8010CDF0[0]].unk2;
        D_8010DD30[0].unk8 = gMiniGameRects[D_8010CDF0[0]].unk4;
        D_8010DD30[0].unkA = gMiniGameRects[D_8010CDF0[0]].unk6;
        GsSortFastSprite(&D_8010DD30[0], gOt2[D_800972FC], 0);
        GsSortFastSprite(&D_8010DDA0, gOt2[D_800972FC], 0);
    } else if ((u16)gMiniGame.unk14 == 20) {
        D_8010DD30[0].unkE = gMiniGameRects[D_8010CDF0[0]].unk0;
        D_8010DD30[0].unkF = gMiniGameRects[D_8010CDF0[0]].unk2;
        D_8010DD30[0].unk8 = gMiniGameRects[D_8010CDF0[0]].unk4;
        D_8010DD30[0].unkA = gMiniGameRects[D_8010CDF0[0]].unk6;
        GsSortFastSprite(&D_8010DD30[0], gOt2[D_800972FC], 0);
        GsSortFastSprite(&D_8010DE60, gOt2[D_800972FC], 0);
    }
}
