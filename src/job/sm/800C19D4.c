#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800FA604[];
extern u8 D_800F89C4[];
extern void *D_800FAFD0[];
extern u8 gDlgLineDone;
extern u8 D_8010D29A;
extern u8 gShopMenuCursor;
extern u8 gShopMenuOpen;
extern u8 gShopMenuFrames;
extern s16 D_80092270;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C19D4 */
void WeaponShop_Explain(void) {
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gDlgText = D_800FA604;
        gDlgLineDone = 0;
        D_8010D29A = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gShopMenuFrames = 0;
    }
    if (gDlgLineDone != 0 && D_80092270 == 0 &&
        (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010D29A != 0) {
        Dlg_DrawNextIcon();
    }
#ifdef VERSION_JP
    gShopMenuOpen = Shop_DrawMenu(D_800F89C4, 2, gShopMenuCursor, gShopMenuFrames);
    if (gShopMenuFrames < 12) {
        gShopMenuFrames++;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D29A == 0) {
                if (D_80092270 == 0) {
                    Snd_PlaySe(1);
                    gDlgLineDone = 0;
                    D_8010D29A = 1;
                    gDlgText = D_800FAFD0[gShopMenuCursor];
                }
            } else {
                Snd_PlaySe(3);
                gShopMenuCursor = 2;
                gWeaponShopStep = 0x80000002;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D29A == 0) {
                Snd_PlaySe(4);
            } else {
                Snd_PlaySe(3);
                gShopMenuCursor = 2;
            }
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && D_8010D29A == 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor == 0) {
                gShopMenuCursor = 1;
            } else if (gShopMenuCursor == 1) {
                gShopMenuCursor = 0;
            }
        }
    }
#else
    if (gDlgTextDone != 0 || gDlgText != D_800FA604) {
        gShopMenuOpen = Shop_DrawMenu(D_800F89C4, 2, gShopMenuCursor, gShopMenuFrames);
        if (gShopMenuFrames < 12 && gPadPaused == 0) {
            gShopMenuFrames++;
        }
    }
    if (gShopMenuOpen != 0 && gDlgText == D_800FA604 && gDlgTextDone != 0) {
        Shop_DrawButtonHelp(3);
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 0 &&
            D_8010D29A == 0 && D_80092270 == 0) {
            Snd_PlaySe(1);
            D_8010D29A = 1;
            gDlgLineDone = 0;
            gDlgText = D_800FAFD0[gShopMenuCursor];
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 0 &&
            D_8010D29A == 0) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D29A != 0 &&
            gDlgLineDone != 0) {
            Snd_PlaySe(3);
            gShopMenuCursor = 2;
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && D_8010D29A == 0 && gDlgLineDone != 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor == 0) {
                gShopMenuCursor = 1;
            } else if (gShopMenuCursor == 1) {
                gShopMenuCursor = 0;
            }
        }
    }
#endif
}
