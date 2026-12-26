#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

void WeaponShop_DrawStock(s32 arg0);
u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 gShopGearKind;

/* US also tests gDlgLineDone before it reads the pad. JP does not. */
#ifdef VERSION_JP
#define TEXT_DONE 1
#else
#define TEXT_DONE (gDlgLineDone != 0)
#endif

/* US 0x800C1448 */
void WeaponShop_Browse(void) {
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gDlgText = gWeaponBrowseText;
        gDlgLineDone = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gShopMenuFrames = 0;
        if (gSprites[7].x == 0) {
            gWeaponSlideNeeded = 0;
        } else {
            gWeaponSlideNeeded = 1;
            gShopSlideFrame = 0;
        }
    }
    if (gWeaponSlideNeeded != 0) {
        if (gShopSlideFrame < 16) {
            gShopSlideFrame++;
            WeaponShop_DrawStock(1);
        } else if (gSprites[7].x > 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            gSprites[7].x = gSprites[8].x = gSprites[9].x =
                Shop_SlideDistance(0, gShopSlideStep);
        }
    }
    if (gSprites[7].x != 0x100 && gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(gWeaponKindRects[0], 2, gShopMenuCursor, gShopMenuFrames);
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
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && TEXT_DONE) {
            Snd_PlaySe(1);
            gWeaponShopStep = 0x80000006;
            gShopGearKind = gShopMenuCursor;
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && TEXT_DONE) {
            Snd_PlaySe(4);
            gShopMenuCursor = 0;
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && TEXT_DONE) {
            Snd_PlaySe(0);
            if (gShopMenuCursor == 0) {
                gShopMenuCursor = 1;
            } else if (gShopMenuCursor == 1) {
                gShopMenuCursor = 0;
            }
        }
    }
}
