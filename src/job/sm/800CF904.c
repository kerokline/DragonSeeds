#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

/* US 0x800CF904 */
void Biobank_Menu(void) {
    if (gBiobankStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gBiobankStep &= 0x7FFFFFFF;
        gDlgText = gBiobankMenuText;
        gDlgLineDone = 0;
        gShopMenuFrames = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gSprites[2].scaley = gSprites[3].scaley = 0;
        gBiobankMenuLeaving = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gBiobankMenuLeaving == 0 && gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(gBiobankMenuRects[0], 3, gShopMenuCursor, gShopMenuFrames);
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
            if (gBiobankMenuLeaving == 0) {
                Snd_PlaySe(1);
                if (gShopMenuCursor == 0) {
                    gBiobankStep = 0x80000002;
                } else if (gShopMenuCursor == 1) {
                    gBiobankMenuLeaving = 1;
                    gDlgText = gBiobankLeaveText;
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
            if (gBiobankMenuLeaving != 0) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
                gLabRoom = 0x80000001;
                gReceptionStep = 0x80000002;
                gShopMenuCursor = 1;
            } else {
                gBiobankMenuLeaving = 1;
                Snd_PlaySe(4);
                gDlgText = gBiobankLeaveText;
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
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBiobankMenuLeaving == 0) {
            Snd_PlaySe(1);
            if (gShopMenuCursor == 0) {
                gBiobankStep = 0x80000002;
            } else if (gShopMenuCursor == 1) {
                gBiobankMenuLeaving = 1;
                gDlgText = gBiobankLeaveText;
                gDlgLineDone = 0;
            } else if (gShopMenuCursor == 2) {
                gBiobankStep = 0x80000003;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBiobankMenuLeaving == 0) {
            gBiobankMenuLeaving = 1;
            Snd_PlaySe(4);
            gDlgText = gBiobankLeaveText;
            gDlgLineDone = 0;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBiobankMenuLeaving != 0) {
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            gShopMenuCursor = 1;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && gBiobankMenuLeaving == 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor != 0) {
                gShopMenuCursor--;
            } else {
                gShopMenuCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBiobankMenuLeaving == 0) {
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
