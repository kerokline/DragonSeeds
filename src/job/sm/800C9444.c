#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void JunkShop_DrawGearOffer(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 gShopGearKind;

/* US 0x800C9444 */
void JunkShop_AskEquip(void) {
    s32 sel;
    s32 ok;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if ((gSave[0].unk238 >> 2) == 4) {
            gJunkEquipPaid = 1;
            gJunkEquipPhase = 1;
        } else {
            switch (sel = gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk224 >= gJunkWeaponStats[gShopGearIndex].price) {
                    gSave[0].unk224 -= gJunkWeaponStats[gShopGearIndex].price;
                    Snd_PlaySe(9);
                    gJunkEquipPaid = 1;
                } else {
                    gJunkEquipPaid = 0;
                }
                break;
            case 1:
                if (gSave[0].unk224 >= gJunkReflectorStats[gShopGearIndex].price) {
                    gSave[0].unk224 -= gJunkReflectorStats[gShopGearIndex].price;
                    Snd_PlaySe(9);
                    gJunkEquipPaid = sel;
                } else {
                    gJunkEquipPaid = 0;
                }
                break;
            }
            gJunkEquipPhase = 0;
        }
        gDlgText = gDlgEmptyLine;
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        gShopSlideFrame = 16;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
    }
    if (gShopSlideFrame < 32) {
        gShopSlideFrame++;
        JunkShop_DrawGearOffer();
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        if ((gSprites[7].x = gSprites[8].x = gSprites[9].x =
                 Shop_SlideDistance(0, gShopSlideStep)) == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                ok = gSave[0].unk239[gShopGearIndex] < 200;
                break;
            case 1:
                ok = gSave[0].unk29D[gShopGearIndex] < 200;
                break;
            default:
                goto check;
            }
            if (!ok) {
                gJunkShopStep = 0x8000000A;
            }
        }
    } else {
        if (gJunkEquipPhase == 0) {
            if (gJunkEquipPaid == 0) {
                gDlgText = gJunkNoMoneyText;
                gDlgLineDone = 0;
                gJunkEquipPhase = 2;
            } else {
                if (gSave[0].unk320[0].unk0 == 0) {
                    gJunkShopStep = 0x8000000A;
                } else {
                    gDlgText = gJunkBoughtTexts[Rng_Range(4)];
                    gDlgLineDone = 0;
                }
                gJunkEquipPhase = 1;
            }
        } else if (gSave[0].unk238 >= 2) {
            gSave[0].unk238 = 0;
        }
        if (gJunkEquipPaid == 0 && gDlgTextDone != 0) {
            Dlg_DrawNextIcon();
        }
    }
check:
    if (gJunkEquipPaid != 0) {
        if (gDlgTextDone != 0) {
            if (gJunkEquipPhase == 1) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gDlgText = gJunkEquipText;
                    gDlgLineDone = 0;
                    gJunkEquipPhase = 2;
                } else if ((gSave[0].unk238 >> 2) == 4 && gShopSlideFrame >= 32) {
                    gDlgText = gJunkEquipText;
                    gDlgLineDone = 0;
                    gJunkEquipPhase = 2;
                }
                if ((gSave[0].unk238 >> 2) != 4) {
                    Dlg_DrawNextIcon();
                }
            } else if (gJunkEquipPhase == 2) {
                if (Menu_DrawChoices(gChoiceCursor, 0, 2) == 0) {
                    return;
                }
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (gChoiceCursor == 0) {
                        switch (gShopGearKind & 1) {
                        case 0:
                            if (gSave[0].unk320[0].unk6F[0].unk0 != 100 &&
                                gSave[0].unk320[0].unk28[0] > gShopStockList) {
                                gShopGearKind |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        case 1:
                            if (gSave[0].unk320[0].unk6F[1].unk0 != 0x4E &&
                                gSave[0].unk320[0].unk28[0] > gShopStockList) {
                                gShopGearKind |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        }
                    } else {
                        gJunkShopStep = 0x8000000A;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gJunkShopStep = 0x8000000A;
                } else if ((gPadRepeat & 0x5000) && gDlgTextDone != 0) {
                    Snd_PlaySe(0);
                    gChoiceCursor ^= 1;
                }
            }
            return;
        }
        if (gJunkEquipPaid != 0) {
            return;
        }
    }
    if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gJunkShopStep = 0x80000002;
    }
}
