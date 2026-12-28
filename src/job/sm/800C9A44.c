#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);

extern u8 gShopGearKind;

/* US 0x800C9A44 */
void JunkShop_OldGear(void) {
#ifdef VERSION_JP
    s16 tail[6] = {0x31, 0x6D, 0xA7, 0x62, 0x85, 0x15};
#else
    s16 tail[2] = {0x5C6, 0x5B0};
#endif
    s32 ok;
    s16 i;
    /* The temps keep fold() from moving the constants: retail adds -7, -4
       and -0x37 before the subtract. */
    s32 t;

    ok = 0;
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if (gSave[0].unk320[0].stage[0] <= gShopStockList) {
            gJunkCanEquip = 0;
            gJunkHasOld = 1;
            gDlgText = gJunkCannotEquipText;
            gDlgLineDone = 0;
        } else {
            gJunkCanEquip = 1;
            gJunkHasOld = (gShopGearKind >> 1) & 1;
            if (gJunkHasOld != 0) {
                switch (gShopGearKind & 1) {
                case 0:
                    gJunkOldPrice = gJunkWeaponStats[gSave[0].unk320[0].gear[0].unk0].price / 4;
                    break;
                case 1:
                    gJunkOldPrice = gJunkReflectorStats[gSave[0].unk320[0].gear[1].unk0].price / 4;
                    break;
                }
                gJunkOldPriceDigits = 0;
                gJunkOldPriceRest = 1;
                for (;;) {
                    s16 t = gJunkOldPriceRest;

                    if (gJunkOldPrice < t) {
                        break;
                    }
                    gJunkOldPriceRest = t * 10;
                    gJunkOldPriceDigits++;
                }
                gJunkOldPriceRest = gJunkOldPrice;
#ifdef VERSION_JP
                for (i = 0; i < 13; i++) {
                    if (i < gJunkOldPriceDigits) {
                        gJunkOldGearText[JUNK_TOTAL_ROW][gJunkOldPriceDigits - (i + 1)] = gJunkOldPriceRest % 10 + 0x21;
                        gJunkOldPriceRest /= 10;
                    } else if (i < gJunkOldPriceDigits + 6) {
                        gJunkOldGearText[JUNK_TOTAL_ROW][i] = tail[i - gJunkOldPriceDigits];
                    } else {
                        gJunkOldGearText[JUNK_TOTAL_ROW][i] = 0;
                    }
                }
#else
                for (i = 4; i < 19; i++) {
                    if (i <= gJunkOldPriceDigits + 3) {
                        s32 t = i - 7;

                        gJunkOldGearText[JUNK_TOTAL_ROW][gJunkOldPriceDigits - t] = gJunkOldPriceRest % 10 + 0x5B6;
                        gJunkOldPriceRest /= 10;
                    } else if (gJunkOldPriceDigits + 5 >= i) {
                        s32 t;

                        gJunkOldGearText[JUNK_TOTAL_ROW][i] = tail[(t = i - 4) - gJunkOldPriceDigits];
                    } else {
                        gJunkOldGearText[JUNK_TOTAL_ROW][i] = 0;
                    }
                }
#endif
                gDlgText = gJunkOldGearText;
                gDlgLineDone = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                gShopSlideFrame = 0;
                Tim_LoadEntryAt((gSave[0].unk320[0].gear[gShopGearKind & 1].unk0 >> 1) -
                                  (t = (gShopGearKind & 1) * 39 - 0x37),
                              0x280, 0, 0x2C0, 0x1F9);
            } else {
                gSave[0].unk320[0].gear[gShopGearKind & 1].unk0 = gShopGearIndex;
                gJunkShopStep = 0x80000004;
                gJunkItemsLeft = 0;
            }
        }
    }
    if (gJunkHasOld != 0) {
        if (gJunkCanEquip != 0 && gShopSlideFrame < 14) {
            gShopSlideFrame++;
        }
        gPanelBox.g = 0x32;
        gPanelBox.b = 0x96;
        gPanelBox.y = -0x48;
        gPanelBox.r = 0;
        gPanelBox.h = 0x68;
        gPanelBox.w = 0x68;
        gShopPictureSprite.x = gPanelBox.x = (14 - gShopSlideFrame) * (gShopSlideFrame - 14) - 0x70;
        WIDE_ANCHOR(WIDE_LEFT);
        SMOOTH_SLIDE(7, gPanelBox.x, 0);
        GsSortFastSprite(&gShopPictureSprite, &gOt2[gActiveBuffer], 1);
        GsSortBoxFill(&gPanelBox, &gOt2[gActiveBuffer], 1);
        SMOOTH_SLIDE_END();
        WIDE_ANCHOR(WIDE_CENTER);
        if (gJunkCanEquip != 0) {
            if (gDlgTextDone != 0) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            }
        } else if (gDlgTextDone != 0 && gDlgLineDone != 0) {
            Dlg_DrawNextIcon();
        }
        if (gJunkCanEquip != 0) {
#ifdef VERSION_JP
            if (gDlgTextDone != 0 && ok != 0) {
#else
            if (gDlgTextHasMore != 0) {
                Dlg_DrawNextIcon();
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                }
                return;
            }
            if (gDlgTextDone != 0 && ok != 0) {
#endif
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (gChoiceCursor == 0) {
                        gSave[0].unk320[0].gear[gShopGearKind & 1].unk0 = gShopGearIndex;
                        gSave[0].unk224 += gJunkOldPrice;
                        if (gSave[0].unk224 > 99999999) {
                            gSave[0].unk224 = 99999999;
                        }
                        Snd_PlaySe(9);
                        gJunkShopStep = 0x80000004;
                        gJunkItemsLeft = 0;
                    } else {
                        gJunkShopStep = 0x8000000A;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gJunkShopStep = 0x8000000A;
                } else if (gPadRepeat & 0x5000) {
                    Snd_PlaySe(0);
                    gChoiceCursor ^= 1;
                }
                return;
            }
        }
        if (gJunkCanEquip == 0 && gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            Snd_PlaySe(3);
            gJunkShopStep = 0x8000000A;
        }
    }
}
