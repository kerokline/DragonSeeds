#include "vm.h"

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

void Card_ResetLoadPanel(s32 arg0);
s32 Card_RunLoadPanel(s32 arg0, s32 arg1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009DB30 (JOB/VM.X) */
void Card_LoadBoth(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (gVmStep.s.unk2 != 0) {
        for (j = 9; j >= 0; j--) {
            gDuelResultVars[j] = 0;
        }
        Card_ResetLoadPanel(0);
        Card_ResetLoadPanel(1);
        gCardBothReady[0] = 0;
        gPanelQuitFlags[0] = 0;
        gPanelQuitFlags[1] = 0;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gMenuFrameTimer = 0;
        gVmSubStep.unk4 = 0;
        gVmStep.s.unk2 = 0;
    }
    switch (gVmSubStep.unk4) {
    case 0:
        gVmSubStep.unk4++;
    case 1:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (gCardPanels[0].unk10 != 0 && gCardPanels[1].unk10 != 0) {
            gVmSubStep.unk4++;
        }
        break;
    case 2:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gVmSubStep.unk4++;
        goto common;
    case 4:
        gVmSubStep.unk4++;
    case 5:
        res[0] = Card_RunLoadPanel(0, 0);
        res[1] = Card_RunLoadPanel(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            gVmSubStep.unk4++;
        } else {
            if (gPanelQuitFlags[0] != 0 && (gPadPressed & PAD_BUTTON)) {
                if ((gPanelQuitFlags[0] & 1) || ((gPanelQuitFlags[0] & 2) && (gPanelQuitFlags[1] & 4))) {
                    Snd_PlaySe(4);
                    gVmSubStep.unk4 = 8;
                }
            }
            if (gPanelQuitFlags[1] != 0 && (gPad2Pressed & PAD_BUTTON)) {
                if ((gPanelQuitFlags[1] & 1) || ((gPanelQuitFlags[1] & 2) && (gPanelQuitFlags[0] & 4))) {
                    Snd_PlaySe(4);
                    gVmSubStep.unk4 = 8;
                }
            }
        }
        break;
    case 6:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gVmSubStep.unk4++;
    case 7:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (gFade.unk6 == 0) {
            gVmSubStep.unk4 = 100;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gVmSubStep.unk4++;
    case 3:
    case 9:
    common:
        Card_RunLoadPanel(1, 0);
        Card_RunLoadPanel(1, 1);
        if (gFade.unk6 == 0) {
            gVmSubStep.unk4++;
        }
        break;
    case 10:
        gAttractSkip.returnToTitleMenu = 1;
        gNowLoading = 1;
        gMode.w = 0x10002;
        gDmModeState.w = 0;
        break;
    default:
        gVmStep.w = 0x10002;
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
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0x38, 0x3A0, 0x1E0);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gCardSlotLabel[j], (s16)(i * 0xA0 + LABEL_X) + j * LABEL_GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(i + MARK_GLYPH, i * 0xA0 + MARK_X, 0x50, 3);
    }
    i = 6; /* The index in a variable: a constant gMenuButtons[6] folds the 0x60 into every load. */
    Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[i].x, gMenuButtons[i].y, gMenuButtons[i].w,
                  gMenuButtons[i].h, gMenuButtons[i].u, gMenuButtons[i].v, 0x3B0, 0x1E4);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    if (gCardBothReady[0] == 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(gCardLoadHeadText[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(gCardKeepHeadText[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
}
