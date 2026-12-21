#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ s16 unk4[10];
    /* 0x18 */ u8 unk18[0x6A];
} Rec;

typedef struct {
    /* 0x000 */ u8 unk0[0x200];
    /* 0x200 */ s16 unk200[10];
    /* 0x214 */ u8 unk214[0x10C];
    /* 0x320 */ Rec unk320[1];
} Unk84350;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} UnkD128;

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

extern Unk84350 gSave;
extern UnkD128 gDlgTextState;
extern s32 D_8008A774;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gDlgTextDone;

/* US 0x800BC434 */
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

    x0 = arg1;
    playerAt = arg3;
    dragonAt = arg4;
    dragonCol = arg4 & 0xFFFF;
    playerPad = 0;
    dragonPad = 0;
    dragonRec = (arg4 >> 16) & 0xFF;
    if (playerAt != -1) {
        for (j = 0; j < 10; j++) {
            if (gSave.unk200[9 - j] != 0) {
                break;
            }
            playerPad++;
        }
    }
    if (dragonAt != -1) {
        for (j = 0; j < 10; j++) {
            if (gSave.unk320[dragonRec].unk4[9 - j] != 0) {
                break;
            }
            dragonPad++;
        }
    }
    switch (gDlgTextState.unk0) {
    case 0:
        gDlgTextState.unk4 += gDlgTextState.unk8;
        gDlgTextState.unk8 = 0;
        gDlgTextState.unkC = 0x39;
        gDlgTextState.unk10 = 0;
        gDlgTextState.unk1C = 0;
        gDlgTextState.unk0 = 1;
    case 1:
        v = (text + gDlgTextState.unk4)[gDlgTextState.unk8];
        if (v == 0) {
            gDlgTextState.unk10++;
            gDlgTextState.unk8 = gDlgTextState.unk10 * 19;
        } else {
            if ((D_8008A774 & 1) && gPadPaused == 0) {
                gDlgTextState.unk8++;
            }
            if (gDlgTextState.unk8 == playerAt + 9 - playerPad) {
                gDlgTextState.unk8 += playerPad;
            }
            if (gDlgTextState.unk8 == dragonCol + 9 - dragonPad) {
                gDlgTextState.unk8 += dragonPad;
            }
        }
        if (gPadPressed & 0x80) {
            gDlgTextState.unk0 = 2;
        }
        if (gDlgTextState.unk10 >= 3) {
            gDlgTextState.unk0 = 2;
        }
        break;
    case 2:
        gDlgTextState.unk8 = 0x39;
        gDlgTextState.unkC = 0x39;
        if (text[gDlgTextState.unk4 + 0x39] == 0) {
            gDlgTextState.unk0 = 10;
            break;
        }
        gDlgTextState.unk0 = 3;
        gDlgTextState.unk1C = 1;
    case 3:
        if (gPadPressed & 0x80) {
            Snd_PlaySe(3);
            gDlgTextState.unk0 = 0;
        }
        break;
    default:
        gDlgTextDone = 1;
        break;
    }
    x = 0;
    col = x;
    y = 0;
    for (i = gDlgTextState.unk4; i < gDlgTextState.unk4 + gDlgTextState.unk8; i++) {
        j = 0;
        if (playerAt != -1) {
            if (i >= playerAt && playerAt + 9 >= i) {
                for (j = 0; j < 10; j++) {
                    if (playerAt + j == i) {
                        Text_SetGlyphStyle(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        Text_DrawGlyph(gSave.unk200[j], x0 + x, arg2 + y, 3);
                        break;
                    }
                }
                j = 1;
            }
            if (i == playerAt + 9 - playerPad) {
                col += playerPad;
                i += playerPad;
            }
        }
        if (dragonAt != -1) {
            if (i >= dragonCol && dragonCol + 9 >= i) {
                for (j = 0; j < 10; j++) {
                    if (dragonCol + j == i) {
                        Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
                        Text_DrawGlyph(gSave.unk320[dragonRec].unk4[j], x0 + x, arg2 + y, 3);
                        break;
                    }
                }
                j = 1;
            }
            if (i == dragonCol + 9 - dragonPad) {
                col += dragonPad;
                i += dragonPad;
            }
        }
        if (j == 0) {
            v = text[i];
            if (v == 4000) {
                v = 0;
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            Text_DrawGlyph(v, x0 + x, arg2 + y, 3);
        }
        col++;
        x += 8;
        if (col >= 19) {
            x = 0;
            y += 16;
            col = x;
        }
    }
}
