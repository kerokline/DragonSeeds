#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 Ending_ScrollText(void *arg0);
void Ending_DrawPoster(s32 arg0);
void Ending_ResetScroll(void);

extern s32 gPadPaused;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern u8 gEndingStep;
extern u8 D_800F8928[];
extern u8 D_800F8958[];
extern u8 D_8010D2C4;
extern u8 D_8010D2C5;
extern s16 gEndingPosterZoom;

/* US 0x800C566C */
s32 Ending_Run(s32 arg0) {
    /* A copy of arg0. It puts arg0 in s1 and done in s2, as in retail. */
    s32 a = arg0;
    s32 done = 0;

#ifdef VERSION_JP
    /* JP has no skip request (D_8010D2C5), no gPadPaused tests, and the
     * text runs to 0x90, not 0xD0. */
    switch (gEndingStep) {
    case 0:
        Tim_LoadBackground(0);
        Tim_LoadEntryAt(5, 0x240, 0x100, 0x2C0, 0x1F8);
        Ending_ResetScroll();
        gEndingPosterZoom = 0x100;
        D_8010D2C4 = 0;
        if (a != 0) {
            Ending_DrawPoster(D_8010D2C4);
            Tim_LoadBackground(1);
            gEndingStep = 4;
        } else {
            Tim_LoadEntryAt(2, 0x280, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(3, 0x2C0, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(4, 0x300, 0, 0x3A0, 0x1E0);
            gEndingStep++;
        }
        break;
    case 1:
        if (D_8008A756 == 0 && Ending_ScrollText(D_800F8928) != 0) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 2:
        if (D_8008A756 == 0) {
            Tim_LoadBackground(1);
            Ending_ResetScroll();
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 3:
        if (D_8008A756 == 0 && Ending_ScrollText(D_800F8958) != 0) {
            gEndingStep++;
        }
        break;
    case 4:
        if (gEndingPosterZoom > 0) {
            gEndingPosterZoom -= 0x10;
        } else if (D_8010D2C4 < 0x90) {
            D_8010D2C4++;
        } else if (gPadPressed & SM_PAD_OK) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        Ending_DrawPoster(D_8010D2C4);
        break;
    case 5:
        Ending_DrawPoster(D_8010D2C4);
        if (D_8008A756 == 0) {
            done = 1;
        }
        break;
    }
    return done;
#else
    switch (gEndingStep) {
    case 0:
        Tim_LoadBackground(0);
        Tim_LoadEntryAt(5, 0x240, 0x100, 0x2C0, 0x1F8);
        Ending_ResetScroll();
        gEndingPosterZoom = 0x100;
        D_8010D2C4 = 0;
        if (a != 0 || D_8010D2C5 == 1) {
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            Ending_DrawPoster(D_8010D2C4);
            Tim_LoadBackground(1);
            gEndingStep = 4;
        } else {
            Tim_LoadEntryAt(2, 0x280, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(3, 0x2C0, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(4, 0x300, 0, 0x3A0, 0x1E0);
            gEndingStep++;
        }
        D_8010D2C5 = 0;
        break;
    case 1:
        if (D_8008A756 == 0 && Ending_ScrollText(D_800F8928) != 0) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 2:
        if (D_8008A756 == 0) {
            Tim_LoadBackground(1);
            Ending_ResetScroll();
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 3:
        if (D_8008A756 == 0 && Ending_ScrollText(D_800F8958) != 0) {
            gEndingStep++;
        }
        break;
    case 4:
        if (gEndingPosterZoom > 0 && gPadPaused == 0) {
            gEndingPosterZoom -= 0x10;
        } else if (D_8010D2C4 < 0xD0 && gPadPaused == 0) {
            D_8010D2C4++;
            if (gPadPressed & 0x40) {
                D_8010D2C4 = 0xD0;
            }
        } else if (gPadPressed & 0x40) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        Ending_DrawPoster(D_8010D2C4);
        break;
    case 5:
        Ending_DrawPoster(D_8010D2C4);
        if (D_8008A756 == 0) {
            done = 1;
        }
        break;
    }
    if ((gPadPressed & 0x40) && gEndingStep < 4) {
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        D_8010D2C5 = 1;
    } else if (gPadPressed & 0x800) {
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        if (gEndingStep == 4) {
            gEndingStep = 5;
        } else {
            D_8010D2C5 = 2;
            gEndingStep = 10;
        }
    }
    if (D_8010D2C5 == 1 && D_8008A756 == 0) {
        gEndingStep = 0;
        return done;
    }
    if (D_8010D2C5 == 2 && D_8008A756 == 0) {
        done = 1;
    }
    return done;
#endif
}
