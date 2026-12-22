#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s16 unk0;
    s16 unk2;
} S8A950;

typedef struct {
    u8 data[0x14];
} S5AC58;

extern S8A950 gDmModeState;
extern u8 D_8008AA10[];
extern u32 gPadPressed;
extern s32 gMovieDone;
extern s32 gMoviePlaying;
extern S5AC58 gOt0[];
extern u16 D_8008A95C;
extern s32 gMode;
extern u8 gNowLoading;
extern char D_8009DCCC[];
s32 Movie_Start(char *, s32);
void func_8002BD50(s32);
void Pad_SetupVibration(s32, u8 *);
void Pad_Update(u8 *, u8 *);
void func_80046C6C(s32);
void Movie_Stop(void);
void Movie_DecodeFrame(void);
void Movie_ShowFrame(void);
void func_800379E0(S5AC58 *);
void func_80023880(s32, s32);
void func_80024EE0(s32, s32, s32);
void func_80046DF0(Rect *, s32, s32, s32);

/* US 0x800A6DF0 (JOB/DM.X) */
void Movie_PlayLogo(void) {
#ifndef VERSION_JP
    Rect rect;
#endif

    if (gDmModeState.unk2 != 0) {
        Movie_Start(D_8009DCCC, 0x3C);
        func_8002BD50(1);
        gDmModeState.unk2 = 0;
    }
    while (1) {
#ifdef VERSION_JP
        /* JP shows no text here and does not read the buttons. */
        if (gMovieDone == 1) {
#else
        Pad_SetupVibration(0, D_8008AA10);
        Pad_SetupVibration(0x10, D_8008AA10 + 0x22);
        Pad_Update(D_8008AA10, D_8008AA10 + 0x22);
        if ((gPadPressed & 0x840) || gMovieDone == 1) {
#endif
            func_80046C6C(0);
            Movie_Stop();
            break;
        }
        if (gMoviePlaying != 0) {
            Movie_DecodeFrame();
        }
        func_8002BD50(1);
        func_80046C6C(0);
        if (gMoviePlaying != 0) {
            Movie_ShowFrame();
        }
        func_80046C6C(0);
        func_800379E0(&gOt0[D_8008A95C]);
    }
    func_80023880(0x7F, 0x7F);
    func_80024EE0(0, 0x7F, 0x7F);
#ifndef VERSION_JP
    /* JP does not clear the screen here. */
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    func_80046DF0(&rect, 0, 0, 0);
#endif
    gMode = 0x10002;
    gNowLoading = 1;
    *(s32 *)&gDmModeState = 0;
}
