#include "common.h"

/* JP (JP disc) draws other text: 7 glyphs in each row, 16 pixels wide, with
   other codes. The save block is 0xD80 bytes, with shorter name fields. JP
   does not test the pause. */
#ifdef VERSION_JP
#define GLYPH_W 16
#define ROUND_GLYPH 0x21
#define ROUND_X 0x80
#define TITLE_LEN 7
#define TITLE_X 0xB0
#define PLAYER_GLYPH 0x22
#define HEAD_LEN 7
#define HEAD_X 0x10
#define NAME_CUT 0x10
#define KIND_CUT 0x20
#define SAVE_SIZE 0xD80
#else
#define GLYPH_W 8
#define ROUND_GLYPH 0x5B6
#define ROUND_X 0xB0
#define TITLE_LEN 22
#define TITLE_X 0x78
#define PLAYER_GLYPH 0x5B7
#define HEAD_LEN 15
#define HEAD_X 8
#define NAME_CUT 0
#define KIND_CUT 0
#define SAVE_SIZE 0x1000
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 pad4[4];
    s32 unk14;
    s32 pad18[2];
    s32 unk20;
    s32 pad24[3];
    s32 pad30;
    s32 unk34;
} D_800A84A8_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Slot;

typedef struct {
    Slot e[3];
    u8 unk18;
    u8 pad19;
} D_80091DB8_t;

typedef struct {
    u8 pad0[0x321 - NAME_CUT];
    u8 unk321;
    u8 unk322;
    u8 pad323[0x348 - KIND_CUT - (0x323 - NAME_CUT)];
    u8 unk348;
    u8 unk349;
    u8 pad34A[0x356 - 0x34A];
    u16 unk356;
    u16 unk358;
    u16 unk35A;
    u16 unk35C;
    u16 unk35E;
    u16 unk360;
    u16 unk362;
    u16 unk364;
    u16 unk366;
    u16 unk368;
    u8 pad36A[0x380 - 0x36A];
    u8 unk380;
    u8 pad381;
    u16 unk382;
    u16 unk384;
    u8 pad386[0x38F - 0x386];
    u8 unk38F;
    u8 unk390;
    u8 pad391;
    u8 unk392;
    u8 unk393;
    u8 unk394;
    u8 unk395;
    u8 unk396;
    u8 pad397;
    u8 unk398;
    u8 unk399;
    u8 unk39A;
    u8 pad39B;
    u16 unk39C;
    u16 unk39E;
    u8 pad3A0[SAVE_SIZE - (0x3A0 - KIND_CUT)];
} Fighter;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

typedef struct {
    u8 unk0[6];
} D_800A5BE8_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} D_800A66C8_t;

typedef struct {
    u8 unk0[12];
} Item;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

typedef struct {
    u8 unk0[0x6C];
} D_80092248_t;

typedef union {
    s32 word;
    struct {
        s16 a;
        s16 b;
    } h;
} Step_t;
extern Step_t gCmStep;
extern Pair D_800A8480;
extern D_800A84A8_t gTeamPanels;
extern Pair gTeamCarryHp[];
extern s32 gBattleCtx[];
extern D_80091DB8_t gTeam[];
extern s32 gTeamWinner;
extern s16 D_8008A756;
extern s8 gNowLoading;
extern D_800A5BE8_t gRosterForms[];
extern D_800A66C8_t gRosterStats[];
extern Item gWeaponStats[];
extern Item gReflectorStats[];
extern Fighter gSave[];
extern u8 gModelForms[][6];
extern D_80084340_t gBattleSetup;
extern u8 D_800A83DC[];
extern s32 gCmModeState;
extern s32 gPadPaused;
extern s32 gMenuFrameTimer;
extern s32 D_8008A9AC;
extern s16 D_800A80D0[];
extern s16 D_800A80B0[];
extern s16 gMenuButtons[][8];
extern D_80092248_t D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];

s32 Team_RunRoundPanel(s32 arg0, s32 arg1);
s32 Team_CalcStat(s32 arg0, s32 arg1);
s32 Gear_Level(s32 arg0, s32 arg1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3);
s32 Rng_Range(s32);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                        s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009F830 (JOB/CM.X) */
void Team_Round(void) {
    s32 res[2];
    s32 buf[8];
    s32 p;
    s32 n;
    s32 id;
    Pair *c;
    s32 x;
    s32 y;

    if (gCmStep.h.b != 0) {
        gCmStep.h.b = 0;
        D_800A8480.unk0 = 0;
        gTeamPanels.unk0 = 0;
        gTeamPanels.unk20 = 0;
        gTeamCarryHp[0].unk0 = 0;
        gTeamCarryHp[0].unk4 = 0;
        gTeamCarryHp[1].unk0 = 0;
        gTeamCarryHp[1].unk4 = 0;
        if (gBattleCtx[5] == 0) {
            gTeam[0].unk18 = 0;
            gTeam[1].unk18 = 0;
        } else {
            switch (gBattleCtx[6]) {
            case 0:
                gTeamCarryHp[0].unk0 = 1;
                gTeamCarryHp[1].unk0 = 0;
                gTeamCarryHp[1].unk4 = 0;
                gTeamCarryHp[0].unk4 = gBattleCtx[13];
                gTeam[1].unk18 += 1;
                break;
            case 1:
                gTeamCarryHp[0].unk0 = 0;
                gTeamCarryHp[0].unk4 = 0;
                gTeamCarryHp[1].unk0 = gBattleCtx[6];
                gTeamCarryHp[1].unk4 = gBattleCtx[14];
                gTeam[0].unk18 += 1;
                break;
            default:
                if (gBattleCtx[8] != 0) {
                    gTeam[0].unk18++;
                    gTeam[1].unk18++;
                }
                break;
            }
            if (gTeam[0].unk18 < 3) {
                if (gTeam[1].unk18 < 3) {
                    goto skip;
                }
                goto zero;
            }
            if (gTeam[1].unk18 >= 3) {
                gTeamWinner = 2;
            } else {
                gTeamWinner = 1;
            }
            goto setstep;
        zero:
            gTeamWinner = 0;
        setstep:
            gCmStep.word = 0x10003;
        }
    skip:
        gTeamPanels.unk14 = gTeam[0].unk18;
        gTeamPanels.unk34 = gTeam[1].unk18;
    }
    switch (D_800A8480.unk0) {
    case 1:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8480.unk0++;
        goto common;
    case 3:
        D_800A8480.unk0++;
    case 4:
        res[0] = Team_RunRoundPanel(0, 0);
        res[1] = Team_RunRoundPanel(1, 0);
        if (res[0] == 1 && res[1] == res[0]) {
            D_800A8480.unk0++;
        } else if (res[0] == 2) {
            gTeamWinner = 1;
            D_800A8480.unk0 = 7;
        } else if (res[1] == 2) {
            gTeamWinner = 0;
            D_800A8480.unk0 = 7;
        }
        break;
    case 5:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        D_800A8480.unk0++;
    case 6:
        res[0] = Team_RunRoundPanel(0, 1);
        res[1] = Team_RunRoundPanel(1, 1);
        if (D_8008A756 == 0) {
            gNowLoading = 1;
            D_800A8480.unk0 = 100;
        }
        break;
    case 7:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8480.unk0++;
    case 2:
    case 8:
    common:
        res[0] = Team_RunRoundPanel(0, 1);
        res[1] = Team_RunRoundPanel(1, 1);
        if (D_8008A756 == 0) {
    case 0:
            D_800A8480.unk0++;
        }
        break;
    case 9:
        gCmStep.word = 0x10003;
        break;
    default:
        for (p = 0; p < 2; p++) {
            n = gTeam[p].unk18;
            id = gTeam[p].e[n].unk0;
            n = gRosterForms[id].unk0[0];
            gSave[p].unk321 = n;
            n = gRosterForms[id].unk0[1];
            gSave[p].unk322 = n;
            n = gRosterForms[id].unk0[2];
            gSave[p].unk348 = n;
            n = gRosterForms[id].unk0[3];
            gSave[p].unk349 = n;
            n = gRosterStats[id].unk0;
            gSave[p].unk356 = n;
            n = gRosterStats[id].unk2;
            gSave[p].unk358 = n;
            n = gRosterStats[id].unk4;
            c = &gTeamCarryHp[p];
            if (c->unk0 == 0) {
                gSave[p].unk35A = n;
            } else {
                gSave[p].unk35A = (u16)c->unk4 + n / 2;
                if ((s16)gSave[p].unk35A >= n) {
                    gSave[p].unk35A = n;
                }
                gSave[p].unk35C = 0;
            }
            n = gRosterStats[id].unkC;
            gSave[p].unk360 = 0;
            gSave[p].unk35E = n;
            n = gRosterStats[id].unkA;
            gSave[p].unk364 = 0;
            gSave[p].unk362 = n;
            n = gRosterStats[id].unk6;
            gSave[p].unk368 = 0;
            gSave[p].unk366 = n;
            n = gRosterStats[id].unk8;
            gSave[p].unk380 = n;
            n = Team_CalcStat(0, id);
            gSave[p].unk384 = n;
            n = Team_CalcStat(1, id);
            gSave[p].unk382 = n;
            n = gRosterForms[id].unk0[4];
            gSave[p].unk38F = n;
            n = gRosterForms[id].unk0[5];
            gSave[p].unk395 = n;
            gSave[p].unk39C = gSave[p].unk321;
            gSave[p].unk39E = gModelForms[gSave[p].unk349][gSave[p].unk348];
            gSave[p].unk390 = gWeaponStats[gSave[p].unk38F].unk0[2];
            gSave[p].unk392 = gWeaponStats[gSave[p].unk38F].unk0[4];
            gSave[p].unk393 = Gear_Level(0, gSave[p].unk38F);
            gSave[p].unk394 = gWeaponStats[gSave[p].unk38F].unk0[10];
            gSave[p].unk396 = gReflectorStats[gSave[p].unk395].unk0[2];
            gSave[p].unk398 = gReflectorStats[gSave[p].unk395].unk0[4];
            gSave[p].unk399 = Gear_Level(1, gSave[p].unk395);
            gSave[p].unk39A = gReflectorStats[gSave[p].unk395].unk0[10];
        }
        gBattleSetup.unk0 = 1;
        gBattleSetup.unk2 = 2;
        gBattleSetup.unk4 = 0;
        id = Rng_Range(2);
        gBattleSetup.unk6 = D_800A83DC[id];
        gBattleSetup.unk8 = 0;
        gBattleSetup.unkA = 0;
        gBattleCtx[0] = 0x10002;
        gBattleCtx[2] = 4;
        gBattleCtx[3] = 4;
        gBattleCtx[1] = 0;
        gBattleCtx[6] = 0;
        gBattleCtx[8] = 0;
        gBattleCtx[7] = 0;
        gBattleCtx[9] = 0;
        gBattleCtx[10] = 0;
        gBattleCtx[11] = 0;
        gBattleCtx[12] = 0;
        gCmModeState = 0x10003;
        gBattleCtx[5]++;
        break;
    }
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        gMenuFrameTimer++;
    }
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    n = D_8008A9AC + 1;
    if (n >= 1000) {
        n = 999;
    }
    Num_SplitDigits(&n, buf);
    for (n = 0; n < 3; n++) {
        if (n == 0 && buf[5] == 0) {
            continue;
        }
        if (n == 1 && buf[6] == 0 && buf[5] == 0) {
            continue;
        }
        Text_DrawGlyph(buf[n + 5] + ROUND_GLYPH, n * GLYPH_W + ROUND_X, 0x28, 3);
    }
    for (n = 0; n < TITLE_LEN; n++) {
        Text_DrawGlyph(D_800A80D0[n], n * GLYPH_W + TITLE_X, 0x28, 3);
    }
    id = 0x50;
    for (p = 0; p < 2; p++) {
        x = p * 0xA0 + 0x10;
        Text_DrawGlyph(PLAYER_GLYPH + p, x, 0x50, 3);
        y = id << 16;
        for (n = 0; n < HEAD_LEN; n++) {
            Text_DrawGlyph(D_800A80B0[n], x + (s16)(n * GLYPH_W + HEAD_X), y >> 16, 3);
        }
    }
    n = 6;
    Sprite_Set(n, 0, 0x280, 0, 0x50000000, gMenuButtons[n][0], gMenuButtons[n][1],
                  gMenuButtons[n][2], gMenuButtons[n][3], gMenuButtons[n][4], gMenuButtons[n][5], 0x3B0,
                  0x1E4);
    func_80035610(&D_80092248[0], &gOt2[D_800972FC], 0);
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0, 0x3A0, 0x1E0);
    func_80035610(&D_80092248[0], &gOt2[D_800972FC], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_80092248[1], &gOt3[D_800972FC], 1);
}
