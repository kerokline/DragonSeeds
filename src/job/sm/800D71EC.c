#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopSe(s32 arg0);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void Snd_PlaySe(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
/* Functions in this overlay. */
void Dlg_ResetText(void);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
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

#ifdef VERSION_JP
void Dlg_DrawPageIconIfMore(s32 arg0);

#define MT_DLG_CASE(N, TEXT)                                                \
    case N:                                                                 \
        Dlg_DrawText(TEXT, 8, 0xAC, -1, -1);                                \
        Dlg_DrawPageIconIfMore(0);                                                   \
        break;

/* JP 0x800D448C. An older screen: no pause tests, no skip button, no
 * cursor glyphs, and other tests for the dialog states. */
void MuscleTraining_Run(void) {
    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        MuscleGame_Reset();
        MuscleGame_Init();
        Dlg_ResetText();
        if (gFade.unk6 != 0) {
            gSmScene.s.unk2 = 0;
        }
    }
    if (gSmScene.s.unk2 != 0) {
        goto done;
    }
    switch (gMuscleGameState) {
    case 0:
        if (gMiniGame.unk0 != 0) {
            MuscleGame_ClearRound();
        }
        gMiniGame.unk18++;
        Dlg_DrawText(gMuscleIntroText, 8, 0xAC, -1, -1);
        if (gMiniGame.unk16 < 0xA0) {
            gMiniGame.unk16 += 5;
        }
        if (D_8010DDF0.x < 0x46) {
            D_8010DDF0.x += 2;
            D_8010DEA8[0].x += 2;
            D_8010DE60[0].x += 2;
            D_8010DF18[0].x += 2;
            D_8010DC50[2].x += 2;
            D_8010DC50[1].x += 2;
            D_8010DC50[0].x += 2;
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
                          gMiniGameQuietFaces[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameTalkFaces[gMiniGame.unk8 % 60], 0x38);
        }
        if ((gDlgTextState.unk10 >= 2 && gMiniGame.unk18 >= 0x2C) ||
            gDlgTextDone != 0) {
            MuscleGame_DrawConfirmIcon();
        }
        MuscleGame_DrawTarget();
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 3:
        Dlg_DrawText(gMuscleReadyText, 8, 0xAC, -1, -1);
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
        Dlg_DrawText(gMuscleStartText, 8, 0xAC, -1, -1);
        if (gMuscleCoverSprites[0].y >= -0x5E) {
            gMuscleCoverSprites[0].y -= 0xC;
            gMuscleCoverSprites[1].y -= 0xC;
        } else if (gDlgTextDone != 0) {
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0xE);
                Dlg_ResetText();
                gMuscleGameState = 1;
            }
        }
        MuscleGame_DrawConfirmIcon();
        if ((gDlgTextState.unk10 > 0 && gMiniGame.unk20 >= 0x1C) ||
            gDlgTextDone != 0) {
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] == 6 ||
            gSave[0].unk320[0].kind == 2 || gSave[0].unk320[0].unk42 == 0x3E7) {
            Dlg_DrawText(gMiniGameMaxedText, 8, 0xAC, -1, -1);
        } else if (gMiniGame.unk16 == -8) {
            switch (gMiniGame.unk14) {
                MT_DLG_CASE(0, gMuscleGain0Text)
                MT_DLG_CASE(3, gMuscleGain3Text)
                MT_DLG_CASE(5, gMuscleGain5Text)
                MT_DLG_CASE(6, gMuscleGain6Text)
                MT_DLG_CASE(8, gMuscleGain8Text)
                MT_DLG_CASE(9, gMuscleGain9Text)
                MT_DLG_CASE(10, gMuscleGain10Text)
                MT_DLG_CASE(11, gMuscleGain11Text)
                MT_DLG_CASE(13, gMuscleGain13Text)
                MT_DLG_CASE(15, gMuscleGain15Text)
                MT_DLG_CASE(16, gMuscleGain16Text)
                MT_DLG_CASE(18, gMuscleGain18Text)
                MT_DLG_CASE(20, gMuscleGain20Text)
                MT_DLG_CASE(23, gMuscleGain23Text)
                MT_DLG_CASE(25, gMuscleGain25Text)
                MT_DLG_CASE(30, gMuscleGain30Text)
            }
        }
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameQuietFaces[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameTalkFaces[gMiniGame.unk8 % 30], 0x38);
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
        if (gFade.unk6 == 0) {
            if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] != 6 &&
                gSave[0].unk320[0].kind != 2) {
                gSave[0].unk320[0].unk42 += gMiniGame.unk14;
                if (gSave[0].unk320[0].unk42 >= 0x3E8) {
                    gSave[0].unk320[0].unk42 = 0x3E7;
                }
            }
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            gSmScene.w = 0x10001;
        }
        Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[gMiniGame.unk8 % 30],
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

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        MuscleGame_Reset();
        MuscleGame_Init();
        Dlg_ResetText();
        if (gFade.unk6 != 0) {
            gSmScene.s.unk2 = 0;
        }
        gMuscleTextPage = 0;
        Sprite_Init(&gDlgNextIconSprite, 0, 0x1C, 0, 0, 0x380, 0x1E4);
        gDlgNextIconSprite.w = 8;
        gDlgNextIconSprite.h = 8;
        gDlgNextIconSprite.u = 0xD8;
        gDlgNextIconSprite.x = -0x5C;
        if (gSmScene.s.unk2 != 0) {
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
        Dlg_DrawText(gMuscleIntroText, 8, 0xAC, -1, -1);
        if (gDlgTextHasMore != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (gMiniGame.unk16 < 0xA0 && gPadPaused == 0) {
            gMiniGame.unk16 += 5;
        }
        if (D_8010DDF0.x < 0x46) {
            if (gPadPaused == 0) {
                D_8010DDF0.x += 2;
                D_8010DEA8[0].x += 2;
                D_8010DE60[0].x += 2;
                D_8010DF18[0].x += 2;
                D_8010DC50[2].x += 2;
                D_8010DC50[1].x += 2;
                D_8010DC50[0].x += 2;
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
                    gDlgNextIconSprite.v = -0x70 + i * 8;
                    gDlgNextIconSprite.y = -0x26 + i * 0x30;
                    GsSortSprite(&gDlgNextIconSprite, &gOt3[gActiveBuffer], 1);
                }
            }
        }
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameQuietFaces[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameTalkFaces[gMiniGame.unk8 % 60], 0x38);
        }
        if (gMuscleTextPage == 2 && (gMiniGame.unk18 >= 0x10 || gDlgTextDone != 0)) {
            MuscleGame_DrawConfirmIcon();
        }
        if ((gPadPressed & 0x80) && gDlgTextHasMore != 0) {
            gMiniGame.unk18 = 0;
            gMuscleTextPage++;
        }
        MuscleGame_DrawTarget();
        MuscleGame_SetDigits();
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawBackground();
        break;
    case 3:
        gMuscleTextPage = 0;
        gMiniGame.unk18 = 0;
        Dlg_DrawText(gMuscleReadyText, 8, 0xAC, -1, -1);
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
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
        Dlg_DrawText(gMuscleStartText, 8, 0xAC, -1, -1);
        if (gDlgTextHasMore != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (gMuscleCoverSprites[0].y >= -0x5E) {
            if (gPadPaused == 0) {
                gMuscleCoverSprites[0].y -= 0xC;
                gMuscleCoverSprites[1].y -= 0xC;
            }
        } else if (gDlgTextDone != 0) {
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0xE);
                Dlg_ResetText();
                gMuscleGameState = 1;
            }
        }
        if (gMuscleTextPage == 0) {
            if (gMiniGame.unk20 >= 0x16 || gDlgTextHasMore != 0) {
                gMiniGameButtonIcons[0].x = WIDE_TEXT_X(10, 0x50) - 0x98;
                gMiniGameButtonIcons[0].y = WIDE_TEXT_Y(10, 0) + 0x36;
                MuscleGame_DrawSlashIcon();
            }
        } else {
            if (gMiniGame.unk20 >= 0x38 || gDlgTextDone != 0) {
                gMiniGameButtonIcons[0].x = WIDE_TEXT_X(42, 0x20) - 0x98;
                gMiniGameButtonIcons[0].y = WIDE_TEXT_Y(42, 0x20) + 0x36;
                MuscleGame_DrawSlashIcon();
            }
        }
        if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
            gMiniGame.unk20 = 0;
            gMuscleTextPage++;
        }
        MuscleGame_StepFlames();
        MuscleGame_DrawCandles();
        MuscleGame_DrawCover();
        MuscleGame_DrawTarget();
        MuscleGame_DrawBackground();
        break;
    case 1:
        gMuscleTextPage = 0;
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gMuscleFlameSprites[2].r == 0x20) {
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
        if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] == 6 ||
            gSave[0].unk320[0].kind == 2 || gSave[0].unk320[0].unk42 == 0x3E7) {
            Dlg_DrawText(gMiniGameMaxedText, 8, 0xAC, -1, -1);
        } else if (gMiniGame.unk16 == -8) {
            switch (gMiniGame.unk14) {
            case 0:
                Dlg_DrawText(gMuscleGain0Text, 8, 0xAC, -1, -1);
                break;
            case 3:
                Dlg_DrawText(gMuscleGain3Text, 8, 0xAC, -1, -1);
                break;
            case 5:
                Dlg_DrawText(gMuscleGain5Text, 8, 0xAC, -1, -1);
                break;
            case 6:
                Dlg_DrawText(gMuscleGain6Text, 8, 0xAC, -1, -1);
                break;
            case 8:
                Dlg_DrawText(gMuscleGain8Text, 8, 0xAC, -1, -1);
                break;
            case 9:
                Dlg_DrawText(gMuscleGain9Text, 8, 0xAC, -1, -1);
                break;
            case 10:
                Dlg_DrawText(gMuscleGain10Text, 8, 0xAC, -1, -1);
                break;
            case 11:
                Dlg_DrawText(gMuscleGain11Text, 8, 0xAC, -1, -1);
                break;
            case 13:
                Dlg_DrawText(gMuscleGain13Text, 8, 0xAC, -1, -1);
                break;
            case 15:
                Dlg_DrawText(gMuscleGain15Text, 8, 0xAC, -1, -1);
                break;
            case 16:
                Dlg_DrawText(gMuscleGain16Text, 8, 0xAC, -1, -1);
                break;
            case 18:
                Dlg_DrawText(gMuscleGain18Text, 8, 0xAC, -1, -1);
                break;
            case 20:
                Dlg_DrawText(gMuscleGain20Text, 8, 0xAC, -1, -1);
                break;
            case 23:
                Dlg_DrawText(gMuscleGain23Text, 8, 0xAC, -1, -1);
                break;
            case 25:
                Dlg_DrawText(gMuscleGain25Text, 8, 0xAC, -1, -1);
                break;
            case 30:
                Dlg_DrawText(gMuscleGain30Text, 8, 0xAC, -1, -1);
                break;
            }
        }
        if (gDlgTextHasMore != 0) {
            Dlg_DrawPageIcon(4);
        }
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameQuietFaces[gMiniGame.unk8 % 30], 0x38);
        } else {
            Portrait_Draw(gMiniGame.unk16, -0x68,
                          gMiniGameTalkFaces[gMiniGame.unk8 % 30], 0x38);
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
        if (gFade.unk6 == 0) {
            if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] != 6 &&
                gSave[0].unk320[0].kind != 2) {
                gSave[0].unk320[0].unk42 += gMiniGame.unk14;
                if (gSave[0].unk320[0].unk42 >= 0x3E8) {
                    gSave[0].unk320[0].unk42 = 0x3E7;
                }
            }
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            gSmScene.w = 0x10001;
        }
        Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[gMiniGame.unk8 % 30],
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
