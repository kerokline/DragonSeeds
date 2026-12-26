#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

void JunkShop_DrawGearOffer(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800CA510 */
void JunkShop_SellTrophy(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gJunkTrophyRefusals = gSave[0].unk238 >> 2;
        switch (gJunkTrophyRefusals) {
        case 0:
            gDlgText = gJunkTrophyFirstText;
            break;
        case 4:
            gDlgText = gJunkMadeGearText;
            break;
        default:
            gDlgText = gJunkTrophyAgainText;
            break;
        }
        gDlgLineDone = 0;
        gJunkTrophyAnswered = 0;
        gJunkTrophyHostReady = 0;
        gJunkTrophySold = 0;
        gShopSlideFrame = 0;
        gChoiceFrames = 0;
    }
    if (gSprites[7].x > 0) {
        if (gFade.unk6 == 0 && gFade.unk0 == 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            gSprites[7].x = gSprites[8].x = gSprites[9].x =
                Shop_SlideDistance(0, gShopSlideStep);
        }
        if (gSprites[7].x == 0) {
            gJunkTrophyHostReady = 1;
        }
    }
    if (gDlgTextHasMore != 0 && gJunkTrophyRefusals != 4) {
        Dlg_DrawNextIcon();
    }
    if (gFade.unk6 == 0 && gFade.unk0 == 0 && gJunkTrophyRefusals == 4) {
        if (gJunkTrophyAnswered == 0) {
            if (gShopSlideFrame < 16) {
                gShopSlideFrame++;
            }
        } else if (gShopSlideFrame != 0) {
            gShopSlideFrame--;
        }
        JunkShop_DrawGearOffer();
    }
    if (gJunkTrophyHostReady == 0 || gDlgTextDone == 0) {
        return;
    }
    if (gJunkTrophyRefusals == 4) {
        Dlg_DrawNextIcon();
        if (gPadPressed & SM_PAD_CLOSE) {
            Snd_PlaySe(3);
            gJunkShopStep = 0x80000008;
        }
    } else if (gJunkTrophyAnswered == 0) {
        if (Menu_DrawChoices(gChoiceCursor, 0, 2) == 0) {
            return;
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gDlgText = gJunkTrophySoldText;
                gDlgLineDone = 0;
                gJunkTrophySold = 1;
            } else {
                gDlgLineDone = 0;
                gJunkTrophySold = 0;
                gDlgText = gJunkTrophyRefusedTexts[gJunkTrophyRefusals];
            }
            gJunkTrophyAnswered = 1;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gDlgLineDone = 0;
            gJunkTrophyAnswered = 1;
            gJunkTrophySold = 0;
            gDlgText = gJunkTrophyRefusedTexts[gJunkTrophyRefusals];
        } else if (gPadRepeat & 0x5000) {
            if (gDlgTextDone != 0) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextHasMore != 0) {
            Snd_PlaySe(0);
        }
        if (gJunkTrophySold != 0) {
            gSave[0].unk224 += 5000;
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
            Snd_PlaySe(9);
            gSave[0].unk238 = 0;
        } else {
            gSave[0].unk238 &= 3;
            gSave[0].unk238 |= ++gJunkTrophyRefusals << 2;
        }
        gJunkShopStep = 0x80000014;
    }
}
