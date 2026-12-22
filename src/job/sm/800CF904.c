#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

extern s32 gBiobankStep;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s16 D_8008A756;
extern s16 gFade[];
extern void *gDlgText;
extern u8 D_8010A0C0[];
extern u8 D_8010A158[];
extern u8 D_80100C0C[];
extern u8 gDlgLineDone;
extern u8 gShopMenuFrames;
extern u8 gShopMenuCursor;
extern u8 gShopMenuOpen;
extern Unk24 gSprites[];
extern s16 D_8010D3D2;
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800CF904 */
void Biobank_Menu(void) {
    if (gBiobankStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBiobankStep &= 0x7FFFFFFF;
        gDlgText = D_8010A0C0;
        gDlgLineDone = 0;
        gShopMenuFrames = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gSprites[2].unk1E = gSprites[3].unk1E = 0;
        D_8010D3D2 = 0;
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (D_8010D3D2 == 0 && gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(D_80100C0C, 3, gShopMenuCursor, gShopMenuFrames);
#ifdef VERSION_JP
        if (gShopMenuFrames < 11) {
            gShopMenuFrames++;
        }
#else
        if (gShopMenuFrames < 11 && gPadPaused == 0) {
            gShopMenuFrames++;
        }
        if (gShopMenuOpen != 0) {
            Shop_DrawButtonHelp(3);
        }
#endif
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D3D2 == 0) {
                Snd_PlaySe(1);
                if (gShopMenuCursor == 0) {
                    gBiobankStep = 0x80000002;
                } else if (gShopMenuCursor == 1) {
                    D_8010D3D2 = 1;
                    gDlgText = D_8010A158;
                    gDlgLineDone = 0;
                } else if (gShopMenuCursor == 2) {
                    gBiobankStep = 0x80000003;
                }
            } else {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
                gLabRoom = 0x80000001;
                gReceptionStep = 0x80000002;
                gShopMenuCursor = 1;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D3D2 != 0) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
                gLabRoom = 0x80000001;
                gReceptionStep = 0x80000002;
                gShopMenuCursor = 1;
            } else {
                D_8010D3D2 = 1;
                Snd_PlaySe(4);
                gDlgText = D_8010A158;
                gDlgLineDone = 0;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0) {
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
#else
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(1);
            if (gShopMenuCursor == 0) {
                gBiobankStep = 0x80000002;
            } else if (gShopMenuCursor == 1) {
                D_8010D3D2 = 1;
                gDlgText = D_8010A158;
                gDlgLineDone = 0;
            } else if (gShopMenuCursor == 2) {
                gBiobankStep = 0x80000003;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3D2 == 0) {
            D_8010D3D2 = 1;
            Snd_PlaySe(4);
            gDlgText = D_8010A158;
            gDlgLineDone = 0;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3D2 != 0) {
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            gShopMenuCursor = 1;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor != 0) {
                gShopMenuCursor--;
            } else {
                gShopMenuCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor < 2) {
                gShopMenuCursor++;
            } else {
                gShopMenuCursor = 0;
            }
        }
    }
#endif
}
