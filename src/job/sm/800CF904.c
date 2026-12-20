#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);

extern s32 gBiobankStep;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern void *gDlgText;
extern u8 D_8010A0C0[];
extern u8 D_8010A158[];
extern u8 D_80100C0C[];
extern u8 gDlgLineDone;
extern u8 D_8010DAF4;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern Unk24 D_80092170[];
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
        D_8010DAF4 = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_80092170[2].unk1E = D_80092170[3].unk1E = 0;
        D_8010D3D2 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_8010D3D2 == 0 && gDlgTextDone != 0) {
        D_80100BD1 = func_800D360C(D_80100C0C, 3, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
        if (D_8010DAF4 < 11) {
            D_8010DAF4++;
        }
#else
        if (D_8010DAF4 < 11 && gPadPaused == 0) {
            D_8010DAF4++;
        }
        if (D_80100BD1 != 0) {
            func_800D70C4(3);
        }
#endif
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D3D2 == 0) {
                Snd_PlaySe(1);
                if (D_80100BD2 == 0) {
                    gBiobankStep = 0x80000002;
                } else if (D_80100BD2 == 1) {
                    D_8010D3D2 = 1;
                    gDlgText = D_8010A158;
                    gDlgLineDone = 0;
                } else if (D_80100BD2 == 2) {
                    gBiobankStep = 0x80000003;
                }
            } else {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
                gLabRoom = 0x80000001;
                gReceptionStep = 0x80000002;
                D_80100BD2 = 1;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D3D2 != 0) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
                gLabRoom = 0x80000001;
                gReceptionStep = 0x80000002;
                D_80100BD2 = 1;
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
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
#else
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(1);
            if (D_80100BD2 == 0) {
                gBiobankStep = 0x80000002;
            } else if (D_80100BD2 == 1) {
                D_8010D3D2 = 1;
                gDlgText = D_8010A158;
                gDlgLineDone = 0;
            } else if (D_80100BD2 == 2) {
                gBiobankStep = 0x80000003;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            D_8010D3D2 = 1;
            Snd_PlaySe(4);
            gDlgText = D_8010A158;
            gDlgLineDone = 0;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D3D2 != 0) {
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            D_80100BD2 = 1;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
#endif
}
