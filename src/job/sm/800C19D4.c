#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_DrawNextIcon(void);
void func_800D70C4(s32 arg0);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800FA604[];
extern u8 D_800F89C4[];
extern void *D_800FAFD0[];
extern u8 gDlgLineDone;
extern u8 D_8010D29A;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern u8 D_8010DAF4;
extern s16 D_80092270;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C19D4 */
void WeaponShop_Explain(void) {
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gDlgText = D_800FA604;
        gDlgLineDone = 0;
        D_8010D29A = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_8010DAF4 = 0;
    }
    if (gDlgLineDone != 0 && D_80092270 == 0 &&
        (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) && D_8010D29A != 0) {
        Dlg_DrawNextIcon();
    }
#ifdef VERSION_JP
    D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
    if (D_8010DAF4 < 12) {
        D_8010DAF4++;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D29A == 0) {
                if (D_80092270 == 0) {
                    Snd_PlaySe(1);
                    gDlgLineDone = 0;
                    D_8010D29A = 1;
                    gDlgText = D_800FAFD0[D_80100BD2];
                }
            } else {
                Snd_PlaySe(3);
                D_80100BD2 = 2;
                gWeaponShopStep = 0x80000002;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D29A == 0) {
                Snd_PlaySe(4);
            } else {
                Snd_PlaySe(3);
                D_80100BD2 = 2;
            }
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && D_8010D29A == 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
#else
    if (gDlgTextDone != 0 || gDlgText != D_800FA604) {
        D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
        if (D_8010DAF4 < 12 && gPadPaused == 0) {
            D_8010DAF4++;
        }
    }
    if (D_80100BD1 != 0 && gDlgText == D_800FA604 && gDlgTextDone != 0) {
        func_800D70C4(3);
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && gDlgLineDone != 0 &&
            D_8010D29A == 0 && D_80092270 == 0) {
            Snd_PlaySe(1);
            D_8010D29A = 1;
            gDlgLineDone = 0;
            gDlgText = D_800FAFD0[D_80100BD2];
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && gDlgLineDone != 0 &&
            D_8010D29A == 0) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D29A != 0 &&
            gDlgLineDone != 0) {
            Snd_PlaySe(3);
            D_80100BD2 = 2;
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && D_8010D29A == 0 && gDlgLineDone != 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
#endif
}
