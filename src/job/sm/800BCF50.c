#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawGlyphOt2(s16 arg0, PS1_PARAM(s16, s32) arg1, PS1_PARAM(s16, s32) arg2);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
s32 rsin(s32 arg0);
void GsSortBoxFill(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void strncpy(char *arg0, const char *arg1, s32 arg2);

/* US 0x800BCF50 */
#ifdef VERSION_JP
/* An older JP screen: names of 6 characters, rows 9-11 pick the table and
 * row 12 is the end row. */
s32 NameEntry_Update(s32 arg0, s32 x, s32 y, s32 x2, s32 y2) {
    s32 ret = 0;
    s32 arg1 = x;
    s32 arg2 = y;
    s32 arg3 = x2;
    s32 arg4 = y2;
    s16 (*tbl)[10];
    s32 i;
    s32 j;
    s32 n;
    s32 c;

    tbl = gNameGridPages[gNameEntryState[3]];
    if (arg0 != 0) {
        if ((gPadRepeat & 0x8000) && gNameEntryState[1] < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (--gNameEntryState[0] < 0) {
                    gNameEntryState[0] = 9;
                }
                if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                    break;
                }
            }
        }
        if ((gPadRepeat & 0x2000) && gNameEntryState[1] < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (++gNameEntryState[0] >= 10) {
                    gNameEntryState[0] = 0;
                }
                if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                    break;
                }
            }
        }
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (gNameEntryState[0] < 6) {
                for (i = 0; i < 9; i++) {
                    if (--gNameEntryState[1] < 0) {
                        gNameEntryState[1] = 8;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (i = 0; i < 13; i++) {
                    if (--gNameEntryState[1] < 0) {
                        gNameEntryState[1] = 12;
                    }
                    if (gNameEntryState[1] >= 10) {
                        break;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            }
        }
        if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (gNameEntryState[0] < 6) {
                for (i = 0; i < 13; i++) {
                    if (++gNameEntryState[1] >= 9) {
                        gNameEntryState[1] = 0;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (i = 0; i < 9; i++) {
                    if (++gNameEntryState[1] >= 13) {
                        gNameEntryState[1] = 0;
                    }
                    if (gNameEntryState[1] >= 9) {
                        break;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            }
        }
        switch (gNameEntryState[1]) {
        default:
                c = tbl[gNameEntryState[1]][gNameEntryState[0]];
                if (c == 0x4D5 || c == 0x4D6) {
                    if (gPadPressed & SM_PAD_OK) {
                        if (c == 0x4D6 && gNameEntryState[2] < 6) {
                            Snd_PlaySe(0);
                            if (++gNameEntryState[2] >= 6) {
                                gNameEntryState[0] = 6;
                                gNameEntryState[1] = 12;
                            }
                        }
                        if (gPadPressed & SM_PAD_OK) {
                            if (c == 0x4D5 && gNameEntryState[2] > 0) {
                                Snd_PlaySe(0);
                                gNameEntryState[2]--;
                            }
                        }
                    }
                } else if ((gPadPressed & SM_PAD_OK) && gNameEntryState[2] < 6) {
                    Snd_PlaySe(0);
                    gNameEntryText[gNameEntryState[2]] = tbl[gNameEntryState[1]][gNameEntryState[0]];
                    strncpy((char *)&gNameEntryString.s[gNameEntryState[2] * 2],
                                  gNameCellChars[((n = gNameEntryState[1] * 5) + gNameEntryState[3] * 45) * 2 + gNameEntryState[0]], 2);
                    if (++gNameEntryState[2] >= 6) {
                        gNameEntryState[0] = 6;
                        gNameEntryState[1] = 12;
                    }
                }
            break;
        case 9:
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(0);
                gNameEntryState[3] = 0;
            }
            break;
        case 10:
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(0);
                gNameEntryState[3] = 1;
            }
            break;
        case 11:
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(0);
                gNameEntryState[3] = 2;
            }
            break;
        case 12:
                j = 0;
                if (gPadPressed & (SM_PAD_OK | 0x800)) {
                    for (i = 0; i < 6; i++) {
                        if (gNameEntryText[i] != 0) {
                            j++;
                        }
                    }
                    if (j == 0) {
                        Snd_PlaySe(4);
                    } else {
                        Snd_PlaySe(1);
                        ret = 1;
                    }
                }
            break;
        }
        if ((gPadPressed & SM_PAD_BACK) && gNameEntryState[2] > 0) {
            Snd_PlaySe(4);
            gNameEntryText[--gNameEntryState[2]] = 0;
            strncpy((char *)&gNameEntryString.s[gNameEntryState[2] * 2], gNameCharsBlank[0], 2);
        }
        if ((gPadPressed & 0xA) && gNameEntryState[2] < 6) {
            Snd_PlaySe(0);
            if (++gNameEntryState[2] >= 6) {
                gNameEntryState[0] = 6;
                gNameEntryState[1] = 12;
            }
        }
        if ((gPadPressed & 5) && gNameEntryState[2] > 0) {
            Snd_PlaySe(0);
            gNameEntryState[2]--;
        }
        if (gPadPressed & 0x800) {
            if (gNameEntryState[0] != 6 && gNameEntryState[1] != 12) {
                Snd_PlaySe(0);
            }
            gNameEntryState[0] = 6;
            gNameEntryState[1] = 12;
        }
        gNameEntrySums[0] = 0;
        gNameEntrySums[1] = 0;
        for (i = 0; i < 6; i++) {
            j = i % 2;
            gNameEntrySums[j] += gNameEntryText[i];
        }
        gNameEntrySums[0] = (u8)gNameEntrySums[0];
        gNameEntrySums[1] = (u8)gNameEntrySums[1];
    }
    i = (rsin((gFrameCount << 7) & 0xF80) * 2) >> 12;
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(9, arg1, 0);
    if (gNameEntryState[1] < 9) {
        gSprites[0].y = gNameEntryState[1] * 14 + (s16)(arg2 - 0x78);
        gSprites[0].x = gNameEntryState[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        GsSortSprite(&gSprites[0], &gOt2[gActiveBuffer], 0);
    } else {
        gSprites[0].x = arg1 + (s16)(i - 0x14);
        gSprites[0].y = arg2 + (s16)(gNameEntryState[1] * 14 - 0x78);
        GsSortSprite(&gSprites[0], &gOt2[gActiveBuffer], 0);
    }
    for (j = 0; j < 4; j++) {
        if (j == gNameEntryState[3]) {
            Text_SetGlyphStyle(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(gNamePageLabels[j][i], arg1 + 0x54 + i * 14, arg2 + 0x7E + j * 14, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == gNameEntryState[1] && i == gNameEntryState[0]) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            Text_DrawGlyph(tbl[j][i], arg1 + i * 14 + 7, arg2 + j * 14 + 7, 0x20000);
        }
    }
    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_SLIDE(10, arg3, 0);
    for (i = 0; i < 6; i++) {
        Text_DrawGlyphOt2(gNameEntryText[i], PS1_ARG(s16, arg3 + i * 14), PS1_ARG(s16, arg4));
    }
    for (i = 0; i < 6; i++) {
        if (gNameEntryState[2] == i) {
            gSprites[3].x = arg3 + (s16)(i * 14 - 0xA0);
            gSprites[3].y = arg4 - 0x76;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
        } else {
            gSprites[2].x = arg3 + (s16)(i * 14 - 0xA0);
            gSprites[2].y = arg4 - 0x76;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
        }
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(9, arg1, 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = arg1 + (s16)(i * 14 - 0xA0);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = arg1 + (s16)(i * 14 - 0xA0);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].y = arg2 + (s16)(i * 16 - 0x78);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].y = arg2 + (s16)(i * 16 - 0x78);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0xB0, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Box_Set(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0xB8, 0x96, 0x32, 0);
    GsSortBoxFill((Unk24 *)&gBoxes[3], &gOt2[gActiveBuffer], 0);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
    return ret;
}
#else
s32 NameEntry_Update(s32 arg0, s32 x, s32 y, s32 x2, s32 y2) {
    s32 ret = 0;
    s32 arg1 = x;
    s32 arg2 = y;
    s32 arg3 = x2;
    s32 arg4 = y2;
    s16 (*tbl)[10];
    s32 i;
    s32 j;
    s32 n;
    s32 kx;
    s32 ky;
    s32 c;

    tbl = gNameGridPages[gNameEntryState[3]];
    if (arg0 != 0) {
        if ((gPadRepeat & 0x8000) && gNameEntryState[1] < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (--gNameEntryState[0] < 0) {
                    gNameEntryState[0] = 9;
                }
                if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                    break;
                }
            }
        }
        if ((gPadRepeat & 0x2000) && gNameEntryState[1] < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (++gNameEntryState[0] >= 10) {
                    gNameEntryState[0] = 0;
                }
                if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                    break;
                }
            }
        }
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryState[0] < 6) {
                for (; i < 9; i++) {
                    if (--gNameEntryState[1] < 0) {
                        gNameEntryState[1] = 8;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--gNameEntryState[1] < 0) {
                        gNameEntryState[1] = 9;
                    }
                    if (gNameEntryState[1] >= 10) {
                        break;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            }
        }
        if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryState[0] < 6) {
                for (; i < 13; i++) {
                    if (++gNameEntryState[1] >= 9) {
                        gNameEntryState[1] = 0;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++gNameEntryState[1] >= 10) {
                        gNameEntryState[1] = 0;
                    }
                    if (gNameEntryState[1] >= 9) {
                        break;
                    }
                    if (tbl[gNameEntryState[1]][gNameEntryState[0]] != 0) {
                        break;
                    }
                }
            }
        }
        switch (gNameEntryState[1]) {
        default:
                c = tbl[gNameEntryState[1]][gNameEntryState[0]];
                if (c == 0x4D5 || c == 0x4D6) {
                    if (gPadPressed & 0x40) {
                        if (c == 0x4D6 && gNameEntryState[2] < 10) {
                            Snd_PlaySe(0);
                            if (++gNameEntryState[2] >= 10) {
                                gNameEntryState[0] = 6;
                                gNameEntryState[1] = 9;
                            }
                        }
                        if (gPadPressed & 0x40) {
                            if (c == 0x4D5 && gNameEntryState[2] > 0) {
                                Snd_PlaySe(0);
                                gNameEntryState[2]--;
                            }
                        }
                    }
                } else if ((gPadPressed & 0x40) && gNameEntryState[2] < 10) {
                    Snd_PlaySe(0);
                    gNameEntryText[gNameEntryState[2]] = tbl[gNameEntryState[1]][gNameEntryState[0]];
                    strncpy((char *)&gNameEntryString.s[gNameEntryState[2] * 2],
                                  gNameCellChars[((n = gNameEntryState[3] * 45), gNameEntryState[1] * 5 + n) * 2 + gNameEntryState[0]], 2);
                    if (++gNameEntryState[2] >= 10) {
                        gNameEntryState[0] = 6;
                        gNameEntryState[1] = 9;
                    }
                }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
                j = 0;
                if (gPadPressed & 0x840) {
                    for (i = 0; i < 10; i++) {
                        if (gNameEntryText[i] != 0) {
                            j++;
                        }
                    }
                    if (j == 0) {
                        Snd_PlaySe(4);
                    } else {
                        Snd_PlaySe(1);
                        ret = 1;
                    }
                }
            break;
        }
        if ((gPadPressed & 0x10) && gNameEntryState[2] > 0) {
            Snd_PlaySe(4);
            gNameEntryText[--gNameEntryState[2]] = 0;
            strncpy((char *)&gNameEntryString.s[gNameEntryState[2] * 2], gNameCharsBlank[0], 2);
        }
        if ((gPadPressed & 0xA) && gNameEntryState[2] < 10) {
            Snd_PlaySe(0);
            if (++gNameEntryState[2] >= 10) {
                gNameEntryState[0] = 6;
                gNameEntryState[1] = 9;
            }
        }
        if ((gPadPressed & 5) && gNameEntryState[2] > 0) {
            Snd_PlaySe(0);
            gNameEntryState[2]--;
        }
        if (gPadPressed & 0x800) {
            if (gNameEntryState[0] != 6 && gNameEntryState[1] != 9) {
                Snd_PlaySe(0);
            }
            gNameEntryState[0] = 6;
            gNameEntryState[1] = 9;
        }
        gNameEntrySums[0] = 0;
        gNameEntrySums[1] = 0;
        for (i = 0; i < 10; i++) {
            j = i % 2;
            gNameEntrySums[j] += gNameEntryText[i];
        }
        gNameEntrySums[0] = (u8)gNameEntrySums[0];
        gNameEntrySums[1] = (u8)gNameEntrySums[1];
    }
    i = (rsin((gFrameCount << 7) & 0xF80) * 2) >> 12;
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(9, arg1, 0);
    if (gNameEntryState[1] < 9) {
        gSprites[0].y = gNameEntryState[1] * 14 + (s16)(arg2 - 0x78);
        gSprites[0].x = gNameEntryState[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        GsSortSprite(&gSprites[0], &gOt2[gActiveBuffer], 0);
    } else {
        gSprites[0].x = arg1 + (s16)(i - 0x14);
        gSprites[0].y = arg2 + (s16)(gNameEntryState[1] * 14 - 0x70);
        GsSortSprite(&gSprites[0], &gOt2[gActiveBuffer], 0);
    }
    for (j = 0; j < 1; j++) {
        /* j * 14 as two terms: a plain `* 14` makes a j * 8 giv, which
           loop.c joins with the table index and reduces. */
        ky = j * 16 - j * 2 + 0x86;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0, kx = 0x64; i < 3; i++, kx += 14) {
            Text_DrawGlyph(gNamePageLabels[j][i], arg1 + kx, arg2 + ky, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == gNameEntryState[1] && i == gNameEntryState[0]) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            Text_DrawGlyph(tbl[j][i], arg1 + i * 14 + 7, arg2 + j * 14 + 7, 0x20000);
        }
    }
    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_SLIDE(10, arg3, 0);
    for (i = 0; i < 10; i++) {
        Text_DrawGlyphOt2(gNameEntryText[i], PS1_ARG(s16, arg3 + i * 8), PS1_ARG(s16, arg4));
    }
    for (i = 0; i < 10; i++) {
        if (gNameEntryState[2] == i) {
            gSprites[3].x = arg3 + (s16)(i * 8 - 0xA0) + 1;
            gSprites[3].y = arg4 - 0x76;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
        } else {
            gSprites[2].x = arg3 + (s16)(i * 8 - 0xA0) + 1;
            gSprites[2].y = arg4 - 0x76;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
        }
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(9, arg1, 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = arg1 + (s16)(i * 14 - 0xA0);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = arg1 + (s16)(i * 14 - 0xA0);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].y = arg2 + (s16)(i * 16 - 0x78);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].y = arg2 + (s16)(i * 16 - 0x78);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0x90, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
    Box_Set(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0x98, 0x96, 0x32, 0);
    GsSortBoxFill((Unk24 *)&gBoxes[3], &gOt2[gActiveBuffer], 0);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
    return ret;
}
#endif
