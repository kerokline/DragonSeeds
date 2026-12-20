#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void func_8001A760(s32 arg0);

void func_800BF980(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawStats(void);
void func_800D49EC(s32 arg0);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gBreedStep;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern void *gDlgText;
extern u8 D_80103698[];
extern void *D_80104040[];
extern u8 gDlgLineDone;
extern s32 D_8010D394;
extern u8 D_80100BD0;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern s16 gBreedPhrase;
extern u8 D_8010DAA0;
extern s16 D_8010DAFC;
extern Unk24 D_8010DAF8;
extern Unk24 D_80092170[];
extern s32 gDlgTextState[];
extern s32 gPadPaused;
extern s32 gDlgTextDone;
extern u8 D_8009225C;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800CE514 */
void Breed_PhraseConfirm(void) {
    s32 ok = 0;
    s32 n;

    if (gBreedStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80103698;
        gDlgLineDone = 0;
        D_8010D394 = 0;
        D_80100BD0 = 0;
        func_8001A760(8);
        D_80100BD4 = 0;
    }
    if (D_8008A750[3] != 0) {
        return;
    }
    if (D_8008A750[0] == 0) {
        if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 &&
            D_80092170[6].unk14 == 0x80) {
            if (gDlgTextState[6] != 0) {
                if (D_8010D394 == 1) {
                    ok = Menu_DrawChoices(D_80100BD8, 0, 2);
                } else {
                    Dlg_DrawNextIcon();
                }
            } else if (gDlgTextState[7] != 0) {
                Dlg_DrawNextIcon();
            }
        }
#ifdef VERSION_JP
        if (D_80092170[6].unk14 < 0x80) {
            D_80092170[6].unk15 = D_80092170[6].unk16 = D_80092170[6].unk14 += 8;
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
        } else if (D_80092170[6].unk14 == 0x80) {
#else
        if ((s8)D_80092170[6].unk14 >= 0) {
            if (gPadPaused == 0) {
                D_80092170[6].unk14 += 8;
            }
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
            D_80092170[6].unk15 = D_80092170[6].unk16 = D_80092170[6].unk14;
        } else if (D_80092170[6].unk14 == 0x80) {
#endif
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            if (D_80092170[7].unk4 > 0) {
                D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                    func_800D7080(0, D_80100BD0);
            }
            if (D_8010DAF8.unk4 < -0x90) {
                D_8010DAA0++;
                n = D_8010DAA0;
                D_8010DAF8.unk4 = -n * n + n * 28 - 0x154;
            }
            Breed_DrawStats();
        }
        func_800D49EC(0);
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (gDlgTextDone == 0 || D_8009225C != 0x80) {
        return;
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D394 != 0) {
            if (ok) {
                if (D_80100BD8 == 0) {
                    gBreedStep = 0x80000006;
                } else {
                    gBreedStep = 0x80000002;
                    gBreedPhrase = 0;
                }
                Snd_PlaySe(1);
                D_80100BD8 = 0;
            }
        } else {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            func_800BF980();
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D394 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            func_800BF980();
        } else if (ok && D_8010D394 == 1) {
            Snd_PlaySe(4);
            gBreedStep = 0x80000002;
            gBreedPhrase = 0;
            D_80100BD8 = 0;
        }
#else
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D394 != 0 && ok) {
            if (D_80100BD8 == 0) {
                gBreedStep = 0x80000006;
            } else {
                gBreedStep = 0x80000002;
                gBreedPhrase = 0;
            }
            Snd_PlaySe(1);
            D_80100BD8 = 0;
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D394 != 0 && ok && D_8010D394 == 1) {
            Snd_PlaySe(4);
            gBreedStep = 0x80000002;
            gBreedPhrase = 0;
            D_80100BD8 = 0;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (D_8010D394 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            func_800BF980();
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (ok && D_8010D394 != 0) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        }
    }
}
