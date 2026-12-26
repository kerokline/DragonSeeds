#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

void Dlg_ResetText(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800CBDB8 */
void Reception_Greet(void) {
    s32 ok = 0;
    u32 t;

    if (gReceptionStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gReceptionStep &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        gChoiceFrames = 0;
        t = gSave[0].unkC44 >> 15;
        gReceptionVisited = t;
        gDlgText = gReceptionGreetTexts[t];
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0 && gSprites[6].r == 0x80 &&
        gNameEntryX == 0x240) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0) {
            if (!(gSave[0].unkC44 >> 15)) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            } else {
                Dlg_DrawNextIcon();
            }
        } else if (gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        }
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gReceptionVisited == 0) {
                if (ok) {
                    gReceptionStep = gChoiceCursor + 0x80000001;
                    Snd_PlaySe(1);
                    gChoiceCursor = 0;
                    Dlg_ResetText();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gReceptionVisited == 0) {
                if (ok) {
                    Snd_PlaySe(4);
                    gReceptionStep = 0x80000002;
                    Dlg_ResetText();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gReceptionVisited == 0 && ok) {
            gReceptionStep = gChoiceCursor + 0x80000001;
            Snd_PlaySe(1);
            gChoiceCursor = 0;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x10) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gReceptionVisited == 0 && ok) {
            Snd_PlaySe(4);
            gReceptionStep = 0x80000002;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x80) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gReceptionVisited != 0) {
            Snd_PlaySe(3);
            gReceptionStep = 0x80000001;
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (gReceptionVisited == 0 && ok && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
