#include "sm.h"

#ifdef VERSION_JP
/* The JP save block is shorter (6-character names). */
typedef struct {
    u8 pad0[0x310];
    u8 unk320; /* JP 0x310 */
    u8 pad321[0x17];
    u8 unk348; /* JP 0x328 */
    u8 unk349; /* JP 0x329 */
    u8 pad34A[0x1C];
    s16 unk366; /* JP 0x346 */
} SaveRec;
#else
typedef struct {
    u8 pad0[0x320];
    u8 unk320;
    u8 pad321[0x27];
    u8 unk348;
    u8 unk349;
    u8 pad34A[0x1C];
    s16 unk366;
} SaveRec;
#endif

typedef struct {
    u16 unk0;
    u16 unk2;
} CellPos;

/* Functions in the US exe that are not named yet. */
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void SpecialGame_FixTiles(void);
void SpecialGame_Init(void);
void SpecialGame_Reset(void);
void SpecialGame_ShuffleTiles(void);
void func_800168F4(void *arg0, s32 arg1);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A760(s32 arg0);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800514A4(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#ifdef VERSION_JP
s32 func_80051548(void *arg0, s32 arg1);
#else
s32 func_80051548(void *arg0, s32 arg1, s32 arg2);
#endif
void func_800BF980(void);
void func_800BFAE4(s32 arg0);
void func_800DB624(void);
void func_800DB65C(void);
void func_800DCB10(void);
void func_800DCC68(void);
void func_800DCD7C(void);
void func_800DCE64(void);
void func_800DCF14(void);
void func_800DD1B8(void);
void func_800DD54C(void);
void func_800DD594(void);
void func_800DD614(void);
void func_800DD65C(void);

extern u8 D_8005AC58[][20];
extern u8 D_80084672;
extern s16 D_8008A756;
extern s16 D_8008A77A;
extern s16 D_800972FC;
extern u8 D_8009FD74[];
typedef struct {
    s16 unk0;
    s16 unk2;
} UnkA778;
extern UnkA778 D_8008A778;
extern u16 D_8010AE54;
extern s16 D_8010AE56;
extern u32 D_8010AE5C;
extern u32 D_8010AE60;
extern u8 D_8010C1D4[];
extern u8 D_8010C26C[];
extern u8 D_8010C304[];
extern u8 D_8010C39C[];
extern u8 D_8010C434[];
extern u8 D_8010C4CC[];
extern u8 D_8010C564[];
extern u8 D_8010C5FC[];
extern u8 D_8010C708[];
extern u8 D_8010C7A0[];
extern u8 D_8010C838[];
extern u8 D_8010C944[];
extern u8 D_8010C9DC[];
extern u8 D_8010CA74[];
extern u8 D_8010CB0C[];
extern u16 D_8010CF58[];
extern u16 D_8010CFD0[];
extern u8 D_8010D098[3][6];
extern u16 D_8010D0B6;
extern u16 D_8010D0B8;
extern u16 D_8010D0BA;
extern u16 D_8010D0BE;
extern Unk24 D_8010DBC0[];
extern s32 gDlgTextDone;
extern s32 gDlgTextState[];
extern UnkAE40 gMiniGame;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern SaveRec gSave;
extern s32 gSpecialGameState;
extern CellPos gTileCellPos[];
extern u16 gTileCells[8];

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
    if (D_8008A778.unk2 != 0) {
        Fade_Start(0x10000, 0x1E, 0x60000000, 0);
        SpecialGame_Reset();
        SpecialGame_Init();
        func_800BF980();
        func_800168F4(D_8009FD74, 0x80160000);
        func_800DB65C();
        if (D_8008A756 != 0) {
            D_8008A778.unk2 = 0;
        }
    }
    if (ST_UNPAUSED) {
        gMiniGame.unk8++;
    }
    if (D_8008A77A == 0) {
        switch (gSpecialGameState) {
        case 0:
            if (ST_UNPAUSED) {
                gMiniGame.unk20++;
            }
            Dlg_DrawText(D_8010C1D4, 8, 0xAC, -1, -1);
            if (gMiniGame.unk16 < 0xA0) {
                if (ST_UNPAUSED) {
                    gMiniGame.unk16 += 5;
                }
            } else if (gDlgTextDone != 0) {
                if (gPadPressed & ST_PAD_START) {
                    Snd_PlaySe(1);
                    func_800DB624();
                    gSpecialGameState = 1;
                }
            }
            func_800193DC(gMiniGame.unk16, -0x68, D_8010CFD0[(u32)gMiniGame.unk8 % 30], 0x38);
            func_800DD54C();
            func_800DCB10();
            if ((u32)gMiniGame.unk20 >= ST_HELP_WAIT || gDlgTextDone != 0) {
                func_800DD65C();
            }
            break;
        case 1:
            gMiniGame.unk20 = 0;
            if (ST_UNPAUSED) {
                gMiniGame.unk1C++;
            }
            func_800DCE64();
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
            if (D_8010AE5C >= 0xD3) {
                gSpecialGameState = 2;
                D_8010D0B6 = Rng_Range(3);
                func_800BF980();
                SpecialGame_FixTiles();
            }
            func_800DCB10();
            break;
        case 2:
            switch (D_8010D0B6) {
            case 0:
                Dlg_DrawText(D_8010C944, 8, 0xAC, -1, -1);
                break;
            case 1:
                Dlg_DrawText(D_8010C9DC, 8, 0xAC, -1, -1);
                break;
            case 2:
                Dlg_DrawText(D_8010CA74, 8, 0xAC, -1, -1);
                break;
            }
            if (gDlgTextDone != 0) {
                switch (D_8010D0B8) {
                case 0:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 8;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 4;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 1;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 3;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 1:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 9;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 5;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 2;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 0;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 2:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 10;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 6;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 3;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 1;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 3:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 11;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 7;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 0;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 2;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 4:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 0;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 8;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 5;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 7;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 5:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 1;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 9;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 6;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 4;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 6:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 2;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 10;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 7;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 5;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 7:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 3;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 11;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 4;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 6;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 8:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 4;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 0;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 9;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 11;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 9:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 5;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 1;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 10;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 8;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 10:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 6;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 2;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 11;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 9;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                case 11:
                    if (gPadPressed & 0x1000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 7;
                    } else if (gPadPressed & 0x4000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 3;
                    } else if (gPadPressed & 0x2000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 8;
                    } else if (gPadPressed & 0x8000) {
                        Snd_PlaySe(0);
                        D_8010D0B8 = 10;
                    } else if (gPadPressed & ST_PAD_PICK) {
                        gSpecialGameState = 3;
                    }
                    break;
                }
            }
            D_8010DBC0[3].unk4 = gTileCellPos[gTileCells[4]].unk0;
            D_8010DBC0[3].unk6 = gTileCellPos[gTileCells[4]].unk2;
            func_800DCC68();
            func_800DCE64();
#ifdef VERSION_JP
            if (gDlgTextState[4] > 0 || gDlgTextState[6] != 0) {
                func_800DD614();
            }
#else
            if (ST_UNPAUSED) {
                gMiniGame.unk20++;
            }
            if (D_8010AE60 >= 0x17 || gDlgTextDone != 0) {
                func_800DD614();
            }
#endif
            break;
        case 3:
            if (gTileCells[7] == 0) {
                s16 px = gTileCellPos[gTileCells[4]].unk0 + 0x14;
                s16 py = gTileCellPos[gTileCells[4]].unk2 + 0x14;
                func_800514A4(px, py, 0x3E8, px, py, -0x4E20, 0xF, 0x80120000);
                switch (D_80084672) {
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
            if (func_80051548(D_8005AC58[D_800972FC], 4) == 0) {
#else
            if (func_80051548(D_8005AC58[D_800972FC], 4, gPadPaused) == 0) {
#endif
                func_800BF980();
                gSpecialGameState = 4;
            }
            func_800DCC68();
            func_800DCE64();
            break;
        case 4:
            if (D_8010D0BE == 1) {
                Fade_Start(0x10001, 0x1E, 0x50000000, 0);
                switch (D_80084672) {
                case 0:
                    func_8001A760(0x44);
                    break;
                case 1:
                    func_8001A760(0x45);
                    break;
                case 2:
                    func_8001A760(0x46);
                    break;
                }
                gTileCells[7]++;
            }
            if (D_8008A756 == 0) {
                gSpecialGameState = 5;
            }
            func_800DCC68();
            func_800DCE64();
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
            func_800DCD7C();
            func_800DCE64();
            break;
        case 6:
            if (gMiniGame.unk16 >= -7 && ST_UNPAUSED) {
                gMiniGame.unk16 -= 10;
            }
            if (gDlgTextDone != 0) {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CFD0[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CF58[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && gMiniGame.unk0 < 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    func_800BF980();
                    gSpecialGameState = 0;
                    gMiniGame.unk0 += 1;
                }
            }
            if (gMiniGame.unk0 == 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    gSpecialGameState = 8;
                }
            }
            if (D_8010AE56 == -8) {
                switch (D_8010D0BA) {
                case 0:
                    Dlg_DrawText(D_8010C26C, 8, 0xAC, -1, -1);
                    break;
                case 1:
                    Dlg_DrawText(D_8010C304, 8, 0xAC, -1, -1);
                    break;
                case 2:
                    Dlg_DrawText(D_8010C39C, 8, 0xAC, -1, -1);
                    break;
                }
            }
            func_800DD1B8();
            func_800DCE64();
            break;
        case 7:
            if (gMiniGame.unk16 >= -7 && ST_UNPAUSED) {
                gMiniGame.unk16 -= 10;
            }
            if (gDlgTextDone != 0) {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CFD0[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CF58[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && gMiniGame.unk0 < 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    func_800BF980();
                    gSpecialGameState = 0;
                    gMiniGame.unk0 += 1;
                }
            }
            if (gMiniGame.unk0 == 3) {
                if (gPadPressed & ST_PAD_NEXT) {
                    gSpecialGameState = 8;
                }
            }
            if (D_8010AE56 == -8) {
                switch (D_8010D0BA) {
                case 0:
                    Dlg_DrawText(D_8010C434, 8, 0xAC, -1, -1);
                    break;
                case 1:
                    Dlg_DrawText(D_8010C4CC, 8, 0xAC, -1, -1);
                    break;
                case 2:
                    Dlg_DrawText(D_8010C564, 8, 0xAC, -1, -1);
                    break;
                }
            }
            func_800DCB10();
            func_800DCE64();
            break;
        case 8:
            if (gTileCells[6] == 0) {
                func_800BF980();
                gTileCells[6]++;
            }
            if (D_8010D098[gSave.unk349 % 3][gSave.unk348] == 6 || gSave.unk320 == 2 ||
                gSave.unk366 == 0x3E7) {
                Dlg_DrawText(D_8010CB0C, 8, 0xAC, -1, -1);
            } else {
                switch ((u16)gMiniGame.unk4) {
                case 0:
                    gMiniGame.unk14 = 0;
                    Dlg_DrawText(D_8010C5FC, 8, 0xAC, -1, -1);
                    func_800BFAE4(0);
                    break;
                case 1:
                    gMiniGame.unk14 = 5;
                    Dlg_DrawText(D_8010C708, 8, 0xAC, -1, -1);
                    func_800BFAE4(0);
                    break;
                case 2:
                    gMiniGame.unk14 = 10;
                    Dlg_DrawText(D_8010C7A0, 8, 0xAC, -1, -1);
                    func_800BFAE4(0);
                    break;
                case 3:
                    gMiniGame.unk14 = 20;
                    Dlg_DrawText(D_8010C838, 8, 0xAC, -1, -1);
                    func_800BFAE4(0);
                    break;
                }
            }
            if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CFD0[(u32)gMiniGame.unk8 % 30], 0x38);
            } else {
                func_800193DC(gMiniGame.unk16, -0x68, D_8010CF58[(u32)gMiniGame.unk8 % 30], 0x38);
            }
            if (gDlgTextDone != 0 && (gPadPressed & ST_PAD_NEXT)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                gSpecialGameState = 9;
            }
            func_800DCB10();
            func_800DCF14();
            break;
        case 9:
            if (D_8008A756 == 0) {
                if (D_8010D098[gSave.unk349 % 3][gSave.unk348] != 6 && gSave.unk320 != 2) {
                    s16 t = gSave.unk366 + D_8010AE54;
                    gSave.unk366 = t;
                    if (t >= 0x3E8) {
                        gSave.unk366 = 0x3E7;
                    }
                }
                Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
                *(s32 *)&D_8008A778 = 0x10001;
            }
            func_800193DC(gMiniGame.unk16, -0x68, D_8010CFD0[(u32)gMiniGame.unk8 % 30], 0x38);
            func_800DCB10();
            func_800DCF14();
            break;
        }
    }
    func_800DD594();
}
