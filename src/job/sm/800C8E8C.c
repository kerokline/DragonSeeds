#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawGearStats(s32 arg0);
void JunkShop_DrawGearOffer(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 gShopGearKind;

/* US 0x800C8E8C */
void JunkShop_BuyGear(void) {
    s32 ok = 0;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gShopSlideFrame = 0;
        gJunkGearPhase = 0;
        gJunkGearSlideDone = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        gShopSlideStep = 0;
    }
    if (gSprites[7].x < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(1, gShopSlideStep);
    } else if (gSprites[7].x == 0x100) {
        if (gShopSlideFrame < 16) {
            gShopSlideFrame++;
        } else {
            gJunkGearSlideDone = 1;
        }
        JunkShop_DrawGearOffer();
    }
    if (gJunkGearSlideDone != 0) {
        if (gJunkGearPhase == 0) {
            Shop_DrawGearStats(gShopGearIndex);
        } else if (gDlgLineDone != 0) {
            Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
        } else {
            gDlgLineDone = 1;
            Dlg_ResetText();
        }
        GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 0);
    }
    if (gDlgTextDone != 0) {
        switch (gJunkGearPhase) {
        case 1:
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            break;
        case 2:
            Dlg_DrawNextIcon();
            break;
        }
    }
    if (gJunkGearPhase == 0 && gJunkGearSlideDone != 0) {
        if ((gPadPressed & SM_PAD_OK) && gDlgTextDone != 0) {
            Snd_PlaySe(1);
            if (gSave[0].unk320[0].stage[0] > gShopStockList) {
                gDlgText = gJunkBuyText;
            } else {
                gDlgText = gJunkCannotEquipBuyText;
            }
            gDlgLineDone = 0;
            gJunkGearPhase = 1;
        } else if ((gPadPressed & SM_PAD_BACK) && gDlgTextDone != 0) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000002;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
            gShopSlideFrame = 15;
        }
    } else if (gJunkGearPhase == 1 && gDlgTextDone != 0 && ok) {
        if (gPadPressed & SM_PAD_OK) {
            if (gChoiceCursor == 0) {
                Snd_PlaySe(1);
                if (gSave[0].unk320[0].stage[0] > gShopStockList) {
                    gJunkShopStep = 0x80000008;
                } else {
                    gJunkShopStep = 0x8000000A;
                    switch (gShopGearKind & 1) {
                    case 0:
                        if (gSave[0].unk224 >= gJunkWeaponStats[gShopGearIndex].price) {
                            gSave[0].unk224 -= gJunkWeaponStats[gShopGearIndex].price;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = gJunkNoMoneyText;
                            gDlgLineDone = 0;
                            gJunkShopStep = 10;
                        }
                        break;
                    case 1:
                        if (gSave[0].unk224 >= gJunkReflectorStats[gShopGearIndex].price) {
                            gSave[0].unk224 -= gJunkReflectorStats[gShopGearIndex].price;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = gJunkNoMoneyText;
                            gDlgLineDone = 0;
                            gJunkShopStep = 10;
                        }
                        break;
                    }
                    gShopSlideStep = 0;
                    gShopSlideFrame = 16;
                }
            } else {
                Snd_PlaySe(1);
                gChoiceFrames = 0;
                gChoiceCursor = 0;
                gJunkGearPhase = 2;
                gDlgText = gJunkRefusedTexts[Rng_Range(4)];
                gDlgLineDone = 0;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            gJunkGearPhase = 2;
            gDlgText = gJunkRefusedTexts[Rng_Range(4)];
            gDlgLineDone = 0;
        } else if (gPadRepeat & 0x5000) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    } else if (gJunkGearPhase == 2 && gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gShopMenuFrames = 0;
        gShopSlideStep = 0;
        gShopSlideFrame = 15;
        gJunkShopStep = 0x80000002;
    }
}
