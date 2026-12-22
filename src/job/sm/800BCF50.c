#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawGlyphOt2(s16 arg0, s16 arg1, s16 arg2);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
s32 func_800340D0(s32 arg0);
void func_80035360(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_8004A060(char *arg0, char *arg1, s32 arg2);

extern s16 (*D_800DF5B4[])[10];
extern char *D_800DF5C0[];
extern s16 D_800DF9F8[][4];
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s32 gFrameCount;
extern s32 gNameEntryState[4];
extern s32 D_8010D198[2];
extern char D_8010D1A0[];
extern s16 gNameEntryText[];
extern char D_8009D7E8[];
extern Unk24 gSprites[];
extern Unk24 D_80093228;
extern s16 D_800972FC;
extern u8 gOt2[][20];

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
    s32 kx;
    s32 ky;
    s32 c;
    s32 w;

    tbl = D_800DF5B4[gNameEntryState[3]];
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
            /* REFACTOR(weight): two levels give i the references that put it
               in s1 before the kx giv of the panel loop. */
            do { do { i = 0; } while (0); } while (0);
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
                    func_8004A060(&D_8010D1A0[gNameEntryState[2] * 2],
                                  D_800DF5C0[((n = gNameEntryState[1] * 5) + gNameEntryState[3] * 45) * 2 + gNameEntryState[0]], 2);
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
            func_8004A060(&D_8010D1A0[gNameEntryState[2] * 2], D_8009D7E8, 2);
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
        D_8010D198[0] = 0;
        D_8010D198[1] = 0;
        for (i = 0; i < 6; i++) {
            j = i % 2;
            D_8010D198[j] += gNameEntryText[i];
        }
        D_8010D198[0] = (u8)D_8010D198[0];
        D_8010D198[1] = (u8)D_8010D198[1];
    }
    i = (func_800340D0((gFrameCount << 7) & 0xF80) * 2) >> 12;
    if (gNameEntryState[1] < 9) {
        gSprites[0].unk6 = gNameEntryState[1] * 14 + (s16)(arg2 - 0x78);
        gSprites[0].unk4 = gNameEntryState[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        func_80035610(&gSprites[0], gOt2[D_800972FC], 0);
    } else {
        gSprites[0].unk4 = arg1 + (s16)(i - 0x14);
        gSprites[0].unk6 = arg2 + (s16)(gNameEntryState[1] * 14 - 0x78);
        func_80035610(&gSprites[0], gOt2[D_800972FC], 0);
    }
    /* REFACTOR(count): 0x1000 in the local w keeps it in one saved
       register (s7) for the loop, as retail does. */
    for (j = 0, w = 0x1000, ky = 0x7E; j < 4; ky += 14, j++) {
        if (j == gNameEntryState[3]) {
            Text_SetGlyphStyle(0, 0x80, 0x28, 0x28, 0, 0, w, w, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, w, w, 0);
        }
        /* kx as a giv of i, not a counter of its own: loop.c then sets
           its start after the hoisted arg2 + ky, as retail does. */
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800DF9F8[j][i], arg1 + (kx = i * 14 + 0x54), arg2 + ky, 0x20000);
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
    for (i = 0; i < 6; i++) {
        Text_DrawGlyphOt2(gNameEntryText[i], arg3 + i * 14, arg4);
    }
    for (i = 0; i < 6; i++) {
        if (gNameEntryState[2] == i) {
            gSprites[3].unk4 = arg3 + (s16)(i * 14 - 0xA0);
            gSprites[3].unk6 = arg4 - 0x76;
            func_80035610(&gSprites[3], gOt2[D_800972FC], 0);
        } else {
            gSprites[2].unk4 = arg3 + (s16)(i * 14 - 0xA0);
            gSprites[2].unk6 = arg4 - 0x76;
            func_80035610(&gSprites[2], gOt2[D_800972FC], 0);
        }
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0xB0, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Box_Set(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0xB8, 0x96, 0x32, 0);
    func_80035360(&D_80093228, gOt2[D_800972FC], 0);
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

    tbl = D_800DF5B4[gNameEntryState[3]];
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
                    func_8004A060(&D_8010D1A0[gNameEntryState[2] * 2],
                                  D_800DF5C0[((n = gNameEntryState[3] * 45), gNameEntryState[1] * 5 + n) * 2 + gNameEntryState[0]], 2);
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
            func_8004A060(&D_8010D1A0[gNameEntryState[2] * 2], D_8009D7E8, 2);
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
        D_8010D198[0] = 0;
        D_8010D198[1] = 0;
        for (i = 0; i < 10; i++) {
            j = i % 2;
            D_8010D198[j] += gNameEntryText[i];
        }
        D_8010D198[0] = (u8)D_8010D198[0];
        D_8010D198[1] = (u8)D_8010D198[1];
    }
    i = (func_800340D0((gFrameCount << 7) & 0xF80) * 2) >> 12;
    if (gNameEntryState[1] < 9) {
        gSprites[0].unk6 = gNameEntryState[1] * 14 + (s16)(arg2 - 0x78);
        gSprites[0].unk4 = gNameEntryState[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        func_80035610(&gSprites[0], gOt2[D_800972FC], 0);
    } else {
        gSprites[0].unk4 = arg1 + (s16)(i - 0x14);
        gSprites[0].unk6 = arg2 + (s16)(gNameEntryState[1] * 14 - 0x70);
        func_80035610(&gSprites[0], gOt2[D_800972FC], 0);
    }
    for (j = 0; j < 1; j++) {
        /* j * 14 as two terms: a plain `* 14` makes a j * 8 giv, which
           loop.c joins with the table index and reduces. */
        ky = j * 16 - j * 2 + 0x86;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0, kx = 0x64; i < 3; i++, kx += 14) {
            Text_DrawGlyph(D_800DF9F8[j][i], arg1 + kx, arg2 + ky, 0x20000);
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
    for (i = 0; i < 10; i++) {
        Text_DrawGlyphOt2(gNameEntryText[i], arg3 + i * 8, arg4);
    }
    for (i = 0; i < 10; i++) {
        if (gNameEntryState[2] == i) {
            gSprites[3].unk4 = arg3 + (s16)(i * 8 - 0xA0) + 1;
            gSprites[3].unk6 = arg4 - 0x76;
            func_80035610(&gSprites[3], gOt2[D_800972FC], 0);
        } else {
            gSprites[2].unk4 = arg3 + (s16)(i * 8 - 0xA0) + 1;
            gSprites[2].unk6 = arg4 - 0x76;
            func_80035610(&gSprites[2], gOt2[D_800972FC], 0);
        }
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0x90, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], gOt2[D_800972FC], 0);
    Box_Set(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0x98, 0x96, 0x32, 0);
    func_80035360(&D_80093228, gOt2[D_800972FC], 0);
    return ret;
}
#endif
