#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);

/* US 0x800C19D4 */
void WeaponShop_Explain(void) {
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gDlgText = gWeaponExplainText;
        gDlgLineDone = 0;
        gWeaponExplainPicked = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gShopMenuFrames = 0;
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        (gDlgTextDone != 0 || gDlgTextHasMore != 0) && gWeaponExplainPicked != 0) {
        Dlg_DrawNextIcon();
    }
#ifdef VERSION_JP
    gShopMenuOpen = Shop_DrawMenu(gWeaponKindRects[0], 2, gShopMenuCursor, gShopMenuFrames);
    if (gShopMenuFrames < 12) {
        gShopMenuFrames++;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gWeaponExplainPicked == 0) {
                if (gSprites[7].x == 0) {
                    Snd_PlaySe(1);
                    gDlgLineDone = 0;
                    gWeaponExplainPicked = 1;
                    gDlgText = gWeaponExplainTexts[gShopMenuCursor];
                }
            } else {
                Snd_PlaySe(3);
                gShopMenuCursor = 2;
                gWeaponShopStep = 0x80000002;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gWeaponExplainPicked == 0) {
                Snd_PlaySe(4);
            } else {
                Snd_PlaySe(3);
                gShopMenuCursor = 2;
            }
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && gWeaponExplainPicked == 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor == 0) {
                gShopMenuCursor = 1;
            } else if (gShopMenuCursor == 1) {
                gShopMenuCursor = 0;
            }
        }
    }
#else
    if (gDlgTextDone != 0 || gDlgText != gWeaponExplainText) {
        gShopMenuOpen = Shop_DrawMenu(gWeaponKindRects[0], 2, gShopMenuCursor, gShopMenuFrames);
        if (gShopMenuFrames < 12 && gPadPaused == 0) {
            gShopMenuFrames++;
        }
    }
    if (gShopMenuOpen != 0 && gDlgText == gWeaponExplainText && gDlgTextDone != 0) {
        Shop_DrawButtonHelp(3);
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 0 &&
            gWeaponExplainPicked == 0 && gSprites[7].x == 0) {
            Snd_PlaySe(1);
            gWeaponExplainPicked = 1;
            gDlgLineDone = 0;
            gDlgText = gWeaponExplainTexts[gShopMenuCursor];
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 0 &&
            gWeaponExplainPicked == 0) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gWeaponExplainPicked != 0 &&
            gDlgLineDone != 0) {
            Snd_PlaySe(3);
            gShopMenuCursor = 2;
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && gWeaponExplainPicked == 0 && gDlgLineDone != 0) {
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
