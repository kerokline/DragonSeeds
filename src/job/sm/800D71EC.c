#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopSe(s32 arg0);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void Snd_PlaySe(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
/* Functions in this overlay. */
void Dlg_ResetText(void);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
void MuscleGame_Reset(void);
void MuscleGame_Init(void);
void MuscleGame_ResetRound(void);
void MuscleGame_ClearRound(void);
void MuscleGame_DrawConfirmIcon(void);
void MuscleGame_DrawTarget(void);
void MuscleGame_SetDigits(void);
void MuscleGame_SetTimeDigits(void);
void MuscleGame_StepFlames(void);
void MuscleGame_DrawCandles(void);
void MuscleGame_DrawBackground(void);
void MuscleGame_DrawCover(void);
void MuscleGame_DrawSlashIcon(void);
void MuscleGame_InitResult(void);
void MuscleGame_DrawResult(void);
void MuscleGame_CutOneCandle(void);
void MuscleGame_CutTwoCandles(void);
void MuscleGame_CutThreeCandles(void);

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u32 unk20;
} MG;

#ifdef VERSION_JP
/* The JP save block is shorter (6-character names). */
typedef struct {
    /* 0x000 */ u8 pad0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 pad1[0x17];
    /* 0x328 */ u8 unk348;
    /* 0x329 */ u8 unk349;
    /* 0x32A */ u8 pad2[0x18];
    /* 0x342 */ s16 unk362;
} SaveMG;
#else
typedef struct {
    /* 0x000 */ u8 pad0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 pad1[0x27];
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349;
    /* 0x34A */ u8 pad2[0x18];
    /* 0x362 */ s16 unk362;
} SaveMG;
#endif

extern s16 D_8008A778[];
extern s16 D_8008A756;
extern s16 D_800972FC;
extern u8 gOt3[][20];
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern s32 gDlgTextState[9];
extern s32 gMuscleGameState;
extern MG gMiniGame;
extern SaveMG gSave;
extern Unk24 D_8010DB20;
extern Unk24 D_8010DB78[];
extern Unk24 D_8010DDF0;
extern Unk24 D_8010DEA8[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DF18[];
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DE18[];
extern u8 D_8010DB70;
extern u8 D_8010DD1C;
extern u16 D_8010CFD0[];
extern u16 D_8010CF58[];
extern u8 gTrainingClassTable[][6];
extern u16 D_8010AE68[];
extern u16 D_8010AFE4[];
extern u16 D_8010C0C8[];
extern u16 D_8010CB0C[];
extern u16 D_8010B07C[];
extern u16 D_8010B114[];
extern u16 D_8010B220[];
extern u16 D_8010B32C[];
extern u16 D_8010B438[];
extern u16 D_8010B544[];
extern u16 D_8010B650[];
extern u16 D_8010B75C[];
extern u16 D_8010B868[];
extern u16 D_8010B974[];
extern u16 D_8010BA80[];
extern u16 D_8010BB8C[];
extern u16 D_8010BC98[];
extern u16 D_8010BDA4[];
extern u16 D_8010BEB0[];
extern u16 D_8010BFBC[];

#ifdef VERSION_JP
extern s16 D_8008A77A;
void Dlg_DrawPageIconIfMore(s32 arg0);

#define MT_DLG_CASE(N, TEXT)                                                \
    case N:                                                                 \
        Dlg_DrawText(TEXT, 8, 0xAC, -1, -1);                                \
        Dlg_DrawPageIconIfMore(0);                                                   \
        break;

/* JP 0x800D448C. An older screen: no pause tests, no skip button, no
 * cursor glyphs, and other tests for the dialog states. */
void MuscleTraining_Run(void) {
    if (D_8008A778[1] != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        MuscleGame_Reset();
        MuscleGame_Init();
        Dlg_ResetText();
        if (D_8008A756 != 0) {
            D_8008A778[1] = 0;
        }
    }
    if (D_8008A77A != 0) {
        goto done;
    }
    switch (gMuscleGameState) {
    case 0:
        if (gMiniGame.unk0 != 0) {
            MuscleGame_ClearRound();
        }
        gMiniGame.unk18++;
        Dlg_DrawText(D_8010AE68, 8, 0xAC, -1, -1);
        if (gMiniGame.unk16 < 0xA0) {
            gMiniGame.unk16 += 5;
        }
        if (D_8010DDF0.unk4 < 0x46) {
            D_8010DDF0.unk4 += 2;
            D_8010DEA8[0].unk4 += 2;
            D_8010DE60[0].unk4 += 2;
            D_8010DF18[0].unk4 += 2;
            D_8010DC50[2].unk4 += 2;
            D_8010DC50[1].unk4 += 2;
            D_8010DC50[0].unk4 += 2;
        } else if (gDlgTextDone != 0) {
            switch (gMiniGame.unkE) {
            case 5:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 6;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 9;
                } else if (gPadPressed & 0x20) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 6:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 7;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 5;
                } else if (gPadPressed & 0x20) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 7:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 8;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 6;
                } else if (gPadPressed & 0x20) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 8:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 9;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 7;
                } else if (gPadPressed & 0x20) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 9:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 5;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 8;
                } else if (gPadPressed & 0x20) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            }
        }
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CFD0[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CF58[gMiniGame.unk8 % 60], 0x38);
        }
        if ((gDlgTextState[4] >= 2 && gMiniGame.unk18 >= 0x2C) ||
            gDlgTextState[6] != 0) {
            MuscleGame_DrawConfirmIcon();
        }
        MuscleGame_DrawTarget();
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 3:
        Dlg_DrawText(D_8010AFE4, 8, 0xAC, -1, -1);
        if ((gPadPressed & 0x40) && gDlgTextDone != 0) {
            Snd_PlaySe(4);
            Dlg_ResetText();
            gMuscleGameState = 0;
            gMiniGame.unk18 = 0;
        } else if ((gPadPressed & 0x20) && gDlgTextDone != 0) {
            Snd_PlaySe(0xD);
            Dlg_ResetText();
            gMuscleGameState = 4;
        }
        MuscleGame_DrawTarget();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 4:
        gMiniGame.unk20++;
        Dlg_DrawText(D_8010C0C8, 8, 0xAC, -1, -1);
        if (D_8010DB78[0].unk6 >= -0x5E) {
            D_8010DB78[0].unk6 -= 0xC;
            D_8010DB78[1].unk6 -= 0xC;
        } else if (gDlgTextDone != 0) {
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0xE);
                Dlg_ResetText();
                gMuscleGameState = 1;
            }
        }
        MuscleGame_DrawConfirmIcon();
        if ((gDlgTextState[4] > 0 && gMiniGame.unk20 >= 0x1C) ||
            gDlgTextState[6] != 0) {
            MuscleGame_DrawSlashIcon();
        }
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawCover();
        MuscleGame_DrawTarget();
        MuscleGame_DrawBackground();
        break;
    case 1:
        MuscleGame_DrawCover();
        MuscleGame_DrawTarget();
        MuscleGame_DrawBackground();
        gMiniGame.unk10++;
        if (gMiniGame.unk10 >= 0x129) {
            MuscleGame_InitResult();
            Snd_StopSe(0xE);
            gMuscleGameState = 2;
        } else if (gPadPressed & 0x20) {
            MuscleGame_InitResult();
            Snd_StopSe(0xE);
            Snd_PlaySe(0x11);
            gMuscleGameState = 2;
            gMiniGame.unk12 = gMiniGame.unk10;
        }
        break;
    case 2:
        gMiniGame.unk2 = gMiniGame.unk12 / 30;
        gMiniGame.unkC = (gMiniGame.unk12 % 30) / 3;
        if (gMiniGame.unk10 >= 0x129) {
            gMiniGame.unkC = 9;
            gMiniGame.unk2 = 9;
            gMiniGame.unk4 = 0;
            gMuscleGameState = 5;
            break;
        }
        switch (gMiniGame.unkE) {
#define ROUND_CASE(E)                                                       \
    case E:                                                                 \
        switch (gMiniGame.unk2) {                                           \
        case E - 1:                                                         \
            if (gMiniGame.unkC == 7) {                                      \
                gMuscleGameState = 6;                                       \
                gMiniGame.unk4 = 3;                                         \
            } else if (gMiniGame.unkC >= 8) {                               \
                gMuscleGameState = 7;                                       \
                gMiniGame.unk4 = 5;                                         \
            } else {                                                        \
                gMuscleGameState = 5;                                       \
                gMiniGame.unk4 = 0;                                         \
            }                                                               \
            break;                                                          \
        case E:                                                             \
            if (gMiniGame.unkC == 0) {                                      \
                gMuscleGameState = 8;                                       \
                gMiniGame.unk4 = 10;                                        \
            } else if (gMiniGame.unkC < 3) {                                \
                gMuscleGameState = 7;                                       \
                gMiniGame.unk4 = 5;                                         \
            } else if (gMiniGame.unkC == 3) {                               \
                gMuscleGameState = 6;                                       \
                gMiniGame.unk4 = 3;                                         \
            } else {                                                        \
                gMuscleGameState = 5;                                       \
                gMiniGame.unk4 = 0;                                         \
            }                                                               \
            break;                                                          \
        default:                                                            \
            gMuscleGameState = 5;                                           \
            gMiniGame.unk4 = 0;                                             \
            break;                                                          \
        }                                                                   \
        break;
        ROUND_CASE(5)
        ROUND_CASE(6)
        ROUND_CASE(7)
        ROUND_CASE(8)
        ROUND_CASE(9)
#undef ROUND_CASE
        }
        break;
    case 5:
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x60)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 0;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 6:
        MuscleGame_CutOneCandle();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x60)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 3;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 7:
        MuscleGame_CutTwoCandles();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x60)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 5;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 8:
        MuscleGame_CutThreeCandles();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x60)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 10;
        MuscleGame_SetTimeDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 9:
        if (gMiniGame.unk16 >= -7) {
            gMiniGame.unk16 -= 10;
        }
        if (gTrainingClassTable[gSave.unk349 % 3][gSave.unk348] == 6 ||
            gSave.unk320 == 2 || gSave.unk362 == 0x3E7) {
            Dlg_DrawText(D_8010CB0C, 8, 0xAC, -1, -1);
        } else if (gMiniGame.unk16 == -8) {
            switch (gMiniGame.unk14) {
                MT_DLG_CASE(0, D_8010B07C)
                MT_DLG_CASE(3, D_8010B114)
                MT_DLG_CASE(5, D_8010B220)
                MT_DLG_CASE(6, D_8010B32C)
                MT_DLG_CASE(8, D_8010B438)
                MT_DLG_CASE(9, D_8010B544)
                MT_DLG_CASE(10, D_8010B650)
                MT_DLG_CASE(11, D_8010B75C)
                MT_DLG_CASE(13, D_8010B868)
                MT_DLG_CASE(15, D_8010B974)
                MT_DLG_CASE(16, D_8010BA80)
                MT_DLG_CASE(18, D_8010BB8C)
                MT_DLG_CASE(20, D_8010BC98)
                MT_DLG_CASE(23, D_8010BDA4)
                MT_DLG_CASE(25, D_8010BEB0)
                MT_DLG_CASE(30, D_8010BFBC)
            }
        }
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CFD0[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CF58[gMiniGame.unk8 % 30], 0x38);
        }
        if (gDlgTextDone != 0 && (gPadPressed & 0x60)) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gMuscleGameState = 10;
        }
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 10:
        if (D_8008A756 == 0) {
            if (gTrainingClassTable[gSave.unk349 % 3][gSave.unk348] != 6 &&
                gSave.unk320 != 2) {
                gSave.unk362 += gMiniGame.unk14;
                if (gSave.unk362 >= 0x3E8) {
                    gSave.unk362 = 0x3E7;
                }
            }
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            *(s32 *)D_8008A778 = 0x10001;
        }
        Portrait_Draw(gMiniGame.unk16, -0x68, D_8010CFD0[gMiniGame.unk8 % 30],
                      0x38);
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    }
done:
    gMiniGame.unk8++;
}
#else
/* US 0x800D71EC */
void MuscleTraining_Run(void) {
    s32 i;

    if (D_8008A778[1] != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        MuscleGame_Reset();
        MuscleGame_Init();
        Dlg_ResetText();
        if (D_8008A756 != 0) {
            D_8008A778[1] = 0;
        }
        D_8010DB70 = 0;
        func_800D6FCC(&D_8010DB20, 0, 0x1C, 0, 0, 0x380, 0x1E4);
        D_8010DB20.unk8 = 8;
        D_8010DB20.unkA = 8;
        D_8010DB20.unkE = 0xD8;
        D_8010DB20.unk4 = -0x5C;
        if (D_8008A778[1] != 0) {
            goto done;
        }
    }
    switch (gMuscleGameState) {
    case 0:
        if (gMiniGame.unk0 != 0) {
            MuscleGame_ClearRound();
        }
        if (gPadPaused == 0) {
            gMiniGame.unk18++;
        }
        Dlg_DrawText(D_8010AE68, 8, 0xAC, -1, -1);
        if (gDlgTextHasMore != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (gMiniGame.unk16 < 0xA0 && gPadPaused == 0) {
            gMiniGame.unk16 += 5;
        }
        if (D_8010DDF0.unk4 < 0x46) {
            if (gPadPaused == 0) {
                D_8010DDF0.unk4 += 2;
                D_8010DEA8[0].unk4 += 2;
                D_8010DE60[0].unk4 += 2;
                D_8010DF18[0].unk4 += 2;
                D_8010DC50[2].unk4 += 2;
                D_8010DC50[1].unk4 += 2;
                D_8010DC50[0].unk4 += 2;
            }
        } else if (gDlgTextDone != 0) {
            switch (gMiniGame.unkE) {
            case 5:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 6;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 9;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 6:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 7;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 5;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 7:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 8;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 6;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 8:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 9;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 7;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            case 9:
                if (gPadPressed & 0x1000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 5;
                } else if (gPadPressed & 0x4000) {
                    Snd_PlaySe(0);
                    gMiniGame.unkE = 8;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    Dlg_ResetText();
                    gMuscleGameState = 3;
                }
                break;
            }
            if (gMiniGame.unk18 & 8) {
                for (i = 0; i < 2; i++) {
                    D_8010DB20.unkF = -0x70 + i * 8;
                    D_8010DB20.unk6 = -0x26 + i * 0x30;
                    func_80035610(&D_8010DB20, gOt3[D_800972FC], 1);
                }
            }
        }
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CFD0[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CF58[gMiniGame.unk8 % 60], 0x38);
        }
        if (D_8010DB70 == 2 && (gMiniGame.unk18 >= 0x10 || gDlgTextDone != 0)) {
            MuscleGame_DrawConfirmIcon();
        }
        if ((gPadPressed & 0x80) && gDlgTextHasMore != 0) {
            gMiniGame.unk18 = 0;
            D_8010DB70++;
        }
        MuscleGame_DrawTarget();
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 3:
        D_8010DB70 = 0;
        gMiniGame.unk18 = 0;
        Dlg_DrawText(D_8010AFE4, 8, 0xAC, -1, -1);
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Dlg_DrawPageIcon(4);
        }
        if ((gPadPressed & 0x10) && gDlgTextDone != 0) {
            Snd_PlaySe(4);
            Dlg_ResetText();
            gMuscleGameState = 0;
            gMiniGame.unk18 = 0;
        } else if ((gPadPressed & 0x80) && gDlgTextDone != 0) {
            Snd_PlaySe(0xD);
            Dlg_ResetText();
            gMuscleGameState = 4;
        }
        MuscleGame_DrawTarget();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 4:
        if (gPadPaused == 0) {
            gMiniGame.unk20++;
        }
        Dlg_DrawText(D_8010C0C8, 8, 0xAC, -1, -1);
        if (gDlgTextState[7] != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (D_8010DB78[0].unk6 >= -0x5E) {
            if (gPadPaused == 0) {
                D_8010DB78[0].unk6 -= 0xC;
                D_8010DB78[1].unk6 -= 0xC;
            }
        } else if (gDlgTextState[6] != 0) {
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0xE);
                Dlg_ResetText();
                gMuscleGameState = 1;
            }
        }
        if (D_8010DB70 == 0) {
            if (gMiniGame.unk20 >= 0x16 || gDlgTextHasMore != 0) {
                D_8010DE18[0].unk4 = -0x48;
                D_8010DE18[0].unk6 = 0x36;
                MuscleGame_DrawSlashIcon();
            }
        } else {
            if (gMiniGame.unk20 >= 0x38 || gDlgTextDone != 0) {
                D_8010DE18[0].unk4 = -0x78;
                D_8010DE18[0].unk6 = 0x56;
                MuscleGame_DrawSlashIcon();
            }
        }
        if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
            gMiniGame.unk20 = 0;
            D_8010DB70++;
        }
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawCover();
        MuscleGame_DrawTarget();
        MuscleGame_DrawBackground();
        break;
    case 1:
        D_8010DB70 = 0;
        MuscleGame_DrawCover();
        MuscleGame_DrawTarget();
        MuscleGame_DrawBackground();
        gMiniGame.unk10++;
        if (gMiniGame.unk10 >= 0x129) {
            MuscleGame_InitResult();
            Snd_StopSe(0xE);
            gMuscleGameState = 2;
        } else if (gPadPressed & 0x20) {
            MuscleGame_InitResult();
            Snd_StopSe(0xE);
            Snd_PlaySe(0x11);
            gMuscleGameState = 2;
            gMiniGame.unk12 = gMiniGame.unk10;
        }
        break;
    case 2:
        gMiniGame.unk2 = gMiniGame.unk12 / 30;
        gMiniGame.unkC = (gMiniGame.unk12 % 30) / 3;
        if (gMiniGame.unk10 >= 0x129) {
            gMiniGame.unkC = 9;
            gMiniGame.unk2 = 9;
            gMiniGame.unk4 = 0;
            gMuscleGameState = 5;
            break;
        }
        switch (gMiniGame.unkE) {
#define ROUND_CASE(E)                                                       \
    case E:                                                                 \
        switch (gMiniGame.unk2) {                                           \
        case E - 1:                                                         \
            if (gMiniGame.unkC == 7) {                                      \
                gMuscleGameState = 6;                                       \
                gMiniGame.unk4 = 3;                                         \
            } else if (gMiniGame.unkC >= 8) {                               \
                gMuscleGameState = 7;                                       \
                gMiniGame.unk4 = 5;                                         \
            } else {                                                        \
                gMuscleGameState = 5;                                       \
                gMiniGame.unk4 = 0;                                         \
            }                                                               \
            break;                                                          \
        case E:                                                             \
            if (gMiniGame.unkC == 0) {                                      \
                gMuscleGameState = 8;                                       \
                gMiniGame.unk4 = 10;                                        \
            } else if (gMiniGame.unkC < 3) {                                \
                gMuscleGameState = 7;                                       \
                gMiniGame.unk4 = 5;                                         \
            } else if (gMiniGame.unkC == 3) {                               \
                gMuscleGameState = 6;                                       \
                gMiniGame.unk4 = 3;                                         \
            } else {                                                        \
                gMuscleGameState = 5;                                       \
                gMiniGame.unk4 = 0;                                         \
            }                                                               \
            break;                                                          \
        default:                                                            \
            gMuscleGameState = 5;                                           \
            gMiniGame.unk4 = 0;                                             \
            break;                                                          \
        }                                                                   \
        break;
        ROUND_CASE(5)
        ROUND_CASE(6)
        ROUND_CASE(7)
        ROUND_CASE(8)
        ROUND_CASE(9)
#undef ROUND_CASE
        }
        break;
    case 5:
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x80)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 0;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 6:
        MuscleGame_CutOneCandle();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x80)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 3;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 7:
        MuscleGame_CutTwoCandles();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x80)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 5;
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 8:
        MuscleGame_CutThreeCandles();
        if (D_8010DD1C == 0x20) {
            Snd_PlaySe(0xF);
        }
        gMiniGame.unk1C++;
        if (gMiniGame.unk1C >= 0x1E && (gPadPressed & 0x80)) {
            if (gMiniGame.unk0 < 2) {
                gMiniGame.unk0++;
                gMuscleGameState = 0;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            } else if (gMiniGame.unk0 == 2) {
                Dlg_ResetText();
                gMuscleGameState = 9;
                gMiniGame.unk14 += gMiniGame.unk4;
                MuscleGame_ResetRound();
            }
        }
        gMiniGame.unk4 = 10;
        MuscleGame_SetTimeDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawTarget();
        MuscleGame_DrawResult();
        break;
    case 9:
        if (gMiniGame.unk16 >= -7 && gPadPaused == 0) {
            gMiniGame.unk16 -= 10;
        }
        if (gTrainingClassTable[gSave.unk349 % 3][gSave.unk348] == 6 ||
            gSave.unk320 == 2 || gSave.unk362 == 0x3E7) {
            Dlg_DrawText(D_8010CB0C, 8, 0xAC, -1, -1);
        } else if (gMiniGame.unk16 == -8) {
            switch (gMiniGame.unk14) {
            case 0:
                Dlg_DrawText(D_8010B07C, 8, 0xAC, -1, -1);
                break;
            case 3:
                Dlg_DrawText(D_8010B114, 8, 0xAC, -1, -1);
                break;
            case 5:
                Dlg_DrawText(D_8010B220, 8, 0xAC, -1, -1);
                break;
            case 6:
                Dlg_DrawText(D_8010B32C, 8, 0xAC, -1, -1);
                break;
            case 8:
                Dlg_DrawText(D_8010B438, 8, 0xAC, -1, -1);
                break;
            case 9:
                Dlg_DrawText(D_8010B544, 8, 0xAC, -1, -1);
                break;
            case 10:
                Dlg_DrawText(D_8010B650, 8, 0xAC, -1, -1);
                break;
            case 11:
                Dlg_DrawText(D_8010B75C, 8, 0xAC, -1, -1);
                break;
            case 13:
                Dlg_DrawText(D_8010B868, 8, 0xAC, -1, -1);
                break;
            case 15:
                Dlg_DrawText(D_8010B974, 8, 0xAC, -1, -1);
                break;
            case 16:
                Dlg_DrawText(D_8010BA80, 8, 0xAC, -1, -1);
                break;
            case 18:
                Dlg_DrawText(D_8010BB8C, 8, 0xAC, -1, -1);
                break;
            case 20:
                Dlg_DrawText(D_8010BC98, 8, 0xAC, -1, -1);
                break;
            case 23:
                Dlg_DrawText(D_8010BDA4, 8, 0xAC, -1, -1);
                break;
            case 25:
                Dlg_DrawText(D_8010BEB0, 8, 0xAC, -1, -1);
                break;
            case 30:
                Dlg_DrawText(D_8010BFBC, 8, 0xAC, -1, -1);
                break;
            }
        }
        if (gDlgTextState[7] != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CFD0[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          D_8010CF58[gMiniGame.unk8 % 30], 0x38);
        }
        if (gDlgTextDone != 0 && (gPadPressed & 0x80)) {
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gMuscleGameState = 10;
        }
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 10:
        if (D_8008A756 == 0) {
            if (gTrainingClassTable[gSave.unk349 % 3][gSave.unk348] != 6 &&
                gSave.unk320 != 2) {
                gSave.unk362 += gMiniGame.unk14;
                if (gSave.unk362 >= 0x3E8) {
                    gSave.unk362 = 0x3E7;
                }
            }
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            *(s32 *)D_8008A778 = 0x10001;
        }
        Portrait_Draw(gMiniGame.unk16, -0x68, D_8010CFD0[gMiniGame.unk8 % 30],
                      0x38);
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    }
done:
    if (gPadPaused == 0) {
        gMiniGame.unk8++;
    }
}
#endif
