#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800C6A84 */
void JunkShop_Greet(void) {
    s16 v;
    GlyphS **t;
    s32 n;
    void *p;

    if (gJunkShopStep < 0 && gFade.unk6 == 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gJunkShopOpen = Rng_Range(2);
        gJunkSecondText = 0;
        gJunkHostReady = 0;
        gJunkTitlePictureShown = 0;
        gJunkGiftGiven = 0;
        if (gSave[0].unkC48 >> 15) {
            if (gSave[0].unk320[0].kind != 0 &&
                ((gSave[0].unk224 < 40 && gSave[0].unk320[0].gear[0].unk0 == 100 &&
                  gSave[0].unk320[0].gear[1].unk0 == 78) ||
                 (gSave[0].unk224 < 10 && gSave[0].unk320[0].gear[0].unk0 == 100) ||
                 (gSave[0].unk224 < 30 && gSave[0].unk320[0].gear[1].unk0 == 78))) {
                if (gSave[0].unk320[0].awake == 0 && (u8 *)gSave[0].unk320[0].age != 0) {
#ifdef VERSION_JP
                    gDlgText = gJunkClosedTexts[Rng_Range(4)];
#else
                    n = 4;
                    t = gJunkClosedTexts;
                    gDlgText = t[Rng_Range(n)];
#endif
                } else {
                    gJunkGiftGiven = 1;
                    gJunkShopOpen = 0;
                    gSave[0].unk238 = 0;
                    gDlgText = gJunkGiftText;
                    if (gSave[0].unk320[0].gear[0].unk0 == 100) {
                        gSave[0].unk320[0].gear[0].unk0 = 22;
                    }
                    if (gSave[0].unk320[0].gear[1].unk0 == 78) {
                        gSave[0].unk320[0].gear[1].unk0 = 0;
                    }
                }
            } else if (gSave[0].unk320[0].kind == 0) {
                p = gJunkClosedTexts[Rng_Range(4)];
                gJunkShopOpen = 0;
                gSave[0].unk238 = 0;
                gDlgText = p;
            } else if (gSave[0].unk320[0].rank[1] == 0 && gSave[0].unk320[0].rank[0] != 0 &&
                       (gSave[0].unk320[0].greetBits & 0x40)) {
                if (gSave[0].unk320[0].rank[0] == 2) {
                    gJunkTitlePictureShown = 1;
                    Tim_LoadEntryAt(5, 0x2C0, 0, 0x2C0, 0x1F8);
                }
                gSave[0].unk320[0].greetBits &= 0xBF;
                gDlgText = gJunkTitleTexts[gSave[0].unk320[0].rank[0] - 1];
                if (gJunkShopOpen == 0 && gSave[0].unk238 == 0) {
                    gJunkSecondText = 3;
                }
            } else if ((gJunkShopOpen == 0 && gSave[0].unk238 == 0) ||
                       (gSave[0].unk320[0].awake == 0 && (u8 *)gSave[0].unk320[0].age != 0)) {
                gDlgText = gJunkClosedTexts[Rng_Range(4)];
            } else {
                gDlgText = gJunkGreetTexts[Rng_Range(7)];
            }
        } else {
            gSave[0].unkC48 |= 0x8000;
            gJunkShopOpen = 0;
            gSave[0].unk238 = 0;
            gDlgText = gJunkFirstText;
            if (gSave[0].unk320[0].kind != 0) {
                if (gSave[0].unk320[0].awake != 0) {
                    gJunkSecondText = 2;
                } else {
                    gJunkSecondText = 0;
                }
            } else {
                gJunkSecondText = 1;
            }
        }
        gDlgLineDone = 0;
    }
    if (gSprites[7].x > 0) {
        if (gFade.unk6 == 0 && gFade.unk0 == 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            v = Shop_SlideDistance(0, gShopSlideStep);
            gSprites[9].x = v;
            gSprites[8].x = v;
            gSprites[7].x = v;
        }
        if (gSprites[7].x == 0) {
            gJunkHostReady = 1;
        }
    } else if (gDlgLineDone != 0 && gJunkHostReady != 0) {
        if (gJunkTitlePictureShown != 0) {
            Sprite_Init(&gSprites[6], 0x01000000, 11, 0, 0, 0x2C0, 0x1F8);
            gSprites[6].h = 0x90;
            gSprites[6].w = 0x90;
            gSprites[6].x = -0x90;
            gSprites[6].y = -0x68;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortFastSprite(&gSprites[6], &gOt3[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        }
#ifdef VERSION_JP
        /* JP has no test of unk323 and unk344 here. It reads unk238 as
         * D_80084588. */
        if ((gDlgTextDone != 0 &&
             (gJunkSecondText != 0 || gJunkShopOpen != 0 || gSave[0].unk238 != 0 ||
              gJunkGiftGiven != 0)) ||
            gDlgTextHasMore != 0) {
#else
        if ((gDlgTextDone != 0 &&
             !(gSave[0].unk320[0].awake == 0 && (u8 *)gSave[0].unk320[0].age != 0) &&
             (gJunkSecondText != 0 || gJunkShopOpen != 0 || gSave[0].unk238 != 0 ||
              gJunkGiftGiven != 0)) ||
            gDlgTextHasMore != 0) {
#endif
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            if (gJunkSecondText == 0) {
                gJunkTitlePictureShown = 0;
                if ((gJunkShopOpen == 0 && gSave[0].unk238 == 0) ||
                    (gSave[0].unk320[0].awake == 0 && (u8 *)gSave[0].unk320[0].age != 0)) {
                    if (gJunkGiftGiven == 0) {
                        gJunkShopStep = 0x80000014;
                    } else {
                        Snd_PlaySe(10);
                        Snd_PlaySe(3);
                        gDlgText = gJunkTitleSmallText;
                        gJunkGiftGiven = 0;
                        gDlgLineDone = 0;
                    }
                } else {
                    Snd_PlaySe(3);
                    gJunkShopStep = 0x80000002;
                }
            } else {
                Snd_PlaySe(3);
                gDlgLineDone = 0;
                gDlgText = gJunkSecondTexts[gJunkSecondText - 1];
                gJunkSecondText = 0;
            }
        }
    }
}
