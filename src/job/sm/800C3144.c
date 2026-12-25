#include "sm.h"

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
        D_8010D2C2 = (gShopGearKind >> 1) & 1;
        if (D_8010D2C2 != 0) {
            switch (gShopGearKind & 1) {
            case 0:
                D_8010D2BC = gShopWeaponStats[gSave[0].unk320[0].unk6F[0].unk0].price / 4;
                break;
            case 1:
                D_8010D2BC = gShopReflectorStats[gSave[0].unk320[0].unk6F[1].unk0].price / 4;
                break;
            }
            D_8010D2BE = 0;
            D_8010D2C0 = 1;
            for (;;) {
                s16 t = D_8010D2C0;

                if (D_8010D2BC < t) {
                    break;
                }
                D_8010D2C0 = t * 10;
                D_8010D2BE++;
            }
            D_8010D2C0 = D_8010D2BC;
#ifdef VERSION_JP
            for (i = 5; i < 13; i++) {
                if (i <= D_8010D2BE + 4) {
                    D_800FA164[SHOP_TOTAL_ROW][D_8010D2BE + 9 - i] = D_8010D2C0 % 10 + 0x21;
                    D_8010D2C0 /= 10;
                } else if (D_8010D2BE + 7 >= i) {
                    D_800FA164[SHOP_TOTAL_ROW][i] = tail[i - (D_8010D2BE + 5)];
                } else {
                    D_800FA164[SHOP_TOTAL_ROW][i] = 0;
                }
            }
#else
            for (i = 0; i < 19; i++) {
                if (i <= D_8010D2BE - 1) {
                    D_800FA164[SHOP_TOTAL_ROW][D_8010D2BE - 1 - i] = D_8010D2C0 % 10 + 0x5B6;
                    D_8010D2C0 /= 10;
                } else if (D_8010D2BE + 1 >= i) {
                    D_800FA164[SHOP_TOTAL_ROW][i] = tail[i - D_8010D2BE];
                } else {
                    D_800FA164[SHOP_TOTAL_ROW][i] = 0;
                }
            }
#endif
            gDlgText = D_800FA164;
            gDlgLineDone = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            gShopSlideFrame = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt((gSave[0].unk320[0].unk6F[0].unk0 >> 1) + 0x2C, 0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt((gSave[0].unk320[0].unk6F[1].unk0 >> 1) + 5, 0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else {
            switch (gShopGearKind & 1) {
            case 0:
                gSave[0].unk320[0].unk6F[0].unk0 = (gShopWeaponPicBase[gShopStockList] +
                                     gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2;
                break;
            case 1:
                gSave[0].unk320[0].unk6F[1].unk0 = (gShopReflectorPicBase[gShopStockList] +
                                     gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2;
                break;
            }
            gWeaponShopStep = 0x80000002;
        }
    }
    if (D_8010D2C2 != 0) {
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
        GsSortFastSprite(&gShopPictureSprite, &gOt2[gActiveBuffer], 1);
        GsSortBoxFill(&gPanelBox, &gOt2[gActiveBuffer], 1);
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
                        gSave[0].unk320[0].unk6F[0].unk0 = (gShopWeaponPicBase[gShopStockList] +
                                             gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2;
                        break;
                    case 1:
                        gSave[0].unk320[0].unk6F[1].unk0 = (gShopReflectorPicBase[gShopStockList] +
                                             gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2;
                        break;
                    }
                    gSave[0].unk224 += D_8010D2BC;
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
