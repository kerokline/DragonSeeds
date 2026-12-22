#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[2];
    /* 0x313 */ u8 unk323;
    /* 0x314 */ u8 unk324[0x16];
    /* 0x32A */ volatile u8 unk34A;
    /* 0x32B */ u8 unk34B;
    /* 0x32C */ u8 unk34C[0x32];
    /* 0x35E */ u8 unk37E;
    /* 0x35F */ u8 unk37F[0x7B7];
    /* 0xB16 */ u16 unkC46;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
    /* 0x324 */ u8 unk324[0x26];
    /* 0x34A */ volatile u8 unk34A;
    /* 0x34B */ u8 unk34B;
    /* 0x34C */ u8 unk34C[0x32];
    /* 0x37E */ u8 unk37E;
    /* 0x37F */ u8 unk37F[0x8C7];
    /* 0xC46 */ u16 unkC46;
#endif
} Unk84350;

extern s32 gWeaponShopStep;
extern s16 gFade[];
extern s16 D_8008A756;
extern Unk84350 gSave;
extern u8 D_80084670;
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
extern Unk24 gSprites[];
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gDlgTextDone;

/* US 0x800C0E80 */
void WeaponShop_Greet(void) {
    if (gWeaponShopStep < 0 && D_8008A756 == 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (gSave.unkC46 >> 15) {
            if (gSave.unk320 == 0) {
                gDlgText = D_800F97FC;
            } else if (gSave.unk34B == 0 && gSave.unk34A != 0 &&
                       (gSave.unk37E & 0x20)) {
                gSave.unk37E &= ~0x20;
                gDlgText = D_800F9E60[gSave.unk34A - 1];
                {
                    u8 t = gSave.unk34A;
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
    if (gSprites[7].unk4 > 0) {
        if (gFade[3] == 0 && gFade[0] == 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                Shop_SlideDistance(0, gShopSlideStep);
        }
    } else if (gDlgLineDone != 0 && gSprites[7].unk4 == 0) {
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            Snd_PlaySe(3);
            if (!(gSave.unkC46 >> 15)) {
                switch (D_8010D292) {
                case 0:
#ifdef VERSION_JP
                    /* JP tests only unk323, and reads unk320 through the struct. */
                    if (gSave.unk323 != 0) {
                        if (gSave.unk320 == 0) {
#else
                    if (gSave.unk320 == 0 || gSave.unk323 != 0) {
                        if (D_80084670 == 0) {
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
