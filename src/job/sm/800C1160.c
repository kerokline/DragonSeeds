#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

extern u8 gShopGearKind;

/* US 0x800C1160 */
void WeaponShop_Menu(void) {
    s16 i;
    u8 sel;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (!(gSave[0].unkC46 >> 15)) {
            gSave[0].unkC46 |= 0x8000;
        }
        gDlgText = gWeaponMenuText;
        gDlgLineDone = 0;
        gShopSlideFrame = 0;
        gShopMenuFrames = 0;
        gShopGearIndex = 0;
        gShopStockList = 0;
        gShopGearKind = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
    }
    if (gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(gWeaponMenuRects[0], 3, gShopMenuCursor, gShopMenuFrames);
#ifdef VERSION_JP
        if (gShopMenuFrames < 12) {
            gShopMenuFrames++;
        }
#else
        if (gShopMenuFrames < 12 && gPadPaused == 0) {
            gShopMenuFrames++;
        }
        if (gShopMenuOpen != 0) {
            Shop_DrawButtonHelp(3);
        }
#endif
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gSprites[7].x == 0) {
            for (i = 0; i < 3; i++) {
                sel = gShopMenuCursor;
                if (sel == i) {
                    Snd_PlaySe(1);
                    gWeaponShopStep = sel + 0x80000003;
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000004;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor != 0) {
                gShopMenuCursor--;
            } else {
                gShopMenuCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor < 2) {
                gShopMenuCursor++;
            } else {
                gShopMenuCursor = 0;
            }
        }
    }
}
