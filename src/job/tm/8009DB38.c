#include "common.h"

/* JP (JP disc) draws other text: rows of 15 glyphs 12 pixels wide, and
   labels with glyphs 16 pixels wide and other positions and glyph codes.
   JP tests pad bit 0x40 where US tests 0x10. */
#ifdef VERSION_JP
#define ROW_LEN 15
#define ROW_GLYPH_W 12
#define LABEL_X 0x28
#define LABEL_GLYPH_W 16
#define MARK_GLYPH 0x22
#define MARK_X 0x68
#define PAD_BUTTON 0x40
#else
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#define LABEL_X 0x38
#define LABEL_GLYPH_W 8
#define MARK_GLYPH 0x5B7
#define MARK_X 0x60
#define PAD_BUTTON 0x10
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A77C_t;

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
    s32 unk0[4];
    s32 unk10;
    s32 unk14[7];
    s32 unk30;
} D_800A8B98_t;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A77C_t gTmStep;
extern s32 gCardBothReady;
extern Pair gPanelQuitFlags;
extern D_8008D770_t gCardPort[];
extern s32 gMenuFrameTimer;
extern Pair D_800A8B10;
extern D_800A8B98_t gCardPanels;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 gReturnToTitleMenu;
extern s8 gNowLoading;
extern s32 gMode;
extern s32 gDmModeState;
extern s32 gPadPaused;
extern u8 D_80092248[];
extern u8 D_800922B4[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];
extern s16 D_800A8428[];
extern s16 D_800A8308[][ROW_LEN];
extern s16 D_800A8398[][ROW_LEN];

void Card_ResetLoadPanel(s32 arg0);
s32 Card_RunLoadPanel(s32 arg0, s32 arg1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009DB38 (JOB/TM.X) */
void Card_LoadBoth(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (gTmStep.unk2 != 0) {
        Card_ResetLoadPanel(0);
        Card_ResetLoadPanel(1);
        gCardBothReady = 0;
        gPanelQuitFlags.unk0 = 0;
        gPanelQuitFlags.unk4 = 0;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gMenuFrameTimer = 0;
        D_800A8B10.unk4 = 0;
        gTmStep.unk2 = 0;
    }
    switch (D_800A8B10.unk4) {
    case 0:
        D_800A8B10.unk4++;
    case 1:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (gCardPanels.unk10 != 0 && gCardPanels.unk30 != 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 2:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
        goto common;
    case 4:
        D_800A8B10.unk4++;
    case 5:
        res[0] = Card_RunLoadPanel(0, 0);
        res[1] = Card_RunLoadPanel(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            D_800A8B10.unk4++;
        } else {
            if (gPanelQuitFlags.unk0 != 0 && (gPadPressed & PAD_BUTTON)) {
                if ((gPanelQuitFlags.unk0 & 1) || ((gPanelQuitFlags.unk0 & 2) && (gPanelQuitFlags.unk4 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8B10.unk4 = 8;
                }
            }
            if (gPanelQuitFlags.unk4 != 0 && (gPad2Pressed & PAD_BUTTON)) {
                if ((gPanelQuitFlags.unk4 & 1) || ((gPanelQuitFlags.unk4 & 2) && (gPanelQuitFlags.unk0 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8B10.unk4 = 8;
                }
            }
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 7:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (D_8008A756 == 0) {
            D_800A8B10.unk4 = 100;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        D_800A8B10.unk4++;
    case 3:
    case 9:
    common:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 10:
        gReturnToTitleMenu = 1;
        gNowLoading = 1;
        gMode = 0x10002;
        gDmModeState = 0;
        break;
    default:
        *(s32 *)&gTmStep = 0x10002;
        break;
    }
#ifdef VERSION_JP
    gMenuFrameTimer++;
#else
    if (gPadPaused == 0) {
        gMenuFrameTimer++;
    }
#endif
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    Menu_DrawFrame(1, 0x20, 0x28, 0);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, 0x50, 0x18, 0x50, 0x30, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800A8428[j], (s16)(i * 0xA0 + LABEL_X) + j * LABEL_GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(i + MARK_GLYPH, i * 0xA0 + MARK_X, 0x50, 3);
    }
    if (gCardBothReady == 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(D_800A8308[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(D_800A8398[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_800922B4, &gOt3[D_800972FC], 1);
}
