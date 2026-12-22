#include "common.h"

typedef struct {
    s32 col;
    s32 row;
    s32 len;
    s32 page;
} Cursor;

typedef struct {
    u8 pad0[0x4];
    s16 x;
    s16 y;
    u8 pad8[0x24 - 0x8];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

#ifdef VERSION_JP
/* One table pointer for each JP kana page. */
extern s16 (*D_800AAF58[])[10];
#else
extern s16 (*D_800AAF58)[10];
#endif
extern Cursor gNameEntryCursor;
extern s32 gPlayerNameSums[];
extern u8 gPlayerNameString[];
extern s16 gPlayerNameCodes[];
extern s32 D_800AAF64[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gFrameCount;
extern u8 D_8009D7E8[];
extern Sprite gSprites[];
extern s16 D_800972FC;
extern S20 gOt2[];
extern s16 D_800AB39C[][4];
extern Sprite D_80093228;

void Snd_PlaySe(s32);
void func_8004A060(void *, void *, s32);
s32 func_800340D0(s32);
void func_80035610(Sprite *, S20 *, s32);
void func_80035360(Sprite *, S20 *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawGlyphOt2(s16, s16, s16);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* US 0x800A5D00 (JOB/DM.X) */
#ifdef VERSION_JP
/* JP 0x800A3FD0: the JP name entry has kana pages. Rows 9 to 11 select a
   page, row 12 is the end, and a name is 6 characters at most. */
s32 NameEntry_Run(s32 active, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;
    s32 x;
    s32 y;
    s32 bx;
    s32 by;
    s16 (*tbl)[10];
    s32 i;
    s32 j;
    s32 w;

    x = arg1;
    y = arg2;
    bx = arg3;
    by = arg4;
    tbl = D_800AAF58[gNameEntryCursor.page];
    ret = 0;
    if (active != 0) {
        if ((gPadRepeat & 0x8000) && gNameEntryCursor.row < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (--gNameEntryCursor.col < 0) {
                    gNameEntryCursor.col = 9;
                }
                if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                    break;
                }
            }
        }
        if ((gPadRepeat & 0x2000) && gNameEntryCursor.row < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (++gNameEntryCursor.col >= 10) {
                    gNameEntryCursor.col = 0;
                }
                if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                    break;
                }
            }
        }
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryCursor.col < 6) {
                for (; i < 9; i++) {
                    if (--gNameEntryCursor.row < 0) {
                        gNameEntryCursor.row = 8;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--gNameEntryCursor.row < 0) {
                        gNameEntryCursor.row = 12;
                    }
                    if (gNameEntryCursor.row >= 10) {
                        break;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryCursor.col < 6) {
                for (; i < 13; i++) {
                    if (++gNameEntryCursor.row >= 9) {
                        gNameEntryCursor.row = 0;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++gNameEntryCursor.row >= 13) {
                        gNameEntryCursor.row = 0;
                    }
                    if (gNameEntryCursor.row >= 9) {
                        break;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            }
        }
        switch (gNameEntryCursor.row) {
        default:
            /* REFACTOR(weight): three empty loops raise the use count of i, so
               that i gets s1 as on JP. */
            do {
                do {
                    do {
                        i = tbl[gNameEntryCursor.row][gNameEntryCursor.col];
                    } while (0);
                } while (0);
            } while (0);
            if (i == 0x4D5 || i == 0x4D6) {
                if ((gPadPressed & 0x20) && i == 0x4D6 && gNameEntryCursor.len < 6) {
                    Snd_PlaySe(0);
                    if (++gNameEntryCursor.len >= 6) {
                        gNameEntryCursor.col = 6;
                        gNameEntryCursor.row = 12;
                    }
                }
                if ((gPadPressed & 0x20) && i == 0x4D5 && gNameEntryCursor.len > 0) {
                    Snd_PlaySe(0);
                    gNameEntryCursor.len--;
                }
            } else if ((gPadPressed & 0x20) && gNameEntryCursor.len < 6) {
                Snd_PlaySe(0);
                gPlayerNameCodes[gNameEntryCursor.len] = tbl[gNameEntryCursor.row][gNameEntryCursor.col];
                func_8004A060(&gPlayerNameString[gNameEntryCursor.len * 2], (void *)D_800AAF64[gNameEntryCursor.page * 90 + gNameEntryCursor.row * 10 + gNameEntryCursor.col], 2);
                if (++gNameEntryCursor.len >= 6) {
                    gNameEntryCursor.col = 6;
                    gNameEntryCursor.row = 12;
                }
            }
            break;
        case 9:
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0);
                gNameEntryCursor.page = 0;
            }
            break;
        case 10:
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0);
                gNameEntryCursor.page = 1;
            }
            break;
        case 11:
            if (gPadPressed & 0x20) {
                Snd_PlaySe(0);
                gNameEntryCursor.page = 2;
            }
            break;
        case 12:
            if (gPadPressed & 0x820) {
                j = 0;
                for (i = 0; i < 6; i++) {
                    if (gPlayerNameCodes[i] != 0) {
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
        if ((gPadPressed & 0x40) && gNameEntryCursor.len > 0) {
            Snd_PlaySe(4);
            gPlayerNameCodes[--gNameEntryCursor.len] = 0;
            func_8004A060(&gPlayerNameString[gNameEntryCursor.len * 2], D_8009D7E8, 2);
        }
        if ((gPadPressed & 0xA) && gNameEntryCursor.len < 6) {
            Snd_PlaySe(0);
            if (++gNameEntryCursor.len >= 6) {
                gNameEntryCursor.col = 6;
                gNameEntryCursor.row = 12;
            }
        }
        if ((gPadPressed & 0x5) && gNameEntryCursor.len > 0) {
            Snd_PlaySe(0);
            gNameEntryCursor.len--;
        }
        if (gPadPressed & 0x800) {
            if (gNameEntryCursor.col != 6 && gNameEntryCursor.row != 12) {
                Snd_PlaySe(0);
            }
            gNameEntryCursor.col = 6;
            gNameEntryCursor.row = 12;
        }
        gPlayerNameSums[0] = 0;
        gPlayerNameSums[1] = 0;
        for (i = 0; i < 6; i++) {
            j = i % 2;
            gPlayerNameSums[j] += gPlayerNameCodes[i];
        }
        gPlayerNameSums[0] &= 0xFF;
        gPlayerNameSums[1] &= 0xFF;
    }
    /* REFACTOR(weight): two empty loops raise the use count of i.
       REFACTOR(count): the split statement adds a use of i. */
    do {
        do {
            i = func_800340D0((gFrameCount << 7) & 0xF80);
        } while (0);
    } while (0);
    i = (i * 2) >> 12;
    if (gNameEntryCursor.row < 9) {
        gSprites[0].y = gNameEntryCursor.row * 14 + (s16)(y - 0x78);
        gSprites[0].x = gNameEntryCursor.col * 14 + (s16)(x - 0xA0) + (s16)(i + 0x10);
        func_80035610(&gSprites[0], &gOt2[D_800972FC], 0);
    } else {
        gSprites[0].x = x + (s16)(i - 0x14);
        gSprites[0].y = y + (s16)(gNameEntryCursor.row * 14 - 0x78);
        func_80035610(&gSprites[0], &gOt2[D_800972FC], 0);
    }
    for (j = 0; j < 4; j++) {
        if (j == gNameEntryCursor.page) {
            Text_SetGlyphStyle(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800AB39C[j][i], x + 0x54 + i * 14, y + 0x7E + j * 14, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == gNameEntryCursor.row && i == gNameEntryCursor.col) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            Text_DrawGlyph(tbl[j][i], x + i * 14 + 7, y + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 6; i++) {
        Text_DrawGlyphOt2(gPlayerNameCodes[i], bx + i * 14, by);
    }
    for (i = 0; i < 6; i++) {
        if (gNameEntryCursor.len == i) {
            gSprites[3].x = bx - 0xA0 + i * 14;
            gSprites[3].y = by - 0x76;
            func_80035610(&gSprites[3], &gOt2[D_800972FC], 0);
        } else {
            gSprites[2].x = bx - 0xA0 + i * 14;
            gSprites[2].y = by - 0x76;
            func_80035610(&gSprites[2], &gOt2[D_800972FC], 0);
        }
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x, y - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = x - 0xA0 + i * 14;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y + 0xB0, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = x - 0xA0 + i * 14;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].y = y - 0x78 + i * 16;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        gSprites[4].y = y - 0x78 + i * 16;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y + 0xB0, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y + 0xB0, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Box_Set(3, 0x60000000, x - 0xA2, y - 0x7A, 0x92, 0xB8, 0x96, 0x32, 0);
    func_80035360(&D_80093228, &gOt2[D_800972FC], 0);
    return ret;
}
#else
s32 NameEntry_Run(s32 active, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;
    s32 x;
    s32 y;
    s32 bx;
    s32 by;
    s16 (*tbl)[10];
    s32 i;
    s32 j;
    s32 w;

    x = arg1;
    y = arg2;
    bx = arg3;
    by = arg4;
    tbl = D_800AAF58;
    ret = 0;
    if (active != 0) {
        if ((gPadRepeat & 0x8000) && gNameEntryCursor.row < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (--gNameEntryCursor.col < 0) {
                    gNameEntryCursor.col = 9;
                }
                if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                    break;
                }
            }
        }
        if ((gPadRepeat & 0x2000) && gNameEntryCursor.row < 9) {
            Snd_PlaySe(0);
            for (i = 0; i < 10; i++) {
                if (++gNameEntryCursor.col >= 10) {
                    gNameEntryCursor.col = 0;
                }
                if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                    break;
                }
            }
        }
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryCursor.col < 6) {
                for (; i < 9; i++) {
                    if (--gNameEntryCursor.row < 0) {
                        gNameEntryCursor.row = 8;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--gNameEntryCursor.row < 0) {
                        gNameEntryCursor.row = 9;
                    }
                    if (gNameEntryCursor.row >= 10) {
                        break;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            i = 0;
            if (gNameEntryCursor.col < 6) {
                for (; i < 13; i++) {
                    if (++gNameEntryCursor.row >= 9) {
                        gNameEntryCursor.row = 0;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++gNameEntryCursor.row >= 10) {
                        gNameEntryCursor.row = 0;
                    }
                    if (gNameEntryCursor.row >= 9) {
                        break;
                    }
                    if (tbl[gNameEntryCursor.row][gNameEntryCursor.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (gNameEntryCursor.row < 13) { if (gNameEntryCursor.row >= 9) goto other; }
        {
            i = tbl[gNameEntryCursor.row][gNameEntryCursor.col];
            if (i == 0x4D5 || i == 0x4D6) {
                if ((gPadPressed & 0x40) && i == 0x4D6 && gNameEntryCursor.len < 10) {
                    Snd_PlaySe(0);
                    if (++gNameEntryCursor.len >= 10) {
                        gNameEntryCursor.col = 6;
                        gNameEntryCursor.row = 9;
                    }
                }
                if ((gPadPressed & 0x40) && i == 0x4D5 && gNameEntryCursor.len > 0) {
                    Snd_PlaySe(0);
                    gNameEntryCursor.len--;
                }
            } else if ((gPadPressed & 0x40) && gNameEntryCursor.len < 10) {
                Snd_PlaySe(0);
                gPlayerNameCodes[gNameEntryCursor.len] = tbl[gNameEntryCursor.row][gNameEntryCursor.col];
                func_8004A060(&gPlayerNameString[gNameEntryCursor.len * 2], (void *)D_800AAF64[gNameEntryCursor.page * 90 + gNameEntryCursor.row * 10 + gNameEntryCursor.col], 2);
                if (++gNameEntryCursor.len >= 10) {
                    gNameEntryCursor.col = 6;
                    gNameEntryCursor.row = 9;
                }
            }
            goto after;
        }
        other: {
            j = 0;
            if (gPadPressed & 0x840) {
                for (i = 0; i < 10; i++) {
                    if (gPlayerNameCodes[i] != 0) {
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
        }
        after:
        if ((gPadPressed & 0x10) && gNameEntryCursor.len > 0) {
            Snd_PlaySe(4);
            gPlayerNameCodes[--gNameEntryCursor.len] = 0;
            func_8004A060(&gPlayerNameString[gNameEntryCursor.len * 2], D_8009D7E8, 2);
        }
        if ((gPadPressed & 0xA) && gNameEntryCursor.len < 10) {
            Snd_PlaySe(0);
            if (++gNameEntryCursor.len >= 10) {
                gNameEntryCursor.col = 6;
                gNameEntryCursor.row = 9;
            }
        }
        if ((gPadPressed & 0x5) && gNameEntryCursor.len > 0) {
            Snd_PlaySe(0);
            gNameEntryCursor.len--;
        }
        if (gPadPressed & 0x800) {
            if (gNameEntryCursor.col != 6 && gNameEntryCursor.row != 9) {
                Snd_PlaySe(0);
            }
            gNameEntryCursor.col = 6;
            gNameEntryCursor.row = 9;
        }
        gPlayerNameSums[0] = 0;
        gPlayerNameSums[1] = 0;
        for (i = 0; i < 10; i++) {
            j = i % 2;
            gPlayerNameSums[j] += gPlayerNameCodes[i];
        }
        gPlayerNameSums[0] &= 0xFF;
        gPlayerNameSums[1] &= 0xFF;
    }
    i = (func_800340D0((gFrameCount << 7) & 0xF80) * 2) >> 12;
    if (gNameEntryCursor.row < 9) {
        gSprites[0].y = gNameEntryCursor.row * 14 + (s16)(y - 0x78);
        gSprites[0].x = gNameEntryCursor.col * 14 + (s16)(x - 0xA0) + (s16)(i + 0x10);
        func_80035610(&gSprites[0], &gOt2[D_800972FC], 0);
    } else {
        gSprites[0].x = x + (s16)(i - 0x14);
        gSprites[0].y = y + (s16)(gNameEntryCursor.row * 14 - 0x70);
        func_80035610(&gSprites[0], &gOt2[D_800972FC], 0);
    }
    for (j = 0; j < 1; j++) {
        w = j * 16 - j * 2 + 0x86;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            Text_DrawGlyph(D_800AB39C[j][i], x + 0x64 + i * 14, y + w, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == gNameEntryCursor.row && i == gNameEntryCursor.col) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            Text_DrawGlyph(tbl[j][i], x + 4 + i * 14 + 7, y + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 10; i++) {
        Text_DrawGlyphOt2(gPlayerNameCodes[i], bx + i * 8, by);
    }
    for (i = 0; i < 10; i++) {
        if (gNameEntryCursor.len == i) {
            gSprites[3].x = bx - 0xA0 + i * 8 + 1;
            gSprites[3].y = by - 0x76;
            func_80035610(&gSprites[3], &gOt2[D_800972FC], 0);
        } else {
            gSprites[2].x = bx - 0xA0 + i * 8 + 1;
            gSprites[2].y = by - 0x76;
            func_80035610(&gSprites[2], &gOt2[D_800972FC], 0);
        }
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x, y - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = x - 0xA0 + i * 14;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y + 0x90, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        gSprites[4].x = x - 0xA0 + i * 14;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].y = y - 0x78 + i * 16;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        gSprites[4].y = y - 0x78 + i * 16;
        func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    }
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x - 4, y + 0x90, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Sprite_Set(4, 0, 0x300, 0x100, 0, x + 0x8C, y + 0x90, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&gSprites[4], &gOt2[D_800972FC], 0);
    Box_Set(3, 0x60000000, x - 0xA2, y - 0x7A, 0x92, 0x98, 0x96, 0x32, 0);
    func_80035360(&D_80093228, &gOt2[D_800972FC], 0);
    return ret;
}
#endif
