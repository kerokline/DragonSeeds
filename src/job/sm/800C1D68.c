#include "sm.h"
#include "smooth.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __mulsf3 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void WeaponShop_DrawStock(s32 arg0);
void Shop_DrawGearStats(PS1_PARAM(u8, s32) arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

#ifdef VERSION_JP

/* JP adds the row before the index (text) */
#define PRICE_ADJ(n) (*(gShopRowStarts[1] + (n)))
#else

#define PRICE_ADJ(n) (gShopRowStarts[1][(n)])
#endif

extern u8 gShopGearKind;

/* US 0x800C1D68 */
void WeaponShop_Buy(void) {
    float have;
    s16 v;
    s16 i;
    s16 ok = 0;
    s32 sel = 0;
    s32 idx;
    s32 tv;
    s32 t;
    Unk24 *q;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gShopSlideFrame = 0;
        gShopPictureSprite.x = 0xEC;
        gShopGearIndex = 0;
        gWeaponCursorBox.x = -0x90;
        gWeaponCursorBox.y = -0x50;
        gWeaponCursorBox.w = 0xA0;
        gWeaponCursorBox.h = 0x10;
        switch (gSave[0].unk320[0].stage[0]) {
        case 0:
        case 1:
            gShopStockList = 0;
            break;
        case 2:
            gShopStockList = 1;
            break;
        default:
            gShopStockList = 2;
            break;
        }
        switch (gShopGearKind & 1) {
        case 0:
            Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        case 1:
            Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        }
        gWeaponBuyAsk = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        gWeaponCursorBox.b = 0;
        gWeaponCursorBox.g = 0;
        gWeaponCursorBox.r = 0;
        D_8010D29E = 1;
        gShopSlideStep = 0;
        if (gWeaponShopSale != 0) {
            gWeaponBuyRate = 0.8f;
        } else {
            gWeaponBuyRate = 1.0f;
        }
    }
    if (gSprites[7].x < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        v = Shop_SlideDistance(1, gShopSlideStep);
        gSprites[9].x = v;
        gSprites[8].x = v;
        gSprites[7].x = v;
    } else if (gSprites[7].x == 0x100) {
        if (gShopSlideFrame < 16) {
            gShopSlideFrame++;
        } else {
            ok = 1;
        }
        if (ok) {
            if (gWeaponBuyAsk == 0) {
                gWeaponCursorBox.attribute = 0x50000000;
                gWeaponCursorBox.x = -0x90;
                gWeaponCursorBox.w = 0xA0;
                gWeaponCursorBox.h = 0x10;
                gWeaponCursorBox.y = gShopGearIndex * 16 - 0x50;
                t = gFrameCount * 8;
                i = t & 0xF8;
                gWeaponCursorBox.r = gWeaponCursorBox.g = gWeaponCursorBox.b = (t & 0x80) ? 0x1F - i : i + 0x20;
            } else {
                gWeaponCursorBox.r = 0x80;
                gWeaponCursorBox.g = 0x80;
                gWeaponCursorBox.b = 0x80;
            }
            WIDE_ANCHOR(WIDE_LEFT);
            SMOOTH_PULSE(4, gShopGearIndex);
            GsSortBoxFill(&gWeaponCursorBox, &gOt3[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        WeaponShop_DrawStock(0);
    }
    if (gShopPictureSprite.x == 0x28) {
        if (gWeaponBuyAsk == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                Shop_DrawGearStats(PS1_ARG(u8, (gShopWeaponStock[gShopStockList][gShopGearIndex] +
                               gShopRowStarts[0][gShopStockList]) * 2));
                break;
            case 1:
                Shop_DrawGearStats(PS1_ARG(u8, (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                               PRICE_ADJ(gShopStockList)) * 2));
                break;
            }
            if (gShopFrameCount & 8) {
                i = 0;
                gDlgNextIconSprite.w = 8;
                gDlgNextIconSprite.h = 8;
                gDlgNextIconSprite.u = 0xD8;
                gDlgNextIconSprite.y = -0x5C;
                q = &gDlgNextIconSprite;
                WIDE_ANCHOR(WIDE_LEFT);
                for (; i < 2; i++) {
                    q->v = i * 8 - 0x80;
                    q->x = i * 0x66 - 0x78;
                    GsSortFastSprite(q, &gOt2[gActiveBuffer], 1);
                }
                WIDE_ANCHOR(WIDE_CENTER);
            }
        }
        GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 0);
    }
#ifdef VERSION_JP
    /* JP: the last argument depends on the text, and no next-line icon
       (logic) */
    if (gDlgLineDone != 0) {
        /* REFACTOR(count): a local stops thread_jumps from joining this
           test with the next test of gWeaponBuyAsk. */
        s16 on = gWeaponBuyAsk;

        if (on != 0) {
            if (gDlgText == gWeaponCannotEquipText) {
                Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0);
            } else {
                Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
            }
        }
    } else {
        gDlgLineDone = 1;
        Dlg_ResetText();
    }
    if (gWeaponBuyAsk != 0) {
        if (gDlgTextDone != 0) {
            sel = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
    }
#else
    if (gDlgLineDone != 0) {
        if (gWeaponBuyAsk != 0) {
            Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
        }
    } else {
        gDlgLineDone = 1;
        Dlg_ResetText();
    }
    if (gWeaponBuyAsk != 0) {
        if (gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        } else if (gDlgTextDone != 0) {
            sel = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
    }
#endif
    if (gWeaponBuyAsk == 0 && gShopPictureSprite.x == 0x28) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gSave[0].unk320[0].stage[0] <= gShopStockList && gSave[0].unk320[0].kind != 0) {
                gDlgText = gWeaponCannotEquipText;
            } else {
                gDlgText = gWeaponBuyText;
            }
            gDlgLineDone = 0;
            gWeaponBuyAsk = 1;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000003;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            switch (gShopGearKind & 1) {
            case 0:
                if (gShopGearIndex != 0) {
                    gShopGearIndex--;
                } else {
                    gShopGearIndex = gShopWeaponExtra[gShopStockList] + 1;
                }
                break;
            case 1:
                if (gShopGearIndex != 0) {
                    gShopGearIndex--;
                } else {
                    gShopGearIndex = gShopReflectorExtra[gShopStockList];
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            switch (gShopGearKind & 1) {
            case 0:
                if (gShopGearIndex < gShopWeaponExtra[gShopStockList] + 1) {
                    gShopGearIndex++;
                } else {
                    gShopGearIndex = 0;
                }
                break;
            case 1:
                if (gShopGearIndex < gShopReflectorExtra[gShopStockList]) {
                    gShopGearIndex++;
                } else {
                    gShopGearIndex = 0;
                }
                break;
            }
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (gShopStockList != 0) {
                gShopStockList--;
            } else {
                gShopStockList = 2;
            }
            gShopGearIndex = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (gShopStockList < 2) {
                gShopStockList++;
            } else if (gShopStockList == 2) {
                gShopStockList = 0;
            }
            gShopGearIndex = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        }
    } else if (gWeaponBuyAsk != 0 && gDlgTextDone != 0 && sel != 0) {
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gShopSlideStep = 0;
                gShopSlideFrame = 0;
                if (gSave[0].unk320[0].stage[0] > gShopStockList) {
                    gWeaponShopStep = 0x80000007;
                } else {
                    gWeaponShopStep = 0x80000009;
                    switch (gShopGearKind & 1) {
                    case 0:
                        have = gSave[0].unk224;
                        tv = gShopWeaponStats[idx = (gShopWeaponStock[gShopStockList][gShopGearIndex] +
                                               gShopRowStarts[0][gShopStockList]) * 2].price;
                        if (have >= tv * gWeaponBuyRate) {
                            gSave[0].unk224 = have - tv * gWeaponBuyRate;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = gWeaponNoMoneyText;
                            gWeaponShopStep = 9;
                        }
                        break;
                    case 1:
                        have = gSave[0].unk224;
                        tv = gShopReflectorStats[idx = (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                                               PRICE_ADJ(gShopStockList)) * 2].price;
                        if (have >= tv * gWeaponBuyRate) {
                            gSave[0].unk224 = have - tv * gWeaponBuyRate;
                            Snd_PlaySe(9);
                        } else {
                            gDlgText = gWeaponNoMoneyText;
                            gWeaponShopStep = 9;
                        }
                        break;
                    }
                }
            } else {
                gWeaponBuyAsk = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gWeaponBuyAsk = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
        } else if (gPadRepeat & 0x5000) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
