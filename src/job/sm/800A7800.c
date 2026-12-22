#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Snd_PlaySe(s32 arg0);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern s32 D_8010D230[];
extern u8 gDigitRects[][4];
extern s16 gMonthNames[][9];
#ifdef VERSION_JP
/* JP-only: the four glyphs of the date label. */
extern s16 D_800E0318_jp[];
#endif

/* US 0x800A7800 */
void Rest_Run(void) {
    s32 buf[8];
    s32 i;
    s32 j;

    if (D_8008A778.s.unk2 != 0) {
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
#ifdef VERSION_JP
        Box_Set(1, 0x60000000, -0xC, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
#else
        Box_Set(1, 0x60000000, -0x34, -0x6C, 0xC0, 0x18, 0x96, 0x32, 0);
#endif
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        D_8008A778.s.unk2 = 0;
    }
    if (D_8010D230[1] > 0) {
        D_8010D230[1]--;
    }
    if ((gPadPressed & SM_PAD_OK) && D_8010D230[1] == 0) {
        D_8010D230[1] = 12;
        switch (D_8010D230[0]) {
        case 0:
            if (gSave[0].unk228[3] < 19) {
                Snd_PlaySe(0x48);
                Dragon_ApplyGrowth(0, 0, 0, 1, 10, 10, 10);
            } else {
                Snd_PlaySe(4);
            }
            break;
        case 1:
            if (gSave[0].unk228[3] < 16) {
                Snd_PlaySe(0x48);
                Dragon_ApplyGrowth(0, 0, 0, 2, 0, 0, 0);
            } else {
                Snd_PlaySe(4);
            }
            break;
        default:
            Snd_PlaySe(0x48);
            switch (gSave[0].unk228[3]) {
            case 6:
                j = 6;
                break;
            case 9:
                j = 5;
                break;
            case 12:
                j = 4;
                break;
            case 15:
                j = 3;
                break;
            case 18:
                j = 2;
                break;
            case 21:
                j = 1;
                break;
            default:
                j = 0;
                break;
            }
            Dragon_ApplyGrowth(0, 0, 0, j, 0, 0, 0);
            break;
        }
    } else if (gPadRepeat & 0x1000) {
        Snd_PlaySe(0);
        if (--D_8010D230[0] < 0) {
            D_8010D230[0] = 2;
        }
    } else if (gPadRepeat & 0x4000) {
        Snd_PlaySe(0);
        if (++D_8010D230[0] >= 3) {
            D_8010D230[0] = 0;
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    /* JP shows the date as numbers: year, month, and the two fields of
     * gSave, with no leading zero. */
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(D_800E0318_jp[i], i * 32 + 0xB8, 0x10, 3);
    }
    i = gSave[0].unk228[0];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 4; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 - 8;
        gSprites[0].u = gDigitRects[buf[i + 4]][0];
        gSprites[0].v = gDigitRects[buf[i + 4]][2];
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    i = gSave[0].unk228[1];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            gSprites[0].x = i * 8 + 0x28;
            gSprites[0].y = -0x68;
            gSprites[0].u = gDigitRects[buf[i + 6]][0];
            gSprites[0].v = gDigitRects[buf[i + 6]][2];
            GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
        }
    }
    i = gSave[0].unk228[2];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            gSprites[0].x = i * 8 + 0x48;
            gSprites[0].y = -0x68;
            gSprites[0].u = gDigitRects[buf[i + 6]][0];
            gSprites[0].v = gDigitRects[buf[i + 6]][2];
            GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
        }
    }
    i = gSave[0].unk228[3];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            gSprites[0].x = i * 8 + 0x68;
            gSprites[0].y = -0x68;
            gSprites[0].u = gDigitRects[buf[i + 6]][0];
            gSprites[0].v = gDigitRects[buf[i + 6]][2];
            GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
        }
    }
#else
    i = gSave[0].unk228[0];
    Num_SplitDigits(&i, buf);
    for (i = 0; i < 4; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 + 0x38;
        gSprites[0].u = gDigitRects[buf[i + 4]][0];
        gSprites[0].v = gDigitRects[buf[i + 4]][2];
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    i = gSave[0].unk228[1] - 1;
    for (j = 0; j < 9; j++) {
        Text_DrawGlyph(gMonthNames[i][j], 0x70 + j * 8, 0x11, 3);
    }
    i = gSave[0].unk228[2];
    Text_DrawNumber(i, 0xB8, 0x10, 2);
    i = gSave[0].unk228[3];
    Text_DrawNumber(i, 0x100, 0x10, 2);
    for (i = 0; i < 2; i++) {
        gSprites[0].y = -0x68;
        gSprites[0].x = i * 8 + 0x78;
        gSprites[0].u = gDigitRects[0][0];
        gSprites[0].v = gDigitRects[0][2];
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    Text_DrawGlyph(0x5AF, 0xC8, 0xF, 3);
    Text_DrawGlyph(0x5AD, 0x110, 0xF, 3);
#endif
    GsSortBoxFill(&gBoxes[1], &gOt0[D_800972FC], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x48, 0x60, 0x18, 0, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 0 && gSave[0].unk228[3] < 19) {
        gSprites[4].cy = 0x1E5;
    }
    GsSortSprite(&gSprites[4], &gOt0[D_800972FC], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x10, 0x18, 0x60, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 1 && gSave[0].unk228[3] < 16) {
        gSprites[4].cy = 0x1E5;
    }
    GsSortSprite(&gSprites[4], &gOt0[D_800972FC], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x80, 0x68, 0x50, 0x18, 0x10, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 1 && gSave[0].unk228[3] < 16) {
        gSprites[4].cy = 0x1E5;
    }
    GsSortSprite(&gSprites[4], &gOt0[D_800972FC], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x88, 0x60, 0x18, 0x70, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 2) {
        gSprites[4].cy = 0x1E5;
    }
    GsSortSprite(&gSprites[4], &gOt0[D_800972FC], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x40, 0x60, 0x18, 0, 0x38, 0x390, 0x1E7);
    for (i = 0; i < 3; i++) {
        if (i == D_8010D230[0]) {
            gSprites[4].cy = 0x1E5;
        } else {
            gSprites[4].cy = 0x1E6;
        }
        gSprites[4].y = i * 32 - 0x30;
        GsSortSprite(&gSprites[4], &gOt0[D_800972FC], 4);
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[D_800972FC], 1);
    }
    if (gPadPressed & SM_PAD_BACK) {
        Snd_PlaySe(4);
        D_8008A778.w = 0x10002;
    }
}
