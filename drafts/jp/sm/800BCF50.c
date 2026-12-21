/* JP 0x800BAE08 (US 0x800BCF50): 2 differences left. At JP 0x800BB824, retail loads arg2 from the stack before it sets the kx start. Round 7: with i * 14 + 0x54 + arg1 and no kx the load is in the retail place, but the induction variable starts at 0 (5). Round 8: sched2 gives the three insns equal priority, so the insn order before sched2 decides. The arg2 reload must come before the kx start in that order; see drafts/notes/r8-jp.md. */
#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B7A4(s16 arg0, s16 arg1, s16 arg2);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
s32 func_800340D0(s32 arg0);
void func_80035360(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_8004A060(char *arg0, char *arg1, s32 arg2);

extern s16 (*D_800DF5B4[])[10];
extern char *D_800DF5C0[];
extern s16 D_800DF9F8[][4];
extern s32 D_8008A940;
extern s32 D_8008A938;
extern s32 D_8008A774;
extern s32 D_8010D160[4];
extern s32 D_8010D198[2];
extern char D_8010D1A0[];
extern s16 D_8010D1C0[];
extern char D_8009D7E8[];
extern Unk24 D_80092170[];
extern Unk24 D_80093228;
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800BCF50 */
#ifdef VERSION_JP
/* An older JP screen: names of 6 characters, rows 9-11 pick the table and
 * row 12 is the end row. */
s32 func_800BCF50(s32 arg0, s32 x, s32 y, s32 x2, s32 y2) {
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

    tbl = D_800DF5B4[D_8010D160[3]];
    if (arg0 != 0) {
        if ((D_8008A940 & 0x8000) && D_8010D160[1] < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (--D_8010D160[0] < 0) {
                    D_8010D160[0] = 9;
                }
                if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                    break;
                }
            }
        }
        if ((D_8008A940 & 0x2000) && D_8010D160[1] < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (++D_8010D160[0] >= 10) {
                    D_8010D160[0] = 0;
                }
                if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                    break;
                }
            }
        }
        if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            i = 0;
            if (D_8010D160[0] < 6) {
                for (; i < 9; i++) {
                    if (--D_8010D160[1] < 0) {
                        D_8010D160[1] = 8;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--D_8010D160[1] < 0) {
                        D_8010D160[1] = 12;
                    }
                    if (D_8010D160[1] >= 10) {
                        break;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            }
        }
        if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            i = 0;
            if (D_8010D160[0] < 6) {
                for (; i < 13; i++) {
                    if (++D_8010D160[1] >= 9) {
                        D_8010D160[1] = 0;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++D_8010D160[1] >= 13) {
                        D_8010D160[1] = 0;
                    }
                    if (D_8010D160[1] >= 9) {
                        break;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            }
        }
        switch (D_8010D160[1]) {
        default:
                c = tbl[D_8010D160[1]][D_8010D160[0]];
                if (c == 0x4D5 || c == 0x4D6) {
                    if (D_8008A938 & SM_PAD_OK) {
                        if (c == 0x4D6 && D_8010D160[2] < 6) {
                            func_8001A6DC(0);
                            if (++D_8010D160[2] >= 6) {
                                D_8010D160[0] = 6;
                                D_8010D160[1] = 12;
                            }
                        }
                        if (D_8008A938 & SM_PAD_OK) {
                            if (c == 0x4D5 && D_8010D160[2] > 0) {
                                func_8001A6DC(0);
                                D_8010D160[2]--;
                            }
                        }
                    }
                } else if ((D_8008A938 & SM_PAD_OK) && D_8010D160[2] < 6) {
                    func_8001A6DC(0);
                    D_8010D1C0[D_8010D160[2]] = tbl[D_8010D160[1]][D_8010D160[0]];
                    func_8004A060(&D_8010D1A0[D_8010D160[2] * 2],
                                  D_800DF5C0[((n = D_8010D160[1] * 5) + D_8010D160[3] * 45) * 2 + D_8010D160[0]], 2);
                    if (++D_8010D160[2] >= 6) {
                        D_8010D160[0] = 6;
                        D_8010D160[1] = 12;
                    }
                }
            break;
        case 9:
            if (D_8008A938 & SM_PAD_OK) {
                func_8001A6DC(0);
                D_8010D160[3] = 0;
            }
            break;
        case 10:
            if (D_8008A938 & SM_PAD_OK) {
                func_8001A6DC(0);
                D_8010D160[3] = 1;
            }
            break;
        case 11:
            if (D_8008A938 & SM_PAD_OK) {
                func_8001A6DC(0);
                D_8010D160[3] = 2;
            }
            break;
        case 12:
                j = 0;
                if (D_8008A938 & (SM_PAD_OK | 0x800)) {
                    for (i = 0; i < 6; i++) {
                        if (D_8010D1C0[i] != 0) {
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
        if ((D_8008A938 & SM_PAD_BACK) && D_8010D160[2] > 0) {
            func_8001A6DC(4);
            D_8010D1C0[--D_8010D160[2]] = 0;
            func_8004A060(&D_8010D1A0[D_8010D160[2] * 2], D_8009D7E8, 2);
        }
        if ((D_8008A938 & 0xA) && D_8010D160[2] < 6) {
            func_8001A6DC(0);
            if (++D_8010D160[2] >= 6) {
                D_8010D160[0] = 6;
                D_8010D160[1] = 12;
            }
        }
        if ((D_8008A938 & 5) && D_8010D160[2] > 0) {
            func_8001A6DC(0);
            D_8010D160[2]--;
        }
        if (D_8008A938 & 0x800) {
            if (D_8010D160[0] != 6 && D_8010D160[1] != 12) {
                func_8001A6DC(0);
            }
            D_8010D160[0] = 6;
            D_8010D160[1] = 12;
        }
        D_8010D198[0] = 0;
        D_8010D198[1] = 0;
        for (i = 0; i < 6; i++) {
            j = i % 2;
            D_8010D198[j] += D_8010D1C0[i];
        }
        D_8010D198[0] = (u8)D_8010D198[0];
        D_8010D198[1] = (u8)D_8010D198[1];
    }
    i = (func_800340D0((D_8008A774 << 7) & 0xF80) * 2) >> 12;
    if (D_8010D160[1] < 9) {
        D_80092170[0].unk6 = D_8010D160[1] * 14 + (s16)(arg2 - 0x78);
        D_80092170[0].unk4 = D_8010D160[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        func_80035610(&D_80092170[0], D_8008A7B0[D_800972FC], 0);
    } else {
        D_80092170[0].unk4 = arg1 + (s16)(i - 0x14);
        D_80092170[0].unk6 = arg2 + (s16)(D_8010D160[1] * 14 - 0x78);
        func_80035610(&D_80092170[0], D_8008A7B0[D_800972FC], 0);
    }
    for (j = 0, w = 0x1000, ky = 0x7E; j < 4; ky += 14, j++) {
        if (j == D_8010D160[3]) {
            func_8001B834(0, 0x80, 0x28, 0x28, 0, 0, w, w, 0);
        } else {
            func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, w, w, 0);
        }
        for (i = 0, kx = 0x54; i < 4; i++, kx += 14) {
            func_8001B490(D_800DF9F8[j][i], arg1 + kx, arg2 + ky, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == D_8010D160[1] && i == D_8010D160[0]) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                func_8001B834(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            func_8001B490(tbl[j][i], arg1 + i * 14 + 7, arg2 + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 6; i++) {
        func_8001B7A4(D_8010D1C0[i], arg3 + i * 14, arg4);
    }
    for (i = 0; i < 6; i++) {
        if (D_8010D160[2] == i) {
            D_80092170[3].unk4 = arg3 + (s16)(i * 14 - 0xA0);
            D_80092170[3].unk6 = arg4 - 0x76;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        } else {
            D_80092170[2].unk4 = arg3 + (s16)(i * 14 - 0xA0);
            D_80092170[2].unk6 = arg4 - 0x76;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
        }
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        D_80092170[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 11; i++) {
        D_80092170[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0xB0, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0xB0, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AF50(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0xB8, 0x96, 0x32, 0);
    func_80035360(&D_80093228, D_8008A7B0[D_800972FC], 0);
    return ret;
}
#else
s32 func_800BCF50(s32 arg0, s32 x, s32 y, s32 x2, s32 y2) {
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

    tbl = D_800DF5B4[D_8010D160[3]];
    if (arg0 != 0) {
        if ((D_8008A940 & 0x8000) && D_8010D160[1] < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (--D_8010D160[0] < 0) {
                    D_8010D160[0] = 9;
                }
                if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                    break;
                }
            }
        }
        if ((D_8008A940 & 0x2000) && D_8010D160[1] < 9) {
            func_8001A6DC(0);
            for (i = 0; i < 10; i++) {
                if (++D_8010D160[0] >= 10) {
                    D_8010D160[0] = 0;
                }
                if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                    break;
                }
            }
        }
        if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            i = 0;
            if (D_8010D160[0] < 6) {
                for (; i < 9; i++) {
                    if (--D_8010D160[1] < 0) {
                        D_8010D160[1] = 8;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 13; i++) {
                    if (--D_8010D160[1] < 0) {
                        D_8010D160[1] = 9;
                    }
                    if (D_8010D160[1] >= 10) {
                        break;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            }
        }
        if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            i = 0;
            if (D_8010D160[0] < 6) {
                for (; i < 13; i++) {
                    if (++D_8010D160[1] >= 9) {
                        D_8010D160[1] = 0;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            } else {
                for (; i < 9; i++) {
                    if (++D_8010D160[1] >= 10) {
                        D_8010D160[1] = 0;
                    }
                    if (D_8010D160[1] >= 9) {
                        break;
                    }
                    if (tbl[D_8010D160[1]][D_8010D160[0]] != 0) {
                        break;
                    }
                }
            }
        }
        switch (D_8010D160[1]) {
        default:
                c = tbl[D_8010D160[1]][D_8010D160[0]];
                if (c == 0x4D5 || c == 0x4D6) {
                    if (D_8008A938 & 0x40) {
                        if (c == 0x4D6 && D_8010D160[2] < 10) {
                            func_8001A6DC(0);
                            if (++D_8010D160[2] >= 10) {
                                D_8010D160[0] = 6;
                                D_8010D160[1] = 9;
                            }
                        }
                        if (D_8008A938 & 0x40) {
                            if (c == 0x4D5 && D_8010D160[2] > 0) {
                                func_8001A6DC(0);
                                D_8010D160[2]--;
                            }
                        }
                    }
                } else if ((D_8008A938 & 0x40) && D_8010D160[2] < 10) {
                    func_8001A6DC(0);
                    D_8010D1C0[D_8010D160[2]] = tbl[D_8010D160[1]][D_8010D160[0]];
                    func_8004A060(&D_8010D1A0[D_8010D160[2] * 2],
                                  D_800DF5C0[((n = D_8010D160[3] * 45), D_8010D160[1] * 5 + n) * 2 + D_8010D160[0]], 2);
                    if (++D_8010D160[2] >= 10) {
                        D_8010D160[0] = 6;
                        D_8010D160[1] = 9;
                    }
                }
            break;
        case 9:
        case 10:
        case 11:
        case 12:
                j = 0;
                if (D_8008A938 & 0x840) {
                    for (i = 0; i < 10; i++) {
                        if (D_8010D1C0[i] != 0) {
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
        if ((D_8008A938 & 0x10) && D_8010D160[2] > 0) {
            func_8001A6DC(4);
            D_8010D1C0[--D_8010D160[2]] = 0;
            func_8004A060(&D_8010D1A0[D_8010D160[2] * 2], D_8009D7E8, 2);
        }
        if ((D_8008A938 & 0xA) && D_8010D160[2] < 10) {
            func_8001A6DC(0);
            if (++D_8010D160[2] >= 10) {
                D_8010D160[0] = 6;
                D_8010D160[1] = 9;
            }
        }
        if ((D_8008A938 & 5) && D_8010D160[2] > 0) {
            func_8001A6DC(0);
            D_8010D160[2]--;
        }
        if (D_8008A938 & 0x800) {
            if (D_8010D160[0] != 6 && D_8010D160[1] != 9) {
                func_8001A6DC(0);
            }
            D_8010D160[0] = 6;
            D_8010D160[1] = 9;
        }
        D_8010D198[0] = 0;
        D_8010D198[1] = 0;
        for (i = 0; i < 10; i++) {
            j = i % 2;
            D_8010D198[j] += D_8010D1C0[i];
        }
        D_8010D198[0] = (u8)D_8010D198[0];
        D_8010D198[1] = (u8)D_8010D198[1];
    }
    i = (func_800340D0((D_8008A774 << 7) & 0xF80) * 2) >> 12;
    if (D_8010D160[1] < 9) {
        D_80092170[0].unk6 = D_8010D160[1] * 14 + (s16)(arg2 - 0x78);
        D_80092170[0].unk4 = D_8010D160[0] * 14 + (s16)(arg1 - 0xA0) + (s16)(i + 0x10);
        func_80035610(&D_80092170[0], D_8008A7B0[D_800972FC], 0);
    } else {
        D_80092170[0].unk4 = arg1 + (s16)(i - 0x14);
        D_80092170[0].unk6 = arg2 + (s16)(D_8010D160[1] * 14 - 0x70);
        func_80035610(&D_80092170[0], D_8008A7B0[D_800972FC], 0);
    }
    for (j = 0; j < 1; j++) {
        /* j * 14 as two terms: a plain `* 14` makes a j * 8 giv, which
           loop.c joins with the table index and reduces. */
        ky = j * 16 - j * 2 + 0x86;
        func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0, kx = 0x64; i < 3; i++, kx += 14) {
            func_8001B490(D_800DF9F8[j][i], arg1 + kx, arg2 + ky, 0x20000);
        }
    }
    for (j = 0; j < 9; j++) {
        for (i = 0; i < 10; i++) {
            if (j == 8 && i >= 8) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 1);
            } else if (j == D_8010D160[1] && i == D_8010D160[0]) {
                func_8001B834(0, 0x80, 0x80, 0x80, 7, 7, 0x1000, 0x1000, 0);
            } else {
                func_8001B834(0, 0x50, 0x50, 0x50, 7, 7, 0x1000, 0x1000, 1);
            }
            func_8001B490(tbl[j][i], arg1 + i * 14 + 7, arg2 + j * 14 + 7, 0x20000);
        }
    }
    for (i = 0; i < 10; i++) {
        func_8001B7A4(D_8010D1C0[i], arg3 + i * 8, arg4);
    }
    for (i = 0; i < 10; i++) {
        if (D_8010D160[2] == i) {
            D_80092170[3].unk4 = arg3 + (s16)(i * 8 - 0xA0) + 1;
            D_80092170[3].unk6 = arg4 - 0x76;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        } else {
            D_80092170[2].unk4 = arg3 + (s16)(i * 8 - 0xA0) + 1;
            D_80092170[2].unk6 = arg4 - 0x76;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
        }
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1, arg2 - 4, 0x10, 8, 0xF0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 0x10, 8, 0xF0, 0x68, 0x380, 0x1E4);
    for (i = 0; i < 10; i++) {
        D_80092170[4].unk4 = arg1 + (s16)(i * 14 - 0xA0);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2, 8, 0x10, 0xE0, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        D_80092170[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2, 8, 0x10, 0xE8, 0x60, 0x380, 0x1E4);
    for (i = 0; i < 9; i++) {
        D_80092170[4].unk6 = arg2 + (s16)(i * 16 - 0x78);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 - 4, 8, 8, 0xE0, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 - 4, 8, 8, 0xE8, 0x40, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 - 4, arg2 + 0x90, 8, 8, 0xE0, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(4, 0, 0x300, 0x100, 0, arg1 + 0x8C, arg2 + 0x90, 8, 8, 0xE8, 0x48, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
    func_8001AF50(3, 0x60000000, arg1 - 0xA2, arg2 - 0x7A, 0x92, 0x98, 0x96, 0x32, 0);
    func_80035360(&D_80093228, D_8008A7B0[D_800972FC], 0);
    return ret;
}
#endif
