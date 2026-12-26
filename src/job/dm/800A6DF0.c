#include "dm.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

s32 Movie_Start(char *, s32);
void VSync(s32);
void Pad_SetupVibration(s32, u8 *);
void Pad_Update(u8 *, u8 *);
void DrawSync(s32);
void Movie_Stop(void);
void Movie_DecodeFrame(void);
void Movie_ShowFrame(void);
void GsDrawOt(GsOT *);
void SsSetMVol(s32, s32);
void SsSetSerialVol(s32, s32, s32);
void ClearImage(Rect *, s32, s32, s32);

/* US 0x800A6DF0 (JOB/DM.X) */
void Movie_PlayLogo(void) {
#ifndef VERSION_JP
    Rect rect;
#endif

    if (gDmModeState.s.unk2 != 0) {
        Movie_Start(gLogoMovieFile, 0x3C);
        VSync(1);
        gDmModeState.s.unk2 = 0;
    }
    while (1) {
#ifdef VERSION_JP
        /* JP shows no text here and does not read the buttons. */
        RULE_DO(RULE_SKIP_LOGO,
                Pad_SetupVibration(0, gPadBuffers);
                Pad_SetupVibration(0x10, gPadBuffers + 0x22);
                Pad_Update(gPadBuffers, gPadBuffers + 0x22););
        if (gMovieDone == 1 || RULE(RULE_SKIP_LOGO, gPadPressed & 0x820, 0)) {
#else
        Pad_SetupVibration(0, gPadBuffers);
        Pad_SetupVibration(0x10, gPadBuffers + 0x22);
        Pad_Update(gPadBuffers, gPadBuffers + 0x22);
        if ((gPadPressed & 0x840) || gMovieDone == 1) {
#endif
            DrawSync(0);
            Movie_Stop();
            break;
        }
        if (gMoviePlaying != 0) {
            Movie_DecodeFrame();
        }
        VSync(1);
        DrawSync(0);
        if (gMoviePlaying != 0) {
            Movie_ShowFrame();
        }
        DrawSync(0);
        GsDrawOt(&gOt0[gDrawBuffer]);
    }
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialVol(0, 0x7F, 0x7F);
#ifndef VERSION_JP
    /* JP does not clear the screen here. */
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
#else
    /* A skip leaves the last picture of the movie. */
    RULE_DO(RULE_SKIP_LOGO, Rect rect = { 0, 0, 0x140, 0x1E0 }; ClearImage(&rect, 0, 0, 0););
#endif
    gMode.w = 0x10002;
    gNowLoading = 1;
    gDmModeState.w = 0;
}
