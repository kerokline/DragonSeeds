#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

typedef struct {
    s32 unk0[3];
} Unk12;

extern Unk12 D_8009FC80;
extern u8 gDlgLineDone;
extern void *gDlgText;
extern void *D_8010AE34[];
extern s32 gLabRoom;
extern UnkD128 gDlgTextState;
extern Unk24 D_8010DB20;
extern s32 gDlgTextDone;
extern u8 gShopMenuOpen;

/* US 0x800D6690 */
void Lab_Explain(s32 *arg0) {
    Unk12 tbl = D_8009FC80;

    if (*arg0 < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        *arg0 &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        gDlgText = D_8010AE34[(gLabRoom & 0xF) - 2];
    }
#ifdef VERSION_JP
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0 && gSprites[6].r == 0x80 &&
            (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0)) {
#else
    if (gFade.unk6 == 0 && gFade.unk0 == 0 && gDlgLineDone != 0) {
        if (gSprites[6].r == 0x80 && (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0)) {
#endif
            D_8010DB20.h = D_8010DB20.w = 0x10;
            D_8010DB20.v = 0x90;
            D_8010DB20.x = 8;
            D_8010DB20.y = 0x58;
            D_8010DB20.u = (gFrameCount * 2 & 0x10) - 0x20;
            GsSortSprite(&D_8010DB20, &gOt1[D_800972FC], 1);
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(3);
            *arg0 = tbl.unk0[(gLabRoom & 0xF) - 2];
        }
    }
}
