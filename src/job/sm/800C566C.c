#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Tim_LoadBackground(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 Ending_ScrollText(void *arg0);
void Ending_DrawPoster(s32 arg0);
void Ending_ResetScroll(void);

extern u8 gEndingStep;

/* US 0x800C566C */
s32 Ending_Run(s32 arg0) {
    /* A copy of arg0. It puts arg0 in s1 and done in s2, as in retail. */
    s32 a = arg0;
    s32 done = 0;

#ifdef VERSION_JP
    /* JP has no skip request (gEndingSkip), no gPadPaused tests, and the
     * text runs to 0x90, not 0xD0. */
    switch (gEndingStep) {
    case 0:
        Tim_LoadBackground(0);
        Tim_LoadEntryAt(5, 0x240, 0x100, 0x2C0, 0x1F8);
        Ending_ResetScroll();
        gEndingPosterZoom = 0x100;
        gEndingPosterCount = 0;
        if (a != 0) {
            Ending_DrawPoster(gEndingPosterCount);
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
        if (gFade.unk6 == 0 && Ending_ScrollText(gEndingStrips1) != 0) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 2:
        if (gFade.unk6 == 0) {
            Tim_LoadBackground(1);
            Ending_ResetScroll();
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 3:
        if (gFade.unk6 == 0 && Ending_ScrollText(gEndingStrips2) != 0) {
            gEndingStep++;
        }
        break;
    case 4:
        if (gEndingPosterZoom > 0) {
            gEndingPosterZoom -= 0x10;
        } else if (gEndingPosterCount < 0x90) {
            gEndingPosterCount++;
        } else if (gPadPressed & SM_PAD_OK) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        Ending_DrawPoster(gEndingPosterCount);
        break;
    case 5:
        Ending_DrawPoster(gEndingPosterCount);
        if (gFade.unk6 == 0) {
            done = 1;
        }
        break;
    }
    /* The skips of US, with the confirm button of JP. */
    RULE_DO(RULE_SKIP_ENDING,
            static u8 skip; /* 1: go to the poster. 2: end */
            if (gEndingStep < 4 && (gPadPressed & SM_PAD_OK)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                skip = 1;
            } else if (gEndingStep == 4 && (gPadPressed & 0x800)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                gEndingStep = 5;
            } else if (gEndingStep < 4 && (gPadPressed & 0x800)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                skip = 2;
                gEndingStep = 10;
            } else if (gEndingStep == 4 && gEndingPosterZoom <= 0 && gEndingPosterCount < 0x90 && (gPadPressed & SM_PAD_OK)) {
                gEndingPosterCount = 0x90;
            }
            if (skip != 0 && gFade.unk6 == 0) {
                if (skip == 2) {
                    done = 1;
                } else {
                    gEndingStep = 0;
                    Fade_Start(0x10000, 0x20, 0x50000000, 0);
                }
                skip = 0;
                if (done == 0) {
                    return Ending_Run(1);
                }
            });
    return done;
#else
    switch (gEndingStep) {
    case 0:
        Tim_LoadBackground(0);
        Tim_LoadEntryAt(5, 0x240, 0x100, 0x2C0, 0x1F8);
        Ending_ResetScroll();
        gEndingPosterZoom = 0x100;
        gEndingPosterCount = 0;
        if (a != 0 || gEndingSkip == 1) {
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            Ending_DrawPoster(gEndingPosterCount);
            Tim_LoadBackground(1);
            gEndingStep = 4;
        } else {
            Tim_LoadEntryAt(2, 0x280, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(3, 0x2C0, 0, 0x3A0, 0x1E0);
            Tim_LoadEntryAt(4, 0x300, 0, 0x3A0, 0x1E0);
            gEndingStep++;
        }
        gEndingSkip = 0;
        break;
    case 1:
        if (gFade.unk6 == 0 && Ending_ScrollText(gEndingStrips1) != 0) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 2:
        if (gFade.unk6 == 0) {
            Tim_LoadBackground(1);
            Ending_ResetScroll();
            Fade_Start(0x10000, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        break;
    case 3:
        if (gFade.unk6 == 0 && Ending_ScrollText(gEndingStrips2) != 0) {
            gEndingStep++;
        }
        break;
    case 4:
        if (gEndingPosterZoom > 0 && gPadPaused == 0) {
            gEndingPosterZoom -= 0x10;
        } else if (gEndingPosterCount < 0xD0 && gPadPaused == 0) {
            gEndingPosterCount++;
            if (gPadPressed & 0x40) {
                gEndingPosterCount = 0xD0;
            }
        } else if (gPadPressed & 0x40) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            gEndingStep++;
        }
        Ending_DrawPoster(gEndingPosterCount);
        break;
    case 5:
        Ending_DrawPoster(gEndingPosterCount);
        if (gFade.unk6 == 0) {
            done = 1;
        }
        break;
    }
    if ((gPadPressed & 0x40) && gEndingStep < 4) {
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        gEndingSkip = 1;
    } else if (gPadPressed & 0x800) {
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        if (gEndingStep == 4) {
            gEndingStep = 5;
        } else {
            gEndingSkip = 2;
            gEndingStep = 10;
        }
    }
    if (gEndingSkip == 1 && gFade.unk6 == 0) {
        gEndingStep = 0;
        return done;
    }
    if (gEndingSkip == 2 && gFade.unk6 == 0) {
        done = 1;
    }
    return done;
#endif
}
