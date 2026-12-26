#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers (__floatsidf, __addsf3 and others).
 * The region map gives their US exe addresses.
 */

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Item_RaiseStat(s16 *p, s16 a, s16 b);
void JunkShop_DrawItems(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

#ifdef VERSION_JP
/* JP-only: five glyphs after a number. JP 0x800C6144 (US 0x800C8AEC)
 * copies it too, so it is a file-scope object, not a local initializer. */
typedef struct {
    s16 v[5];
} Tail5;
const Tail5 gJunkUnitTail = {{0x042C, 0x006A, 0x0081, 0x007D, 0x007A}};
#endif

/* JP digit glyphs start at 0x21, US digit glyphs at 0x5B6. Case 7 writes
 * its digit to text[3] on JP and to text[0] on US. */
#ifdef VERSION_JP
#define DIGIT_0 0x21
#define DIGIT_0F 33.0f
#define C7 3
#else
#define DIGIT_0 0x5B6
#define DIGIT_0F 1462.0f
#define C7 0
#endif

/* US 0x800C7BFC */
void JunkShop_UseItem(void) {
    float f;
    s16 t;
    s16 q;
    s16 i;
#ifdef VERSION_JP
    Tail5 b1 = gJunkUnitTail;
    s16 b2[4] = {0x00B3, 0x00D4, 0x00E8, 0x007E};
#endif

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if (gSave[0].unk224 >= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]]) {
            if ((gJunkDayItems[gJunkItemCursor] == 8 &&
                 (gSave[0].unk320[0].gear[0].unk0 == 100 || gSave[0].unk320[0].gear[0].unk0 % 2)) ||
                (gJunkDayItems[gJunkItemCursor] == 9 &&
                 (gSave[0].unk320[0].gear[1].unk0 == 0x4E || gSave[0].unk320[0].gear[1].unk0 % 2))) {
            } else if (gJunkItemsLeft == 3) {
                gJunkItemsLeft = 2 - gJunkItemCursor;
            } else {
                gJunkItemsLeft = 0;
            }
            switch (gJunkDayItems[gJunkItemCursor]) {
            case 0:
            case 1:
            case 2:
                if (gJunkDayItems[gJunkItemCursor] == gSave[0].unk320[0].type) {
                    f = ((gSave[0].unk320[0].unk46 + gSave[0].unk320[0].unk48 * 0.01) * 0.04) *
                        (gSave[0].unk320[0].unk5A + gSave[0].unk320[0].unk5C * 0.01);
                    t = f;
                    gSave[0].unk320[0].unk46 += t;
                    gSave[0].unk320[0].unk48 += (s16)(f - t) * 100;
                    if (gSave[0].unk320[0].unk46 >= 1000) {
                        f = f - (gSave[0].unk320[0].unk46 - 999);
                        gSave[0].unk320[0].unk46 = 999;
                        gSave[0].unk320[0].unk48 = 99;
                    }
                    if (f >= 1.0f) {
                        Snd_PlaySe(11);
                    }
                    t = f;
                    q = t / 10;
#ifdef VERSION_JP
                    if (q == 0) {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[6] = t + 0x21;
                        for (i = 7; i < 11; i++) {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = b2[i - 7];
                        }
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[11] = 0;
                    } else {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[6] = q + 0x21;
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[7] =
                            t - (s16)(f / 10.0f) * 10 + 0x21;
                        for (i = 8; i < 12; i++) {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = b2[i - 8];
                        }
                    }
                } else {
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[6] = 0x21;
                    for (i = 7; i < 11; i++) {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = b2[i - 7];
                    }
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[11] = 0;
                }
#else
                    if (q == 0) {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[0] = t + 0x5B6;
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
                        }
                    } else {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[0] = q + 0x5B6;
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] =
                            t - (s16)(f / 10.0f) * 10 + 0x5B6;
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
                        }
                    }
                } else {
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[0] = 0x5B6;
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] = 0x5B0;
                    for (i = 2; i < 18; i++) {
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[i] = 0;
                    }
                }
#endif
                gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                Snd_PlaySe(9);
                break;
            case 3:
            case 4:
            case 5:
                switch (gJunkDayItems[gJunkItemCursor]) {
                case 3:
                    Item_RaiseStat(&gSave[0].unk320[0].unk42, gSave[0].unk320[0].unk56,
                                  gSave[0].unk320[0].unk58);
                    break;
                case 4:
                    Item_RaiseStat(&gSave[0].unk320[0].unk3A, gSave[0].unk320[0].unk4E,
                                  gSave[0].unk320[0].unk50);
                    break;
                case 5:
                    Item_RaiseStat(&gSave[0].unk320[0].unk3E, gSave[0].unk320[0].unk52,
                                  gSave[0].unk320[0].unk54);
                    break;
                }
                gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                Snd_PlaySe(9);
                break;
            case 6:
                if (gSave[0].unk320[0].attacks >= 99 || gSave[0].unk320[0].kind == 2) {
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[3] = DIGIT_0;
                } else {
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].attacks++;
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[3] = DIGIT_0 + 1;
                }
                gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                Snd_PlaySe(9);
                break;
            case 7:

                if (gSave[0].unk320[0].kind < 2) {
                    if (gSave[0].unk320[0].wisdom >= 0x5F) {
                        f = 99 - gSave[0].unk320[0].wisdom;
                        gSave[0].unk320[0].wisdom = 99;
                        if (f >= 0.0f) {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[C7] = f + DIGIT_0F;
                        } else {
                            JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[C7] = DIGIT_0;
                        }
                        if (f != 0.0f) {
                            Snd_PlaySe(11);
                        }
                    } else {
                        Snd_PlaySe(11);
                        gSave[0].unk320[0].wisdom += 5;
                        JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[C7] = DIGIT_0 + 5;
                    }
                } else {
                    JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[C7] = DIGIT_0;
                }
#ifndef VERSION_JP
                JUNK_PRICE(gJunkDayItems[gJunkItemCursor])[1] = 0x5B0;
#endif
                gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                Snd_PlaySe(9);
                break;
            case 8:
                if (gSave[0].unk320[0].gear[0].unk0 == 100) {
                    gDlgText = gJunkNoGearText;
                    break;
                }
                switch (gSave[0].unk320[0].gear[0].unk0 & 1) {
                case 0:
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].gear[0].unk0++;
                    gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                    Snd_PlaySe(9);
                    f = gJunkWeaponStats[gSave[0].unk320[0].gear[0].unk0].power -
                        gJunkWeaponStats[gSave[0].unk320[0].gear[0].unk0 - 1].power;
                    q = f / 10.0f;
#ifdef VERSION_JP
                    if (q == 0) {
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][6] = f + 33.0f;
                        for (i = 7; i < 11; i++) {
                            gJunkWeaponEffectText[JUNK_PRICE_ROW][i] = b2[i - 7];
                        }
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][11] = 0;
                    } else {
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][6] = q + 0x21;
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][7] = (f - q * 10) + 33.0f;
                        for (i = 8; i < 12; i++) {
                            gJunkWeaponEffectText[JUNK_PRICE_ROW][i] = b2[i - 8];
                        }
                    }
#else
                    if (q == 0) {
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][0] = f + 1462.0f;
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            gJunkWeaponEffectText[JUNK_PRICE_ROW][i] = 0;
                        }
                    } else {
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][0] = q + 0x5B6;
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][1] = (f - q * 10) + 1462.0f;
                        gJunkWeaponEffectText[JUNK_PRICE_ROW][2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            gJunkWeaponEffectText[JUNK_PRICE_ROW][i] = 0;
                        }
                    }
#endif
                    gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                    break;
                case 1:
                    gDlgText = gJunkLimitText;
                    break;
                }
                break;
            case 9:
                if (gSave[0].unk320[0].gear[1].unk0 == 0x4E) {
                    gDlgText = gJunkNoGearText;
                    break;
                }
                switch (gSave[0].unk320[0].gear[1].unk0 & 1) {
                case 0:
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].gear[1].unk0++;
                    gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[gJunkItemCursor]];
                    Snd_PlaySe(9);
                    f = gJunkReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate -
                        gJunkReflectorStats[gSave[0].unk320[0].gear[1].unk0 - 1].rate;
                    q = f / 10.0f;
#ifdef VERSION_JP
                    if (q == 0) {
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][4] = f + 33.0f;
                        for (i = 5; i < 10; i++) {
                            gJunkReflectorEffectText[JUNK_PRICE_ROW][i] = b1.v[i - 5];
                        }
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][10] = 0;
                    } else {
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][4] = q + 0x21;
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][5] = (f - q * 10) + 33.0f;
                        for (i = 6; i < 11; i++) {
                            gJunkReflectorEffectText[JUNK_PRICE_ROW][i] = b1.v[i - 6];
                        }
                    }
#else
                    if (q == 0) {
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][0] = f + 1462.0f;
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            gJunkReflectorEffectText[JUNK_PRICE_ROW][i] = 0;
                        }
                    } else {
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][0] = q + 0x5B6;
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][1] = (f - q * 10) + 1462.0f;
                        gJunkReflectorEffectText[JUNK_PRICE_ROW][2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            gJunkReflectorEffectText[JUNK_PRICE_ROW][i] = 0;
                        }
                    }
#endif
                    gDlgText = gJunkEffectTexts[gJunkDayItems[gJunkItemCursor]];
                    break;
                case 1:
                    gDlgText = gJunkLimitText;
                    break;
                }
                break;
            }
        } else {
            gDlgText = gJunkNoMoneyText;
        }
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        gShopSlideFrame = 14;
        gDlgNextIconSprite.w = 0x10;
        gDlgNextIconSprite.h = 0x10;
        gDlgNextIconSprite.v = 0x90;
        gDlgNextIconSprite.x = -8;
        gDlgNextIconSprite.y = 0x58;
    }
    if (gPanelBox.x < 0xDC && gShopSlideFrame < 0x20) {
        gShopSlideFrame++;
        JunkShop_DrawItems();
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    } else if (gDlgTextDone != 0) {
        gDlgNextIconSprite.u = (gFrameCount * 2 & 0x10) - 0x20;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&gDlgNextIconSprite, &gOt2[gActiveBuffer], 1);
        WIDE_ANCHOR(WIDE_CENTER);
    } else {
        return;
    }
#ifdef VERSION_JP
    if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
#else
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
#endif
        Snd_PlaySe(3);
        if (gJunkItemsLeft == 0) {
            gJunkShopStep = 0x80000004;
        } else {
            gJunkShopStep = 0x80000002;
        }
    }
}
