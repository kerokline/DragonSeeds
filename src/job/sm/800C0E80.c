#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800F97FC[];
extern u8 D_800F89D4[];
extern u8 D_800F8B50[];
extern u8 D_800F8D40[];
extern void *D_800F9E60[];
extern void *D_800F97D4[];
extern u8 gWeaponShopSale;
extern u8 gDlgLineDone;
extern u8 D_8010D292;
extern u8 gShopSlideStep;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;

/* US 0x800C0E80 */
void WeaponShop_Greet(void) {
    if (gWeaponShopStep < 0 && gFade.unk6 == 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (gSave[0].unkC46 >> 15) {
            if (gSave[0].unk320[0].unk0 == 0) {
                gDlgText = D_800F97FC;
            } else if (gSave[0].unk320[0].unk2A[1] == 0 && gSave[0].unk320[0].unk2A[0] != 0 &&
                       (gSave[0].unk320[0].unk5E & 0x20)) {
                gSave[0].unk320[0].unk5E &= ~0x20;
                gDlgText = D_800F9E60[gSave[0].unk320[0].unk2A[0] - 1];
                {
                    /* REFACTOR(volatile): retail reads the byte again. */
                    u8 t = *(volatile u8 *)&gSave[0].unk320[0].unk2A[0];
                    if (t == 1) {
                        gWeaponShopSale = t;
                    } else {
                        gWeaponShopSale = 0;
                    }
                }
            } else {
#ifdef VERSION_JP
                gDlgText = D_800F97D4[Rng_Range(10)];
                gWeaponShopSale = 0;
#else
                void **tbl = D_800F97D4;
                void **t = &tbl[Rng_Range(10)];
                gWeaponShopSale = 0;
                gDlgText = *t;
#endif
            }
        } else {
            gDlgText = D_800F89D4;
        }
        gDlgLineDone = 0;
        D_8010D292 = 0;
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
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            Snd_PlaySe(3);
            if (!(gSave[0].unkC46 >> 15)) {
                switch (D_8010D292) {
                case 0:
#ifdef VERSION_JP
                    /* JP tests only unk323, and reads unk320 through the struct. */
                    if (gSave[0].unk320[0].unk3 != 0) {
                        if (gSave[0].unk320[0].unk0 == 0) {
#else
                    if (gSave[0].unk320[0].unk0 == 0 || gSave[0].unk320[0].unk3 != 0) {
                        if (D_80084670[0] == 0) {
#endif
                            gDlgText = D_800F8B50;
                        } else {
                            gDlgText = D_800F8D40;
                        }
                        gDlgLineDone = 0;
                        D_8010D292 = 1;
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
