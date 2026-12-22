#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0;
    s32 unk4[7];
    s32 unk20;
} D_800A84A8_t;

typedef struct {
    s32 unk0;
    s32 unk4[5];
    s32 unk18;
    s32 unk1C[3];
    s32 unk28;
} D_800A84E8_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Slot;

typedef struct {
    Slot e[3];
    s16 unk18;
} D_80091DB8_t;

typedef struct {
    s32 v[3];
} D_800A8440_t;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

typedef struct {
    u8 unk0[0x6C];
} D_80092248_t;

/* JP tests other button bits, and draws fewer and wider glyphs from a
   shorter row of codes (JP disc). */
#ifdef VERSION_JP
#define CM_BUTTON 0x40
#define CM_ROW 16
#define CM_COLS 15
#define CM_X0 0x80
#define CM_GLYPH_W 12
#else
#define CM_BUTTON 0x10
#define CM_ROW 24
#define CM_COLS 24
#define CM_X0 0x78
#define CM_GLYPH_W 8
#endif

extern s16 D_8008A76E;
extern s32 D_800A8518[];
extern s32 D_800A8484;
extern D_800A84A8_t gTeamPanels;
extern Pair gPanelQuitFlags;
extern D_8008D770_t gCardPort[];
extern Pair D_800A8480;
extern D_800A84E8_t gCardPoll;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 gReturnToTitleMenu;
extern s8 gNowLoading;
extern s32 gMode;
extern s32 gDmModeState;
extern s32 D_8008A9AC;
extern D_80091DB8_t gTeam[];
extern s32 gCmStep;
extern D_800A8440_t gTeamIds[];
extern s32 gPadPaused;
extern s32 gMenuFrameTimer;
extern s16 D_800A8304[][CM_ROW];
extern D_80092248_t D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];

void Card_ResetPoll(void);
void Card_PollBoth(void);
s32 Team_RunSetupPanel(s32 arg0, s32 arg1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009D950 (JOB/CM.X) */
void Team_Setup(void) {
    s32 res[2];
    s32 i;
    s32 j;
    s32 k;

    if (D_8008A76E != 0) {
        for (j = 9; j >= 0; j--) {
            D_800A8518[j] = 0;
        }
        D_800A8484 = 0;
        gTeamPanels.unk0 = 0;
        gTeamPanels.unk20 = 0;
        gPanelQuitFlags.unk0 = 0;
        gPanelQuitFlags.unk4 = 0;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        Card_ResetPoll();
        D_8008A76E = 0;
    }
    if (D_800A8480.unk4 < 6) {
        Card_PollBoth();
    }
    k = 0;
    switch (D_800A8480.unk4) {
    case 0:
        D_800A8480.unk4++;
    case 1:
        if (gCardPoll.unk18 != 0 && gCardPoll.unk28 != 0) {
            D_800A8480.unk4++;
        }
        break;
    case 2:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8480.unk4++;
        goto common;
    case 4:
        D_800A8480.unk4++;
    case 5:
        res[0] = Team_RunSetupPanel(0, k);
        res[1] = Team_RunSetupPanel(1, k);
        if (res[0] == 1 && res[1] == res[0]) {
            D_800A8484 = 100;
        } else {
            if (gPanelQuitFlags.unk0 != 0 && (gPadPressed & CM_BUTTON)) {
                if ((gPanelQuitFlags.unk0 & 1) || ((gPanelQuitFlags.unk0 & 2) && (gPanelQuitFlags.unk4 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8484 = 6;
                }
            }
            if (gPanelQuitFlags.unk4 != 0 && (gPad2Pressed & CM_BUTTON)) {
                if ((gPanelQuitFlags.unk4 & 1) || ((gPanelQuitFlags.unk4 & 2) && (gPanelQuitFlags.unk0 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8484 = 6;
                }
            }
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8480.unk4++;
    case 3:
    case 7:
    common:
        if (D_8008A756 == 0) {
            D_800A8480.unk4++;
        }
        res[0] = Team_RunSetupPanel(0, 1);
        res[1] = Team_RunSetupPanel(1, 1);
        break;
    case 8:
        gReturnToTitleMenu = 1;
        gNowLoading = 1;
        gMode = 0x10002;
        gDmModeState = 0;
        break;
    default:
        res[0] = Team_RunSetupPanel(0, 1);
        res[1] = Team_RunSetupPanel(1, 1);
        D_8008A9AC = 0;
        gTeam[0].e[0].unk2 = 0;
        gTeam[0].e[1].unk2 = 0;
        gTeam[0].e[2].unk2 = 0;
        gTeam[1].e[0].unk2 = 0;
        gTeam[1].e[1].unk2 = 0;
        gTeam[1].e[2].unk2 = 0;
        gCmStep = 0x10002;
        gTeam[0].e[0].unk0 = gTeamIds[0].v[0];
        gTeam[0].e[1].unk0 = gTeamIds[0].v[1];
        gTeam[0].e[2].unk0 = gTeamIds[0].v[2];
        gTeam[1].e[0].unk0 = gTeamIds[1].v[0];
        gTeam[1].e[1].unk0 = gTeamIds[1].v[1];
        gTeam[1].e[2].unk0 = gTeamIds[1].v[2];
        break;
    }
#ifndef VERSION_JP
    /* JP has no test of gPadPaused. */
    if (gPadPaused == 0)
#endif
    {
        gMenuFrameTimer++;
    }
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < CM_COLS; j++) {
            Text_DrawGlyph(D_800A8304[i][j], j * CM_GLYPH_W + CM_X0, i * 16 + 0x18, 3);
        }
    }
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0, 0x3A0, 0x1E0);
    func_80035610(&D_80092248[0], &gOt2[D_800972FC], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_80092248[1], &gOt3[D_800972FC], 1);
}
