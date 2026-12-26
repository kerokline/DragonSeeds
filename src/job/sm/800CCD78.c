#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

/* JP has no pause test, and no close button: OK and BACK also leave the last
 * text. */
#ifdef VERSION_JP
#define BM_UNPAUSED 1
#define BM_CAN_MOVE 1
#define BM_LEAVE()                                                            \
    else {                                                                    \
        Fade_Start(0x10001, 0x30, 0x60000000, 0);                             \
        gLabRoom = 0x80000001;                                                \
        gReceptionStep = 0x80000002;                                          \
        gShopMenuCursor = 0;                                                       \
    }
#else
#define BM_UNPAUSED (gPadPaused == 0)
#define BM_CAN_MOVE (gBreedMenuLeaving == 0)
#endif

/* US 0x800CCD78, JP 0x800CA590 */
void Breed_Menu(void) {
    s32 v;

    if (gBreedStep < 0 && gFade.unk6 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = gBreedMenuText;
        gDlgLineDone = 0;
        gShopMenuFrames = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gSprites[3].scaley = 0;
        gSprites[2].scaley = 0;
        gBreedMenuLeaving = 0;
    }
    if (gBreedMenuLeaving == 0) {
        if (gDlgTextDone != 0) {
            gShopMenuOpen = Shop_DrawMenu(gBreedMenuRects[0], 3, gShopMenuCursor, gShopMenuFrames);
            if (gShopMenuFrames < 11 && BM_UNPAUSED) {
                gShopMenuFrames++;
            }
#ifndef VERSION_JP
            if (gShopMenuOpen != 0) {
                Shop_DrawButtonHelp(3);
            }
#endif
        }
    } else if (gDlgLineDone != 0) {
        /* REFACTOR(weight): dead code. The value of v is not used, so flow
         * deletes the body. jump2 then deletes the two tests, and the load of
         * the address of gSprites stays. The source of the body is not known. */
        if (gSprites[3].scaley != 0 && gSprites[2].scaley != 0) {
            v = 0;
        }
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gSprites[7].x == 0) {
            if (gBreedMenuLeaving == 0) {
                Snd_PlaySe(1);
                switch (gShopMenuCursor) {
                case 0:
                    v = 0x80000002;
                    gBreedStep = v;
                    break;
                case 1:
                    gBreedMenuLeaving = 1;
                    gDlgText = gBreedMenuLeaveText;
                    gDlgLineDone = 0;
                    break;
                case 2:
                    v = 0x80000007;
                    gBreedStep = v;
                    break;
                }
            }
#ifdef VERSION_JP
            BM_LEAVE()
#endif
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gBreedMenuLeaving == 0) {
                Snd_PlaySe(4);
                gBreedMenuLeaving = 1;
                gDlgText = gBreedMenuLeaveText;
                gDlgLineDone = 0;
            }
#ifdef VERSION_JP
            BM_LEAVE()
#endif
        }
#ifndef VERSION_JP
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBreedMenuLeaving != 0) {
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            gShopMenuCursor = 0;
        }
#endif
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && BM_CAN_MOVE) {
            Snd_PlaySe(0);
            if (gShopMenuCursor != 0) {
                gShopMenuCursor--;
            } else {
                gShopMenuCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && BM_CAN_MOVE) {
            Snd_PlaySe(0);
            if (gShopMenuCursor < 2) {
                gShopMenuCursor++;
            } else {
                gShopMenuCursor = 0;
            }
        }
    }
}
