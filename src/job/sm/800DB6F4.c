#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void SpecialGame_FixTiles(void);
void SpecialGame_Init(void);
void SpecialGame_Reset(void);
void SpecialGame_ShuffleTiles(void);
void File_Load(void *arg0, void *arg1);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopSe(s32 arg0);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Shot_Start(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, void *arg7);
#ifdef VERSION_JP
s32 Shot_Update(void *arg0, s32 arg1);
#else
s32 Shot_Update(void *arg0, s32 arg1, s32 arg2);
#endif
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void SpecialGame_ClearRound(void);
void SpecialGame_LoadEffect(void);
void SpecialGame_DrawTiles(void);
void SpecialGame_DrawCursor(void);
void SpecialGame_DrawBoard(void);
void SpecialGame_DrawRound(void);
void SpecialGame_DrawTotal(void);
void SpecialGame_DrawHitTile(void);
void SpecialGame_DrawTextBox(void);
void SpecialGame_DrawBackground(void);
void SpecialGame_DrawPickIcon(void);
void SpecialGame_DrawStartIcon(void);

/* JP has no pause test (the US-only Pad_DisconnectPause), other buttons,
 * and a shorter wait before the help panel. */
#ifdef VERSION_JP
#define ST_UNPAUSED 1
#define ST_PAD_START 0x20
#define ST_PAD_PICK 0x10
#define ST_PAD_NEXT 0x60
#define ST_HELP_WAIT 0xA
#else
#define ST_UNPAUSED (gPadPaused == 0)
#define ST_PAD_START 0x40
#define ST_PAD_PICK 0x40
#define ST_PAD_NEXT 0x80
#define ST_HELP_WAIT 0x17
#endif

/* US 0x800DB6F4 */
void SpecialTraining_Run(void) {
    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        SpecialGame_Reset();
        SpecialGame_Init();
        Dlg_ResetText();
        File_Load(gSpecialTrainingEffectsFile, PS1_ADDR(0x80160000));
        SpecialGame_LoadEffect();
        if (gFade.unk6 != 0) {
            gSmScene.s.unk2 = 0;
        }
    }
    if (ST_UNPAUSED) {
        gMiniGame.unk8++;
    }
    if (gSmScene.s.unk2 == 0) {
        switch (gSpecialGameState) {
        case 0:
            if (ST_UNPAUSED) {
                gMiniGame.unk20++;
            }
            Dlg_DrawText(gSpecialStartText, 8, 0xAC, -1, -1);
            if (gMiniGame.unk16 < 0xA0) {
                if (ST_UNPAUSED) {
                    gMiniGame.unk16 += 5;
                }
            } else if (gDlgTextDone != 0) {
                if (gPadPressed & ST_PAD_START) {
                    Snd_PlaySe(1);
                    SpecialGame_ClearRound();
                    gSpecialGameState = 1;
                }
            }
            Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            SpecialGame_DrawTextBox();
            SpecialGame_DrawTiles();
            if ((u32)gMiniGame.unk20 >= ST_HELP_WAIT || gDlgTextDone != 0) {
                SpecialGame_DrawStartIcon();
            }
            break;
        case 1:
            gMiniGame.unk20 = 0;
            if (ST_UNPAUSED) {
                gMiniGame.unk1C++;
            }
            SpecialGame_DrawRound();
            if (ST_UNPAUSED) {
                if ((u32)gMiniGame.unk1C < 0x1F) {
                    if ((u32)gMiniGame.unk8 % 30 == 0) {
                        SpecialGame_ShuffleTiles();
                        Snd_PlaySe(0x10);
                    }
                } else if ((u32)(gMiniGame.unk1C - 0x1F) < 0x1E) {
                    if ((u32)gMiniGame.unk8 % 15 == 0) {
                        SpecialGame_ShuffleTiles();
                        Snd_PlaySe(0x10);
                    }
                } else if ((u32)(gMiniGame.unk1C - 0x3D) < 0x3C) {
                    if ((gMiniGame.unk8 & 7) == 0) {
                        SpecialGame_ShuffleTiles();
                        Snd_PlaySe(0x10);
                    }
                } else if ((u32)(gMiniGame.unk1C - 0x79) < 0x1E) {
                    if ((gMiniGame.unk8 & 3) == 0) {
                        SpecialGame_ShuffleTiles();
                        Snd_PlaySe(0x10);
                    }
                } else if ((u32)(gMiniGame.unk1C - 0x97) < 0x1E) {
                    if ((gMiniGame.unk8 & 1) == 0) {
                        SpecialGame_ShuffleTiles();
                        Snd_PlaySe(0x10);
                    }
                } else if ((u32)(gMiniGame.unk1C - 0xB5) < 0x1E) {
                    SpecialGame_ShuffleTiles();
                    Snd_PlaySe(0x10);
                }
            }
            if (gMiniGame.unk1C >= 0xD3) {
                gSpecialGameState = 2;
                gTileCells[3] = Rng_Range(3);
                Dlg_ResetText();
                SpecialGame_FixTiles();
            }
            SpecialGame_DrawTiles();
            break;
        case 2:
            switch (gTileCells[3]) {
            case 0:
                Dlg_DrawText(gSpecialPickRedText, 8, 0xAC, -1, -1);
                break;
            case 1:
                Dlg_DrawText(gSpecialPickBlueText, 8, 0xAC, -1, -1);
                break;
            case 2:
                Dlg_DrawText(gSpecialPickYellowText, 8, 0xAC, -1, -1);
                break;
            }
            if (gDlgTextDone != 0) {
                switch (gTileCells[4]) {
                case 0:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 8;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 4;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 1;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 3;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 1:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 9;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 5;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 2;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 0;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 2:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 10;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 6;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 3;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 1;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 3:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 11;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 7;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 0;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 2;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 4:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 0;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 8;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 5;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 7;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 5:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 1;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 9;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 6;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 4;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 6:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 2;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 10;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 7;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 5;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 7:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 3;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 11;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 4;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 6;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 8:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 4;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 0;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 9;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 11;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 9:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 5;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 1;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 10;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 8;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 10:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 6;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 2;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 11;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 9;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 11:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 7;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 3;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 8;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        gTileCells[4] = 10;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                }
            }
            D_8010DBC0[3].x = gTileCellPos[gTileCells[4]].x;
            D_8010DBC0[3].y = gTileCellPos[gTileCells[4]].y;
            SpecialGame_DrawCursor();
            SpecialGame_DrawRound();
#ifdef VERSION_JP
            if (gDlgTextState.unk10 > 0 || gDlgTextDone != 0) {
                SpecialGame_DrawPickIcon();
            }
#else
            if (ST_UNPAUSED) {
                gMiniGame.unk20++;
            }
            if (gMiniGame.unk20 >= 0x17 || gDlgTextDone != 0) {
                SpecialGame_DrawPickIcon();
            }
#endif
            break;
        case 3:
            if (gTileCells[7] == 0) {
                s16 px = gTileCellPos[gTileCells[4]].x + 0x14;
                s16 py = gTileCellPos[gTileCells[4]].y + 0x14;
                Shot_Start(px, py, 0x3E8, px, py, -0x4E20, 0xF, PS1_ADDR(0x80120000));
                switch (gSave[0].unk320[0].type) {
                case 0:
                    Snd_PlaySe(0x44);
                    break;
                case 1:
                    Snd_PlaySe(0x45);
                    break;
                case 2:
                    Snd_PlaySe(0x46);
                    break;
                }
                gTileCells[7]++;
            }
#ifdef VERSION_JP
            if (Shot_Update(&gOt0[gActiveBuffer], 4) == 0) {
#else
            if (Shot_Update(&gOt0[gActiveBuffer], 4, gPadPaused) == 0) {
#endif
                Dlg_ResetText();
                gSpecialGameState = 4;
            }
            SpecialGame_DrawCursor();
            SpecialGame_DrawRound();
            break;
        case 4:
            if (gTileCells[7] == 1) {
                Fade_Start(0x10001, 0x1E, 0x50000000, 0);
                switch (gSave[0].unk320[0].type) {
                case 0:
                    Snd_StopSe(0x44);
                    break;
                case 1:
                    Snd_StopSe(0x45);
                    break;
                case 2:
                    Snd_StopSe(0x46);
                    break;
                }
                gTileCells[7]++;
            }
            if (gFade.unk6 == 0) {
                gSpecialGameState = 5;
            }
            SpecialGame_DrawCursor();
            SpecialGame_DrawRound();
            break;
        case 5:
            if (gTileCells[7] == 2) {
                Fade_Start(0x10000, 0x1E, 0x50000000, 0);
                gTileCells[7]++;
            }
            gTileCells[5] = Rng_Range(3);
            switch (gTileCells[3]) {
            case 0:
                if (gTileCells[4] == gTileCells[0]) {
                    gMiniGame.unk4++;
                    gSpecialGameState = 6;
                    Snd_PlaySe(0x47);
                } else {
                    gSpecialGameState = 7;
                }
                break;
            case 1:
                if (gTileCells[4] == gTileCells[1]) {
                    gMiniGame.unk4++;
                    gSpecialGameState = 6;
                    Snd_PlaySe(0x47);
                } else {
                    gSpecialGameState = 7;
                }
                break;
            case 2:
                if (gTileCells[4] == gTileCells[2]) {
                    gMiniGame.unk4++;
                    gSpecialGameState = 6;
                    Snd_PlaySe(0x47);
                } else {
                    gSpecialGameState = 7;
                }
                break;
            }
            SpecialGame_DrawBoard();
            SpecialGame_DrawRound();
            break;
        case 6:
            if (gMiniGame.unk16 >= -7 && ST_UNPAUSED) {
                gMiniGame.unk16 -= 10;
            }
            if (gDlgTextDone != 0) {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameTalkFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && gMiniGame.unk0 < 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    Dlg_ResetText();
                    gSpecialGameState = 0;
                    gMiniGame.unk0 += 1;
                }
            }
            if (gMiniGame.unk0 == 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    gSpecialGameState = 8;
                }
            }
            if (gMiniGame.unk16 == -8) {
                switch (gTileCells[5]) {
                case 0:
                    Dlg_DrawText(gSpecialRight0Text, 8, 0xAC, -1, -1);
                    break;
                case 1:
                    Dlg_DrawText(gSpecialRight1Text, 8, 0xAC, -1, -1);
                    break;
                case 2:
                    Dlg_DrawText(gSpecialRight2Text, 8, 0xAC, -1, -1);
                    break;
                }
            }
            SpecialGame_DrawHitTile();
            SpecialGame_DrawRound();
            break;
        case 7:
            if (gMiniGame.unk16 >= -7 && ST_UNPAUSED) {
                gMiniGame.unk16 -= 10;
            }
            if (gDlgTextDone != 0) {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameTalkFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && gMiniGame.unk0 < 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    Dlg_ResetText();
                    gSpecialGameState = 0;
                    gMiniGame.unk0 += 1;
                }
            }
            if (gMiniGame.unk0 == 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    gSpecialGameState = 8;
                }
            }
            if (gMiniGame.unk16 == -8) {
                switch (gTileCells[5]) {
                case 0:
                    Dlg_DrawText(gSpecialWrong0Text, 8, 0xAC, -1, -1);
                    break;
                case 1:
                    Dlg_DrawText(gSpecialWrong1Text, 8, 0xAC, -1, -1);
                    break;
                case 2:
                    Dlg_DrawText(gSpecialWrong2Text, 8, 0xAC, -1, -1);
                    break;
                }
            }
            SpecialGame_DrawTiles();
            SpecialGame_DrawRound();
            break;
        case 8:
            if (gTileCells[6] == 0) {
                Dlg_ResetText();
                gTileCells[6]++;
            }
            if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] == 6 || gSave[0].unk320[0].kind == 2 ||
                gSave[0].unk320[0].unk46 == 0x3E7) {
                Dlg_DrawText(gMiniGameMaxedText, 8, 0xAC, -1, -1);
            } else {
                switch ((u16)gMiniGame.unk4) {
                case 0:
                    gMiniGame.unk14 = 0;
                    Dlg_DrawText(gSpecialGain0Text, 8, 0xAC, -1, -1);
                    Dlg_DrawPageIconIfMore(0);
                    break;
                case 1:
                    gMiniGame.unk14 = 5;
                    Dlg_DrawText(gSpecialGain5Text, 8, 0xAC, -1, -1);
                    Dlg_DrawPageIconIfMore(0);
                    break;
                case 2:
                    gMiniGame.unk14 = 10;
                    Dlg_DrawText(gSpecialGain10Text, 8, 0xAC, -1, -1);
                    Dlg_DrawPageIconIfMore(0);
                    break;
                case 3:
                    gMiniGame.unk14 = 20;
                    Dlg_DrawText(gSpecialGain20Text, 8, 0xAC, -1, -1);
                    Dlg_DrawPageIconIfMore(0);
                    break;
                }
            }
            if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameTalkFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && (gPadPressed & ST_PAD_NEXT)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSpecialGameState = 9;
            }
            SpecialGame_DrawTiles();
            SpecialGame_DrawTotal();
            break;
        case 9:
            if (gFade.unk6 == 0) {
                if (gTrainingClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] != 6 && gSave[0].unk320[0].kind != 2) {
                    s16 t = gSave[0].unk320[0].unk46 + gMiniGame.unk14;
                    gSave[0].unk320[0].unk46 = t;
                    if (t >= 0x3E8) {
                        gSave[0].unk320[0].unk46 = 0x3E7;
                    }
                }
                Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
                gSmScene.w = 0x10001;
            }
            Portrait_Draw(gMiniGame.unk16, -0x68, gMiniGameQuietFaces[(u32)gMiniGame.unk8 % 30], 0x38);
            SpecialGame_DrawTiles();
            SpecialGame_DrawTotal();
            break;
        }
    }
    SpecialGame_DrawBackground();
}
