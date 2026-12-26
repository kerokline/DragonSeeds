#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800C0E80 */
void WeaponShop_Greet(void) {
    if (gWeaponShopStep < 0 && gFade.unk6 == 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (gSave[0].unkC46 >> 15) {
            if (gSave[0].unk320[0].kind == 0) {
                gDlgText = gWeaponNoDragonText;
            } else if (gSave[0].unk320[0].rank[1] == 0 && gSave[0].unk320[0].rank[0] != 0 &&
                       (gSave[0].unk320[0].greetBits & 0x20)) {
                gSave[0].unk320[0].greetBits &= ~0x20;
                gDlgText = gWeaponTitleTexts[gSave[0].unk320[0].rank[0] - 1];
                {
                    /* REFACTOR(volatile): retail reads the byte again. */
                    u8 t = *(volatile u8 *)&gSave[0].unk320[0].rank[0];
                    if (t == 1) {
                        gWeaponShopSale = t;
                    } else {
                        gWeaponShopSale = 0;
                    }
                }
            } else {
#ifdef VERSION_JP
                gDlgText = gWeaponGreetTexts[Rng_Range(10)];
                gWeaponShopSale = 0;
#else
                GlyphS **tbl = gWeaponGreetTexts;
                GlyphS **t = &tbl[Rng_Range(10)];
                gWeaponShopSale = 0;
                gDlgText = *t;
#endif
            }
        } else {
            gDlgText = gWeaponFirstText;
        }
        gDlgLineDone = 0;
        gWeaponGreetCount = 0;
    }
    if (gSprites[7].x > 0) {
        if (gFade.unk6 == 0 && gFade.unk0 == 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            gSprites[7].x = gSprites[8].x = gSprites[9].x =
                Shop_SlideDistance(0, gShopSlideStep);
        }
    } else if (gDlgLineDone != 0 && gSprites[7].x == 0) {
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            Snd_PlaySe(3);
            if (!(gSave[0].unkC46 >> 15)) {
                switch (gWeaponGreetCount) {
                case 0:
#ifdef VERSION_JP
                    /* JP tests only unk323, and reads unk320 through the struct. */
                    if (gSave[0].unk320[0].awake != 0) {
                        if (gSave[0].unk320[0].kind == 0) {
#else
                    if (gSave[0].unk320[0].kind == 0 || gSave[0].unk320[0].awake != 0) {
                        /* REFACTOR(view): a second name for gSave[0].unk320. With the member, GCC joins
                           this test with the first one. */
                        if (D_80084670[0] == 0) {
#endif
                            gDlgText = gWeaponFirstNoDragonText;
                        } else {
                            gDlgText = gWeaponFirstDragonText;
                        }
                        gDlgLineDone = 0;
                        gWeaponGreetCount = 1;
                    } else {
                        gWeaponShopStep = 0x80000002;
                    }
                    break;
                case 1:
                    gWeaponShopStep = 0x80000002;
                    break;
                }
            } else {
                gWeaponShopStep = 0x80000002;
            }
        }
    }
}
