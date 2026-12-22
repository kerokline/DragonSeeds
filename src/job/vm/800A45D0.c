/* Duel_Result, JOB/VM.X US 0x800A45D0. */
#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A784_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Triple;

/* JP (JP disc) has shorter names, so the save block and its records are
   smaller. The text rows have 13 glyphs, 12 pixels wide. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define PAD_OK 0x40
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#endif

typedef struct {
#ifdef VERSION_JP
    u8 unk0[0x1C];
#else
    u8 unk0[0x2C];
#endif
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    s16 unk34;
    u8 unk36[0x4C];
} Entry;

typedef struct {
#ifdef VERSION_JP
    u8 unk0[0x214];
#else
    u8 unk0[0x224];
#endif
    s32 unk224;
    u8 unk228[0x11];
    u8 unk239[100];
    u8 unk29D[78];
    u8 unk2EB[0x35];
#ifdef VERSION_JP
    Entry unk320[18];
    u8 unkB14[0xD80 - 0xB14];
#else
    Entry unk320[25];
    u8 unkFD2[0x2E];
#endif
} D_80084350_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_80093820_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} D_8008A998_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rect6;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A784_t gVmStep;
extern Triple D_800AB140;
extern Triple D_800AB2E0;
extern s32 gDuelWinner;
extern s32 gDuelLoserBroke;
extern s32 gMenuFrameTimer;
extern D_80084350_t gSave[];
extern D_80093820_t gVmWager[];
extern D_8008A998_t gBattleCtx;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 gPadPaused;
extern Rect6 gMenuButtons[];
extern Sprite gSprites[];
extern u8 D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];
extern s16 D_800AAF4C[][ROW_LEN];
extern s16 D_800AAFDC[][ROW_LEN];

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
s32 func_800340D0(s32 arg0);
void Duel_DrawPrize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dragon_DrawName(s32 arg0, s32 arg1);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#define R(p) gSave[p].unk320[gVmWager[p].unk8]

#define BUMP(p, f)            \
    R(p).f++;                 \
    if (R(p).f >= 10000) {    \
        R(p).f = 9999;        \
    }

#define DRAW_PRIZE()                                                                       \
    {                                                                                      \
        s32 x = ((func_800340D0(D_800AB2E0.unk4) * 0x50) >> 12) + 0x50;                    \
        j = (gDuelWinner + 1) & 1;                                                          \
        Duel_DrawPrize(gVmWager[j].unk0, gVmWager[j].unk4, x, 0);                           \
    }

#define BOX(n, dx, y)                                                                      \
    Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[n].unk0 + (dx), gMenuButtons[n].unk2, \
                  gMenuButtons[n].unk4, gMenuButtons[n].unk6, gMenuButtons[n].unk8,              \
                  gMenuButtons[n].unkA, 0x3B0, y)

/* US 0x800A45D0 (JOB/VM.X) */
void Duel_Result(void) {
    s32 i;
    s32 j;
    s32 show;
    s32 k;

    if (gVmStep.unk2 != 0) {
        BUMP(0, unk2C);
        BUMP(1, unk2C);
        switch (gBattleCtx.unk18) {
        case 0:
            BUMP(0, unk2E);
            BUMP(1, unk30);
            if (gBattleCtx.unk24 == 1) {
                BUMP(0, unk32);
            }
            D_800AB2E0.unk4 = 0x400;
            gDuelWinner = 0;
            break;
        case 1:
            BUMP(0, unk30);
            BUMP(1, unk2E);
            if (gBattleCtx.unk20 == 1) {
                BUMP(1, unk32);
            }
            D_800AB2E0.unk4 = 0xC00;
            gDuelWinner = 1;
            break;
        default:
            R(0).unk34++;
            gDuelWinner = 2;
            if (R(0).unk34 >= 10000) {
                R(0).unk34 = 9999;
            }
            BUMP(1, unk34);
            break;
        }
        gDuelLoserBroke = 0;
        if (gDuelWinner != 2) {
            k = (gDuelWinner + 1) & 1;
            switch (gVmWager[k].unk0) {
            case 0:
                if (gSave[gDuelWinner].unk239[gVmWager[k].unk4] < 200) {
                    gSave[gDuelWinner].unk239[gVmWager[k].unk4]++;
                }
                gSave[k].unk239[gVmWager[k].unk4]--;
                break;
            case 1:
                if (gSave[gDuelWinner].unk29D[gVmWager[k].unk4] < 200) {
                    gSave[gDuelWinner].unk29D[gVmWager[k].unk4]++;
                }
                gSave[k].unk29D[gVmWager[k].unk4]--;
                break;
            default:
                gSave[gDuelWinner].unk224 += gVmWager[k].unk4;
                if (gSave[gDuelWinner].unk224 > 99999999) {
                    gSave[gDuelWinner].unk224 = 99999999;
                }
                gSave[k].unk224 -= gVmWager[k].unk4;
                break;
            }
            k = (gDuelWinner + 1) & 1;
            if (gSave[k].unk224 < 100) {
                i = 0;
                for (j = 0; j < 78; j++) {
                    if (gSave[k].unk29D[j] != 0) {
                        i = 1;
                        break;
                    }
                }
                if (i == 0) {
                    for (j = 0; j < 100; j++) {
                        if (gSave[k].unk239[j] != 0) {
                            i = 1;
                            break;
                        }
                    }
                }
                if (i == 0) {
                    gDuelLoserBroke = 1;
                }
            }
        }
        D_800AB140.unk4 = 0;
        gVmStep.unk2 = 0;
    }
    show = 0;
    switch (D_800AB140.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800AB140.unk4++;
    case 1:
        if (gDuelWinner != 2) {
            DRAW_PRIZE();
        } else {
            show |= 1;
        }
        if (D_8008A756 == 0) {
            if (gDuelWinner == 2) {
                D_800AB140.unk4 = 4;
            } else {
                D_800AB140.unk4++;
            }
        }
        break;
    case 2:
        D_800AB140.unk8 = 0;
        D_800AB140.unk4++;
    case 3:
        switch (D_800AB140.unk8) {
        case 2:
            D_800AB2E0.unk8 = 0;
            D_800AB140.unk8++;
        case 3:
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_800AB2E0.unk4 = (D_800AB2E0.unk4 + 0x40) & 0xFFF;
                D_800AB2E0.unk8 += 0x40;
            }
            if (D_800AB2E0.unk8 >= 0x800) {
                D_800AB140.unk8++;
            }
            break;
        case 4:
            j = (gDuelWinner + 1) & 1;
            Snd_PlaySe(gVmWager[j].unk0 != 2 ? 10 : 9);
        case 0:
            D_800AB2E0.unk8 = 0;
            D_800AB140.unk8++;
        case 1:
        case 5:
            D_800AB2E0.unk8++;
            if (D_800AB2E0.unk8 >= 0x20) {
                D_800AB140.unk8++;
            }
            break;
        default:
            D_800AB140.unk4++;
            break;
        }
        DRAW_PRIZE();
        break;
    case 4:
        if (gDuelLoserBroke != 0) {
            D_800AB2E0.unk0 = 1;
        } else {
            D_800AB2E0.unk0 = 0;
        }
        D_800AB140.unk4++;
    case 5:
        show |= 1;
        if ((gPadPressed & 0x5000) || (gPad2Pressed & 0x5000)) {
            if (gDuelLoserBroke == 0) {
                Snd_PlaySe(0);
                D_800AB2E0.unk0 = (D_800AB2E0.unk0 + 1) & 1;
            }
        } else if ((gPadPressed & PAD_OK) || (gPad2Pressed & PAD_OK)) {
            Snd_PlaySe(1);
            D_800AB140.unk4++;
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800AB140.unk4++;
    case 7:
        show |= 1;
        if (D_8008A756 == 0) {
            D_800AB140.unk4++;
        }
        break;
    default:
        if (D_800AB2E0.unk0 == 0) {
            *(s32 *)&gVmStep = 0x10002;
        } else {
            *(s32 *)&gVmStep = 0x10004;
        }
        break;
    }
    switch (gDuelWinner) {
    case 0:
        i = 7;
        BOX(i, 0, 0x1E1);
        func_80035610(D_80092248, &gOt2[D_800972FC], 0);
        i = 8;
        BOX(i, 0xA0, 0x1E2);
        func_80035610(D_80092248, &gOt2[D_800972FC], 0);
        break;
    case 1:
        i = 8;
        BOX(i, 0, 0x1E2);
        func_80035610(D_80092248, &gOt2[D_800972FC], 0);
        i = 7;
        BOX(i, 0xA0, 0x1E1);
        func_80035610(D_80092248, &gOt2[D_800972FC], 0);
        break;
    default:
        i = 9;
        BOX(i, 0, 0x1E3);
        func_80035610(D_80092248, &gOt2[D_800972FC], 0);
        break;
    }
    Dragon_DrawName(0, gVmWager[0].unk8);
    Dragon_DrawName(1, gVmWager[1].unk8);
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        gMenuFrameTimer++;
    }
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    if (show & 1) {
        for (j = 0; j < 2; j++) {
            if (gDuelLoserBroke == 0 || j == 1) {
                if (j == D_800AB2E0.unk0) {
                    Menu_DrawFrame(1, gMenuButtons[j + 4].unk0, gMenuButtons[j + 4].unk2,
                                  gMenuButtons[j + 4].unkC);
                } else {
                    Menu_DrawFrame(0, gMenuButtons[j + 4].unk0, gMenuButtons[j + 4].unk2,
                                  gMenuButtons[j + 4].unkC);
                }
                BOX(j + 4, 0, 0x1E0);
                if (j == D_800AB2E0.unk0) {
                    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0xA0;
                } else {
                    gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x30;
                }
                func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
                Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[j + 4].unk0, gMenuButtons[j + 4].unk2,
                              gMenuButtons[j + 4].unk4, gMenuButtons[j + 4].unk6,
                              gMenuButtons[j + 4].unk8, gMenuButtons[j + 4].unkA, 0x3B0, 0x1E0);
                gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
                func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
            }
        }
        if (gDuelLoserBroke == 0) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < ROW_LEN; j++) {
                    Text_DrawGlyph(D_800AAF4C[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < ROW_LEN; j++) {
                    Text_DrawGlyph(D_800AAFDC[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
                }
            }
        }
    }
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0x38, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_80092248 + 0x6C, &gOt3[D_800972FC], 1);
}
