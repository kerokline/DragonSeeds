#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void func_800BF980(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gReceptionStep;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern u8 gDlgLineDone;
extern u8 D_80100BD0;
extern u8 D_80100BD1;
extern u8 D_80100BD8;
extern s32 D_80100BD4;
extern s16 D_80100BDC;
extern u16 D_80084F94;
extern u8 D_8010D388[];
extern void *D_801014E8[];
extern void *gDlgText;
extern Unk24 D_80092170[];
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextDone;

/* US 0x800CBDB8 */
void Reception_Greet(void) {
    s32 ok = 0;
    u32 t;

    if (gReceptionStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gReceptionStep &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        D_80100BD0 = 0;
        D_80100BD4 = 0;
        t = D_80084F94 >> 15;
        D_8010D388[2] = t;
        gDlgText = D_801014E8[t];
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_80100BD0 < 16) {
        D_80100BD0++;
    }
    if (D_80092170[7].unk4 > 0 && D_80092170[6].unk14 == 0x80 &&
        D_80100BDC == 0x240) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80) {
        if (gDlgTextState[6] != 0) {
            if (!(D_80084F94 >> 15)) {
                ok = Menu_DrawChoices(D_80100BD8, 0, 2);
            } else {
                Dlg_DrawNextIcon();
            }
        } else if (gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    gReceptionStep = D_80100BD8 + 0x80000001;
                    Snd_PlaySe(1);
                    D_80100BD8 = 0;
                    func_800BF980();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    Snd_PlaySe(4);
                    gReceptionStep = 0x80000002;
                    func_800BF980();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D388[2] == 0 && ok) {
            gReceptionStep = D_80100BD8 + 0x80000001;
            Snd_PlaySe(1);
            D_80100BD8 = 0;
            func_800BF980();
        }
    } else if (gPadPressed & 0x10) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D388[2] == 0 && ok) {
            Snd_PlaySe(4);
            gReceptionStep = 0x80000002;
            func_800BF980();
        }
    } else if (gPadPressed & 0x80) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && D_8010D388[2] != 0) {
            Snd_PlaySe(3);
            gReceptionStep = 0x80000001;
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (D_8010D388[2] == 0 && ok && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        }
    }
}
