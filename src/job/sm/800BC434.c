#include "sm.h"

/* JP names have 6 glyphs (US 10), and a text row has 13 glyphs of 12 pixels
 * (US 19 of 8). JP has no pause test. */
#ifdef VERSION_JP
#define DT_NAME 6
#define DT_COLS 13
#define DT_REC_REST 0x62
#define DT_HEAD_REST 0x104
#define DT_STEP 12
#define DT_BLANK 10000
#define DT_UNPAUSED 1
#else
#define DT_NAME 10
#define DT_COLS 19
#define DT_REC_REST 0x6A
#define DT_HEAD_REST 0x10C
#define DT_STEP 8
#define DT_BLANK 4000
#define DT_UNPAUSED (gPadPaused == 0)
#endif

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

/* US 0x800BC434, JP 0x800BA0D4 */
void Dlg_DrawText(s16 *text, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 x0;
    s32 playerAt;
    s32 dragonAt;
    s32 dragonCol;
    s32 dragonRec;
    s32 playerPad;
    s32 dragonPad;
    s32 i;
    s32 j;
    s32 col;
    s32 x;
    s32 y;
    s32 v;
    s32 drawn;

    x0 = arg1;
    playerAt = arg3;
    dragonAt = arg4;
    dragonCol = arg4 & 0xFFFF;
    playerPad = 0;
    dragonPad = 0;
    dragonRec = (arg4 >> 16) & 0xFF;
    if (playerAt != -1) {
        for (j = 0; j < DT_NAME; j++) {
            if (gSave[0].unk200[DT_NAME - 1 - j] != 0) {
                break;
            }
            playerPad++;
        }
    }
    if (dragonAt != -1) {
        for (j = 0; j < DT_NAME; j++) {
            if (gSave[0].unk320[dragonRec].name[DT_NAME - 1 - j] != 0) {
                break;
            }
            dragonPad++;
        }
    }
    switch (gDlgTextState.unk0) {
    case 0:
        gDlgTextState.unk4 += gDlgTextState.unk8;
        gDlgTextState.unk8 = 0;
        gDlgTextState.unkC = DT_COLS * 3;
        gDlgTextState.unk10 = 0;
        gDlgTextHasMore = 0;
        gDlgTextState.unk0 = 1;
    case 1:
        v = (text + gDlgTextState.unk4)[gDlgTextState.unk8];
        if (v == 0) {
            gDlgTextState.unk10++;
            gDlgTextState.unk8 = gDlgTextState.unk10 * DT_COLS;
        } else {
            if ((gFrameCount & 1) && DT_UNPAUSED) {
                gDlgTextState.unk8++;
            }
            if (gDlgTextState.unk8 == playerAt + DT_NAME - 1 - playerPad) {
                gDlgTextState.unk8 += playerPad;
            }
            if (gDlgTextState.unk8 == dragonCol + DT_NAME - 1 - dragonPad) {
                gDlgTextState.unk8 += dragonPad;
            }
        }
        if (gPadPressed & SM_PAD_CLOSE) {
            gDlgTextState.unk0 = 2;
        }
        if (gDlgTextState.unk10 >= 3) {
            gDlgTextState.unk0 = 2;
        }
        break;
    case 2:
        gDlgTextState.unk8 = DT_COLS * 3;
        gDlgTextState.unkC = DT_COLS * 3;
        if (DLG_NEXT_PAGE(text, gDlgTextState.unk4 + DT_COLS * 3) == 0) {
            gDlgTextState.unk0 = 10;
            break;
        }
        gDlgTextState.unk0 = 3;
        gDlgTextHasMore = 1;
    case 3:
        if (gPadPressed & SM_PAD_CLOSE) {
            Snd_PlaySe(3);
            gDlgTextState.unk0 = 0;
        }
        break;
    default:
        gDlgTextDone = 1;
        break;
    }
    WIDE_TEXT(text + gDlgTextState.unk4, playerAt - gDlgTextState.unk4, playerAt != -1 ? gSave[0].unk200 : 0,
              dragonCol - gDlgTextState.unk4, dragonAt != -1 ? gSave[0].unk320[dragonRec].name : 0);
    WIDE_ANCHOR(WIDE_LEFT);
    x = 0;
    col = x;
    y = 0;
    for (i = gDlgTextState.unk4; i < gDlgTextState.unk4 + gDlgTextState.unk8; i++) {
        drawn = 0;
        if (playerAt != -1) {
            if (i >= playerAt && playerAt + DT_NAME - 1 >= i) {
                for (j = 0; j < DT_NAME; j++) {
                    if (playerAt + j == i) {
                        Text_SetGlyphStyle(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        Text_DrawGlyph(gSave[0].unk200[j], x0 + WIDE_TEXT_X(i - gDlgTextState.unk4, x),
                                       arg2 + WIDE_TEXT_Y(i - gDlgTextState.unk4, y), 3);
                        break;
                    }
                }
                drawn = 1;
            }
            if (i == playerAt + DT_NAME - 1 - playerPad) {
                col += playerPad;
                i += playerPad;
            }
        }
        if (dragonAt != -1) {
            if (i >= dragonCol && dragonCol + DT_NAME - 1 >= i) {
                for (j = 0; j < DT_NAME; j++) {
                    if (dragonCol + j == i) {
                        Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        Text_DrawGlyph(gSave[0].unk320[dragonRec].name[j], x0 + WIDE_TEXT_X(i - gDlgTextState.unk4, x),
                                       arg2 + WIDE_TEXT_Y(i - gDlgTextState.unk4, y), 3);
                        break;
                    }
                }
                drawn = 1;
            }
            if (i == dragonCol + DT_NAME - 1 - dragonPad) {
                col += dragonPad;
                i += dragonPad;
            }
        }
        if (drawn == 0) {
            v = text[i];
            if (v == DT_BLANK) {
                v = 0;
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            Text_DrawGlyph(v, x0 + WIDE_TEXT_X(i - gDlgTextState.unk4, x),
                           arg2 + WIDE_TEXT_Y(i - gDlgTextState.unk4, y), 3);
        }
        col++;
        x += DT_STEP;
        if (col >= DT_COLS) {
            x = 0;
            y += 16;
            col = x;
        }
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
