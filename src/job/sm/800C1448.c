#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void WeaponShop_DrawStock(s32 arg0);
u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800F9F9C[];
extern u8 D_800F89C4[];
extern u8 gDlgLineDone;
extern u8 gShopMenuCursor;
extern u8 gShopMenuOpen;
extern u8 gShopSlideStep;
extern u8 gShopMenuFrames;
extern u8 D_8010D322;
extern s32 D_8010D294;
extern s16 D_80092270;
extern Unk24 gSprites[];
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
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
        gDlgText = D_800F9F9C;
        gDlgLineDone = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gShopMenuFrames = 0;
        if (D_80092270 == 0) {
            D_8010D294 = 0;
        } else {
            D_8010D294 = 1;
            D_8010D322 = 0;
        }
    }
    if (D_8010D294 != 0) {
        if (D_8010D322 < 16) {
            D_8010D322++;
            WeaponShop_DrawStock(1);
        } else if (gSprites[7].unk4 > 0) {
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                Shop_SlideDistance(0, gShopSlideStep);
        }
    }
    if (D_80092270 != 0x100 && gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(D_800F89C4, 2, gShopMenuCursor, gShopMenuFrames);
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
