#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xB16];
    /* 0xB16 */ u16 unkC46;
#else
    /* 0x000 */ u8 unk0[0xC46];
    /* 0xC46 */ u16 unkC46;
#endif
} Unk84350;

extern s32 gWeaponShopStep;
extern Unk84350 gSave;
extern void *gDlgText;
extern u8 D_800F9E6C[];
extern u8 D_800F89B4[];
extern u8 gDlgLineDone;
extern u8 D_8010D322;
extern u8 gShopMenuFrames;
extern u8 D_8010D323;
extern u8 D_8010D34C;
extern u8 gShopGearKind;
extern u8 gShopMenuCursor;
extern u8 gShopMenuOpen;
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_80092270;

/* US 0x800C1160 */
void WeaponShop_Menu(void) {
    s16 i;
    u8 sel;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (!(gSave.unkC46 >> 15)) {
            gSave.unkC46 |= 0x8000;
        }
        gDlgText = D_800F9E6C;
        gDlgLineDone = 0;
        D_8010D322 = 0;
        gShopMenuFrames = 0;
        D_8010D323 = 0;
        D_8010D34C = 0;
        gShopGearKind = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
    }
    if (gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(D_800F89B4, 3, gShopMenuCursor, gShopMenuFrames);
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
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_80092270 == 0) {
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
