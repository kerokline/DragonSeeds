#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D6690 */
void Lab_Explain(s32 *arg0) {
    LabSteps tbl = gLabExplainSteps;

    if (*arg0 < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        *arg0 &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        gDlgText = gLabExplainTexts[(gLabRoom & 0xF) - 2];
    }
#ifdef VERSION_JP
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0 && gSprites[6].r == 0x80 &&
            (gDlgTextDone != 0 || gDlgTextHasMore != 0)) {
#else
    if (gFade.unk6 == 0 && gFade.unk0 == 0 && gDlgLineDone != 0) {
        if (gSprites[6].r == 0x80 && (gDlgTextDone != 0 || gDlgTextHasMore != 0)) {
#endif
            gDlgNextIconSprite.h = gDlgNextIconSprite.w = 0x10;
            gDlgNextIconSprite.v = 0x90;
            gDlgNextIconSprite.x = 8 + WIDE_TEXT_MORE;
            gDlgNextIconSprite.y = 0x58;
            gDlgNextIconSprite.u = (gFrameCount * 2 & 0x10) - 0x20;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&gDlgNextIconSprite, &gOt1[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(3);
            *arg0 = tbl.unk0[(gLabRoom & 0xF) - 2];
        }
    }
}
