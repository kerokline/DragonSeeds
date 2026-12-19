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
extern Cursor D_800C2680;
extern s32 D_800C2690[];
extern u8 D_800C2698[];
extern s16 D_800C26B8[];
extern s32 D_800AAF64[];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s32 D_8008A774;
extern u8 D_8009D7E8[];
extern Sprite D_80092170[];
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern s16 D_800AB39C[][4];
extern Sprite D_80093228;

void func_8001A6DC(s32);
void func_8004A060(void *, void *, s32);
s32 func_800340D0(s32);
void func_80035610(Sprite *, S20 *, s32);
void func_80035360(Sprite *, S20 *, s32);
void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B7A4(s16, s16, s16);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001AF50(s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* US 0x800A5D00 (JOB/DM.X) */
#ifdef VERSION_JP
/* JP 0x800A3FD0: the JP name entry has kana pages. Rows 9 to 11 select a
   page, row 12 is the end, and a name is 6 characters at most. */
s32 func_800A5D00(s32 active, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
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
    tbl = D_800AAF58[D_800C2680.page];
    ret = 0;
    if (active != 0) {
        if ((D_8008A940 & 0x8000) && D_800C2680.row < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (--D_800C2680.col < 0) {
                    D_800C2680.col = 9;
                }
                if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                    break;
                }
            }
        }
        if ((D_8008A940 & 0x2000) && D_800C2680.row < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (++D_800C2680.col >= 10) {
                    D_800C2680.col = 0;
                }
                if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                    break;
                }
            }
        }
        if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            i = 0;
            if (D_800C2680.col < 6) {
                for (; i < 9; i++) {
                    if (--D_800C2680.row < 0) {
                        D_800C2680.row = 8;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--D_800C2680.row < 0) {
                        D_800C2680.row = 12;
                    }
                    if (D_800C2680.row >= 10) {
                        break;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            i = 0;
            if (D_800C2680.col < 6) {
                for (; i < 13; i++) {
                    if (++D_800C2680.row >= 9) {
                        D_800C2680.row = 0;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++D_800C2680.row >= 13) {
                        D_800C2680.row = 0;
                    }
                    if (D_800C2680.row >= 9) {
                        break;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            }
        }
        switch (D_800C2680.row) {
        default:
            /* REFACTOR(weight): three empty loops raise the use count of i, so
               that i gets s1 as on JP. */
            do {
                do {
                    do {
                        i = tbl[D_800C2680.row][D_800C2680.col];
                    } while (0);
                } while (0);
            } while (0);
            if (i == 0x4D5 || i == 0x4D6) {
                if ((D_8008A938 & 0x20) && i == 0x4D6 && D_800C2680.len < 6) {
                    func_8001A6DC(0);
                    if (++D_800C2680.len >= 6) {
                        D_800C2680.col = 6;
                        D_800C2680.row = 12;
                    }
                }
                if ((D_8008A938 & 0x20) && i == 0x4D5 && D_800C2680.len > 0) {
                    func_8001A6DC(0);
                    D_800C2680.len--;
                }
            } else if ((D_8008A938 & 0x20) && D_800C2680.len < 6) {
                func_8001A6DC(0);
                D_800C26B8[D_800C2680.len] = tbl[D_800C2680.row][D_800C2680.col];
                func_8004A060(&D_800C2698[D_800C2680.len * 2], (void *)D_800AAF64[D_800C2680.page * 90 + D_800C2680.row * 10 + D_800C2680.col], 2);
                if (++D_800C2680.len >= 6) {
                    D_800C2680.col = 6;
                    D_800C2680.row = 12;
                }
            }
            break;
        case 9:
            if (D_8008A938 & 0x20) {
                func_8001A6DC(0);
                D_800C2680.page = 0;
            }
            break;
        case 10:
            if (D_8008A938 & 0x20) {
                func_8001A6DC(0);
                D_800C2680.page = 1;
            }
            break;
        case 11:
            if (D_8008A938 & 0x20) {
                func_8001A6DC(0);
                D_800C2680.page = 2;
            }
            break;
        case 12:
            if (D_8008A938 & 0x820) {
                j = 0;
                for (i = 0; i < 6; i++) {
                    if (D_800C26B8[i] != 0) {
                        j++;
                    }
                }
                if (j == 0) {
                    func_8001A6DC(4);
                } else {
                    func_8001A6DC(1);
                    ret = 1;
                }
            }
            break;
        }
        if ((D_8008A938 & 0x40) && D_800C2680.len > 0) {
            func_8001A6DC(4);
            D_800C26B8[--D_800C2680.len] = 0;
            func_8004A060(&D_800C2698[D_800C2680.len * 2], D_8009D7E8, 2);
        }
        if ((D_8008A938 & 0xA) && D_800C2680.len < 6) {
            func_8001A6DC(0);
            if (++D_800C2680.len >= 6) {
                D_800C2680.col = 6;
                D_800C2680.row = 12;
            }
        }
        if ((D_8008A938 & 0x5) && D_800C2680.len > 0) {
            func_8001A6DC(0);
            D_800C2680.len--;
        }
        if (D_8008A938 & 0x800) {
            if (D_800C2680.col != 6 && D_800C2680.row != 12) {
                func_8001A6DC(0);
            }
            D_800C2680.col = 6;
            D_800C2680.row = 12;
        }
        D_800C2690[0] = 0;
        D_800C2690[1] = 0;
        for (i = 0; i < 6; i++) {
            j = i % 2;
            D_800C2690[j] += D_800C26B8[i];
        }
        D_800C2690[0] &= 0xFF;
        D_800C2690[1] &= 0xFF;
    }
    /* REFACTOR(weight): two empty loops raise the use count of i.
       REFACTOR(count): the split statement adds a use of i. */
    do {
        do {
            i = func_800340D0((D_8008A774 << 7) & 0xF80);
        } while (0);
    } while (0);
    i = (i * 2) >> 12;
    if (D_800C2680.row < 9) {
        D_80092170[0].y = D_800C2680.row * 14 + (s16)(y - 0x78);
        D_80092170[0].x = D_800C2680.col * 14 + (s16)(x - 0xA0) + (s16)(i + 0x10);
        func_80035610(&D_80092170[0], &D_8008A7B0[D_800972FC], 0);
    } else {
        D_80092170[0].x = x + (s16)(i - 0x14);
        D_80092170[0].y = y + (s16)(D_800C2680.row * 14 - 0x78);
        func_80035610(&D_80092170[0], &D_8008A7B0[D_800972FC], 0);
    }
    for (j = 0; j < 4; j++) {
        if (j == D_800C2680.page) {
            func_8001B834(0, 0x80, 0x28, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < 4; i++) {
            func_8001B490(D_800AB39C[j][i], x + 0x54 + i * 14, y + 0x7E + j * 14, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == D_800C2680.row && i == D_800C2680.col) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                func_8001B834(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            func_8001B490(tbl[j][i], x + i * 14 + 7, y + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 6; i++) {
        func_8001B7A4(D_800C26B8[i], bx + i * 14, by);
    }
    for (i = 0; i < 6; i++) {
        if (D_800C2680.len == i) {
            D_80092170[3].x = bx - 0xA0 + i * 14;
            D_80092170[3].y = by - 0x76;
            func_80035610(&D_80092170[3], &D_8008A7B0[D_800972FC], 0);
        } else {
            D_80092170[2].x = bx - 0xA0 + i * 14;
            D_80092170[2].y = by - 0x76;
            func_80035610(&D_80092170[2], &D_8008A7B0[D_800972FC], 0);
        }
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x, y - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].x = x - 0xA0 + i * 14;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y + 0xB0, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].x = x - 0xA0 + i * 14;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        D_80092170[4].y = y - 0x78 + i * 16;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        D_80092170[4].y = y - 0x78 + i * 16;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y + 0xB0, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y + 0xB0, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AF50(3, 0x60000000, x - 0xA2, y - 0x7A, 0x92, 0xB8, 0x96, 0x32, 0);
    func_80035360(&D_80093228, &D_8008A7B0[D_800972FC], 0);
    return ret;
}
#else
s32 func_800A5D00(s32 active, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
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
        if ((D_8008A940 & 0x8000) && D_800C2680.row < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (--D_800C2680.col < 0) {
                    D_800C2680.col = 9;
                }
                if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                    break;
                }
            }
        }
        if ((D_8008A940 & 0x2000) && D_800C2680.row < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (++D_800C2680.col >= 10) {
                    D_800C2680.col = 0;
                }
                if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                    break;
                }
            }
        }
        if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            i = 0;
            if (D_800C2680.col < 6) {
                for (; i < 9; i++) {
                    if (--D_800C2680.row < 0) {
                        D_800C2680.row = 8;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--D_800C2680.row < 0) {
                        D_800C2680.row = 9;
                    }
                    if (D_800C2680.row >= 10) {
                        break;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            i = 0;
            if (D_800C2680.col < 6) {
                for (; i < 13; i++) {
                    if (++D_800C2680.row >= 9) {
                        D_800C2680.row = 0;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++D_800C2680.row >= 10) {
                        D_800C2680.row = 0;
                    }
                    if (D_800C2680.row >= 9) {
                        break;
                    }
                    if (tbl[D_800C2680.row][D_800C2680.col] != 0) {
                        break;
                    }
                }
            }
        }
        if (D_800C2680.row < 13) { if (D_800C2680.row >= 9) goto other; }
        {
            i = tbl[D_800C2680.row][D_800C2680.col];
            if (i == 0x4D5 || i == 0x4D6) {
                if ((D_8008A938 & 0x40) && i == 0x4D6 && D_800C2680.len < 10) {
                    func_8001A6DC(0);
                    if (++D_800C2680.len >= 10) {
                        D_800C2680.col = 6;
                        D_800C2680.row = 9;
                    }
                }
                if ((D_8008A938 & 0x40) && i == 0x4D5 && D_800C2680.len > 0) {
                    func_8001A6DC(0);
                    D_800C2680.len--;
                }
            } else if ((D_8008A938 & 0x40) && D_800C2680.len < 10) {
                func_8001A6DC(0);
                D_800C26B8[D_800C2680.len] = tbl[D_800C2680.row][D_800C2680.col];
                func_8004A060(&D_800C2698[D_800C2680.len * 2], (void *)D_800AAF64[D_800C2680.page * 90 + D_800C2680.row * 10 + D_800C2680.col], 2);
                if (++D_800C2680.len >= 10) {
                    D_800C2680.col = 6;
                    D_800C2680.row = 9;
                }
            }
            goto after;
        }
        other: {
            j = 0;
            if (D_8008A938 & 0x840) {
                for (i = 0; i < 10; i++) {
                    if (D_800C26B8[i] != 0) {
                        j++;
                    }
                }
                if (j == 0) {
                    func_8001A6DC(4);
                } else {
                    func_8001A6DC(1);
                    ret = 1;
                }
            }
        }
        after:
        if ((D_8008A938 & 0x10) && D_800C2680.len > 0) {
            func_8001A6DC(4);
            D_800C26B8[--D_800C2680.len] = 0;
            func_8004A060(&D_800C2698[D_800C2680.len * 2], D_8009D7E8, 2);
        }
        if ((D_8008A938 & 0xA) && D_800C2680.len < 10) {
            func_8001A6DC(0);
            if (++D_800C2680.len >= 10) {
                D_800C2680.col = 6;
                D_800C2680.row = 9;
            }
        }
        if ((D_8008A938 & 0x5) && D_800C2680.len > 0) {
            func_8001A6DC(0);
            D_800C2680.len--;
        }
        if (D_8008A938 & 0x800) {
            if (D_800C2680.col != 6 && D_800C2680.row != 9) {
                func_8001A6DC(0);
            }
            D_800C2680.col = 6;
            D_800C2680.row = 9;
        }
        D_800C2690[0] = 0;
        D_800C2690[1] = 0;
        for (i = 0; i < 10; i++) {
            j = i % 2;
            D_800C2690[j] += D_800C26B8[i];
        }
        D_800C2690[0] &= 0xFF;
        D_800C2690[1] &= 0xFF;
    }
    i = (func_800340D0((D_8008A774 << 7) & 0xF80) * 2) >> 12;
    if (D_800C2680.row < 9) {
        D_80092170[0].y = D_800C2680.row * 14 + (s16)(y - 0x78);
        D_80092170[0].x = D_800C2680.col * 14 + (s16)(x - 0xA0) + (s16)(i + 0x10);
        func_80035610(&D_80092170[0], &D_8008A7B0[D_800972FC], 0);
    } else {
        D_80092170[0].x = x + (s16)(i - 0x14);
        D_80092170[0].y = y + (s16)(D_800C2680.row * 14 - 0x70);
        func_80035610(&D_80092170[0], &D_8008A7B0[D_800972FC], 0);
    }
    for (j = 0; j < 1; j++) {
        w = j * 16 - j * 2 + 0x86;
        func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            func_8001B490(D_800AB39C[j][i], x + 0x64 + i * 14, y + w, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == D_800C2680.row && i == D_800C2680.col) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                func_8001B834(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            func_8001B490(tbl[j][i], x + 4 + i * 14 + 7, y + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 10; i++) {
        func_8001B7A4(D_800C26B8[i], bx + i * 8, by);
    }
    for (i = 0; i < 10; i++) {
        if (D_800C2680.len == i) {
            D_80092170[3].x = bx - 0xA0 + i * 8 + 1;
            D_80092170[3].y = by - 0x76;
            func_80035610(&D_80092170[3], &D_8008A7B0[D_800972FC], 0);
        } else {
            D_80092170[2].x = bx - 0xA0 + i * 8 + 1;
            D_80092170[2].y = by - 0x76;
            func_80035610(&D_80092170[2], &D_8008A7B0[D_800972FC], 0);
        }
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x, y - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].x = x - 0xA0 + i * 14;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y + 0x90, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].x = x - 0xA0 + i * 14;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        D_80092170[4].y = y - 0x78 + i * 16;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        D_80092170[4].y = y - 0x78 + i * 16;
        func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x - 4, y + 0x90, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, x + 0x8C, y + 0x90, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], &D_8008A7B0[D_800972FC], 0);
    func_8001AF50(3, 0x60000000, x - 0xA2, y - 0x7A, 0x92, 0x98, 0x96, 0x32, 0);
    func_80035360(&D_80093228, &D_8008A7B0[D_800972FC], 0);
    return ret;
}
#endif
