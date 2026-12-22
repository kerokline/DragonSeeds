#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Shop_DrawButtonHelp(s32 arg0);

extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s32 gBreedStep;
extern s16 gFade[];
extern s16 D_8008A756;
extern Unk24 gSprites[];
extern void *gDlgText;
extern u8 D_801025A0[];
extern u8 D_80102638[];
extern u8 gDlgLineDone;
extern u8 gShopMenuFrames;
extern u8 gShopMenuOpen;
extern u8 gShopMenuCursor;
extern u8 D_80100BFC[];
extern s16 D_8010D38C;
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_80092270;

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
#define BM_CAN_MOVE (D_8010D38C == 0)
#endif

/* US 0x800CCD78, JP 0x800CA590 */
void Breed_Menu(void) {
    s32 v;
    Unk24 *p;

    if (gBreedStep < 0 && D_8008A756 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_801025A0;
        gDlgLineDone = 0;
        gShopMenuFrames = 0;
        gShopMenuCursor = 0;
        gShopMenuOpen = 0;
        gSprites[3].unk1E = 0;
        gSprites[2].unk1E = 0;
        D_8010D38C = 0;
    }
    if (D_8010D38C == 0) {
        if (gDlgTextDone != 0) {
            gShopMenuOpen = Shop_DrawMenu(D_80100BFC, 3, gShopMenuCursor, gShopMenuFrames);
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
        /* REFACTOR(weight): dead code. jump2 deletes the two tests and the
         * address load stays. The source statement is not known. */
        p = gSprites;
        if (p != 0 && p != (Unk24 *)-1) {
            v = p->unk1E;
        }
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_80092270 == 0) {
            if (D_8010D38C == 0) {
                Snd_PlaySe(1);
                switch (gShopMenuCursor) {
                case 0:
                    v = 0x80000002;
                    gBreedStep = v;
                    break;
                case 1:
                    D_8010D38C = 1;
                    gDlgText = D_80102638;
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
            if (D_8010D38C == 0) {
                Snd_PlaySe(4);
                D_8010D38C = 1;
                gDlgText = D_80102638;
                gDlgLineDone = 0;
            }
#ifdef VERSION_JP
            BM_LEAVE()
#endif
        }
#ifndef VERSION_JP
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D38C != 0) {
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
