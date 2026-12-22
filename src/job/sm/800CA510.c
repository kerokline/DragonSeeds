#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void JunkShop_DrawGearOffer(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern u8 D_8010D374;
extern void *gDlgText;
extern u8 D_800FE198[];
extern u8 D_800FE314[];
extern u8 D_800FE8E0[];
extern u8 D_800FE3AC[];
extern void *D_80100BC0[];
extern u8 gDlgLineDone;
extern s16 D_8010D370;
extern s16 D_8010D36E;
extern s16 D_8010D372;
extern u8 D_8010D322;
extern s32 gChoiceFrames;
extern u8 gShopSlideStep;
extern u8 gChoiceCursor;
extern s32 gDlgTextHasMore;
extern s32 gDlgTextState[];

/* US 0x800CA510 */
void JunkShop_SellTrophy(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        D_8010D374 = gSave[0].unk238 >> 2;
        switch (D_8010D374) {
        case 0:
            gDlgText = D_800FE198;
            break;
        case 4:
            gDlgText = D_800FE8E0;
            break;
        default:
            gDlgText = D_800FE314;
            break;
        }
        gDlgLineDone = 0;
        D_8010D370 = 0;
        D_8010D36E = 0;
        D_8010D372 = 0;
        D_8010D322 = 0;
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
            D_8010D36E = 1;
        }
    }
    if (gDlgTextHasMore != 0 && D_8010D374 != 4) {
        Dlg_DrawNextIcon();
    }
    if (gFade.unk6 == 0 && gFade.unk0 == 0 && D_8010D374 == 4) {
        if (D_8010D370 == 0) {
            if (D_8010D322 < 16) {
                D_8010D322++;
            }
        } else if (D_8010D322 != 0) {
            D_8010D322--;
        }
        JunkShop_DrawGearOffer();
    }
    if (D_8010D36E == 0 || gDlgTextState[6] == 0) {
        return;
    }
    if (D_8010D374 == 4) {
        Dlg_DrawNextIcon();
        if (gPadPressed & SM_PAD_CLOSE) {
            Snd_PlaySe(3);
            gJunkShopStep = 0x80000008;
        }
    } else if (D_8010D370 == 0) {
        if (Menu_DrawChoices(gChoiceCursor, 0, 2) == 0) {
            return;
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gDlgText = D_800FE3AC;
                gDlgLineDone = 0;
                D_8010D372 = 1;
            } else {
                gDlgLineDone = 0;
                D_8010D372 = 0;
                gDlgText = D_80100BC0[D_8010D374];
            }
            D_8010D370 = 1;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gDlgLineDone = 0;
            D_8010D370 = 1;
            D_8010D372 = 0;
            gDlgText = D_80100BC0[D_8010D374];
        } else if (gPadRepeat & 0x5000) {
            if (gDlgTextState[6] != 0) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextState[7] != 0) {
            Snd_PlaySe(0);
        }
        if (D_8010D372 != 0) {
            gSave[0].unk224 += 5000;
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
            Snd_PlaySe(9);
            gSave[0].unk238 = 0;
        } else {
            gSave[0].unk238 &= 3;
            gSave[0].unk238 |= ++D_8010D374 << 2;
        }
        gJunkShopStep = 0x80000014;
    }
}
