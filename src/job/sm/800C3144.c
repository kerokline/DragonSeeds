#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlidePos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern u8 gShopGearKind;

/* US 0x800C3144 */
void WeaponShop_OldGear(void) {
#ifdef VERSION_JP
    s16 tail[3] = {0x31, 0x69, 0x88};
#else
    s16 tail[2] = {0x5C6, 0x5B0};
#endif
    s32 ok;
    s16 i;

    ok = 0;
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gWeaponHasOld = (gShopGearKind >> 1) & 1;
        if (gWeaponHasOld != 0) {
            switch (gShopGearKind & 1) {
            case 0:
                gWeaponOldPrice = gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].price / 4;
                break;
            case 1:
                gWeaponOldPrice = gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].price / 4;
                break;
            }
            gWeaponOldPriceDigits = 0;
            gWeaponOldPriceRest = 1;
            for (;;) {
                s16 t = gWeaponOldPriceRest;

                if (gWeaponOldPrice < t) {
                    break;
                }
                gWeaponOldPriceRest = t * 10;
                gWeaponOldPriceDigits++;
            }
            gWeaponOldPriceRest = gWeaponOldPrice;
#ifdef VERSION_JP
            for (i = 5; i < 13; i++) {
                if (i <= gWeaponOldPriceDigits + 4) {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][gWeaponOldPriceDigits + 9 - i] = gWeaponOldPriceRest % 10 + 0x21;
                    gWeaponOldPriceRest /= 10;
                } else if (gWeaponOldPriceDigits + 7 >= i) {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][i] = tail[i - (gWeaponOldPriceDigits + 5)];
                } else {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][i] = 0;
                }
            }
#else
            for (i = 0; i < 19; i++) {
                if (i <= gWeaponOldPriceDigits - 1) {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][gWeaponOldPriceDigits - 1 - i] = gWeaponOldPriceRest % 10 + 0x5B6;
                    gWeaponOldPriceRest /= 10;
                } else if (gWeaponOldPriceDigits + 1 >= i) {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][i] = tail[i - gWeaponOldPriceDigits];
                } else {
                    gWeaponOldGearText[SHOP_TOTAL_ROW][i] = 0;
                }
            }
#endif
            gDlgText = gWeaponOldGearText;
            gDlgLineDone = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            gShopSlideFrame = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt((gSave[0].unk320[0].gear[0].unk0 >> 1) + 0x2C, 0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt((gSave[0].unk320[0].gear[1].unk0 >> 1) + 5, 0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else {
            switch (gShopGearKind & 1) {
            case 0:
                gSave[0].unk320[0].gear[0].unk0 = (gShopWeaponPicBase[gShopStockList] +
                                     gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2;
                break;
            case 1:
                gSave[0].unk320[0].gear[1].unk0 = (gShopReflectorPicBase[gShopStockList] +
                                     gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2;
                break;
            }
            gWeaponShopStep = 0x80000002;
        }
    }
    if (gWeaponHasOld != 0) {
        if (gShopSlideFrame < 16) {
            gShopSlideFrame++;
        }
        gPanelBox.g = 0x32;
        gPanelBox.r = 0;
        gPanelBox.b = 0x96;
        gShopPictureSprite.x = gPanelBox.x = Shop_SlidePos(0, 0, gShopSlideFrame, -0x70);
        gPanelBox.y = -0x48;
        gPanelBox.h = 0x68;
        gPanelBox.w = 0x68;
        WIDE_ANCHOR(WIDE_LEFT);
        SMOOTH_SLIDE(7, gPanelBox.x, 0);
        GsSortFastSprite(&gShopPictureSprite, &gOt2[gActiveBuffer], 1);
        GsSortBoxFill(&gPanelBox, &gOt2[gActiveBuffer], 1);
        SMOOTH_SLIDE_END();
        WIDE_ANCHOR(WIDE_CENTER);
        if (gDlgTextDone != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
#ifndef VERSION_JP
        if (gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
            return;
        }
#endif
        if (gDlgTextDone != 0 && ok != 0 && gShopPictureSprite.x == -0x70) {
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    switch (gShopGearKind & 1) {
                    case 0:
                        gSave[0].unk320[0].gear[0].unk0 = (gShopWeaponPicBase[gShopStockList] +
                                             gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2;
                        break;
                    case 1:
                        gSave[0].unk320[0].gear[1].unk0 = (gShopReflectorPicBase[gShopStockList] +
                                             gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2;
                        break;
                    }
                    gSave[0].unk224 += gWeaponOldPrice;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                    gWeaponShopStep = 0x80000002;
                } else {
                    gWeaponShopStep = 0x80000009;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gWeaponShopStep = 0x80000009;
            } else if (gPadRepeat & 0x5000) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    }
}
