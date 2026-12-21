#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800168F4(char *, s32);
void func_80019540(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
void Snd_PlaySe(s32 arg0);
void Menu_ResetChoiceBox(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800BF980(void);
void func_800BF9AC(s16 *arg0, s16 arg1, s16 arg2);

/* RS_SELL is the state of the sell dialog. JP has no confirm dialog
 * for the swap and no "cannot swap" dialog, so it has two states less. */
#ifdef VERSION_JP
#define RS_SELL 3
#else
#define RS_SELL 5
#endif

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
#else
    /* 0x000 */ u8 unk0[0x224];
#endif
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x11];
    /* 0x239 */ u8 unk239[100];
    /* 0x29D */ u8 unk29D[78];
    /* 0x2EB */ u8 unk2EB[0x35];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
#ifdef VERSION_JP
    /* 0x314 */ u8 unk324[0x14];
#else
    /* 0x324 */ u8 unk324[0x24];
#endif
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349[0x46];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
} UnkDEC90;

typedef struct {
    /* 0x0 */ u8 unk0[6];
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u8 unk8[4];
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 unkF;
} Unk931F8;

extern char D_8009D950[];
extern s16 D_8008A77A;
extern s32 D_8010D230[];
extern s32 D_8010D1F8[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 D_8008A774;
extern s32 D_8008A778;
extern s32 D_80092150;
extern Unk84350 gSave;
extern Unk24 D_80092170[];
extern Unk931F8 D_800931F8[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7D8[][20];
extern s32 D_800E4F38[];
extern s32 D_800E4F2C[];
extern u8 D_800E4F00[][2];
extern s16 D_800E4F08[];
#ifdef VERSION_JP
extern s16 D_800E47B8[][5];
extern s16 D_800E0354_jp;
#else
extern s16 D_800E47B8[][9];
#endif
extern s16 D_800E4682;
extern s16 D_800E4850;
extern s16 D_800E4688;
extern s16 D_800E4EA4[];
extern UnkDEC90 gReflectorStats[];
#ifdef VERSION_JP
extern s16 gReflectorNames[][8];
#else
extern s16 gReflectorNames[][12];
#endif

/* US 0x800A4D80 */
void ReflectorStorage_Run(void) {
    u8 buf[100];
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 lim;
    s32 w;
    s16 g;

    if (D_8008A77A != 0) {
        func_800168F4(D_8009D950, 0x80160000);
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        func_8001AE4C(1, 1, 0x240, 0x100, 0x1000000, 0xC8, 0x30, 0x68, 0x68, 0, 0x80, 0x2C0, 0x1F4);
        D_8010D230[2] = 1;
        D_8010D1F8[3] = 0;
        D_8008A77A = 0;
    }
    if (D_8010D1F8[3] == 0) {
        if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (++D_8010D230[4] >= 3) {
                D_8010D230[4] = 0;
            }
            D_8010D230[2] = 1;
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (--D_8010D230[4] < 0) {
                D_8010D230[4] = 2;
            }
            D_8010D230[2] = 1;
        }
    }
    D_8010D230[0] = D_8010D230[D_8010D230[4] * 2 + 8];
    D_8010D230[1] = D_8010D230[D_8010D230[4] * 2 + 9];
    D_8010D230[3] = 0;
    for (i = D_800E4F38[D_8010D230[4]]; i < D_800E4F38[D_8010D230[4]] + D_800E4F2C[D_8010D230[4]]; i++) {
        if (gSave.unk29D[i] != 0) {
            buf[D_8010D230[3]] = i;
            D_8010D230[3]++;
        }
    }
    switch (D_8010D1F8[3]) {
    case 0:
        if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8008A778 = 0x10002;
            break;
        }
        if (D_8010D230[3] != 0) {
            s32 t;

            func_80019540(8, gPadRepeat, D_8010D230[3], &D_8010D230[0], &D_8010D230[1]);
            t = D_8010D230[0] + D_8010D230[1];
            if (D_8010D230[6] != t) {
                D_8010D230[2] = 1;
                D_8010D230[6] = t;
            }
            D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
            D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
            if (gPadPressed & SM_PAD_OK) {
                if (D_8010D230[2] == 0) {
                    Snd_PlaySe(1);
                    D_8010D1F8[3]++;
                    break;
                }
            } else if (D_8010D230[2] == 0) {
                break;
            }
            func_8001AD7C(buf[D_8010D230[0] + D_8010D230[1]] >> 1, 0x240, 0x180, 0x2C0, 0x1F4);
            D_8010D230[2] = 0;
        }
        break;
    case 1:
        if (gPadPressed & 0x5000) {
            Snd_PlaySe(0);
            D_8010D230[7]++;
        }
        D_8010D230[7] &= 1;
        func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0x80, 0x68, 0x40, 0x18, 0x80, 0x70, 0x380, 0x1E9);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0x80, 0x89, 0x40, 0x18, 0xC0, 0x70, 0x380, 0x1E9);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x78, 0x48, 0x50, 0x18, 0x60, 0x38, 0x390, 0x1E5);
        for (i = 0; i < 2; i++) {
            if (i == D_8010D230[7]) {
                D_80092170[4].unk12 = 0x1E5;
            } else {
                D_80092170[4].unk12 = 0x1E6;
            }
            D_80092170[4].unk6 = i * 0x20 - 0x10;
            func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        }
        if (gPadPressed & SM_PAD_OK) {
            if (D_8010D230[7] == 0) {
                D_8010D1F8[3] = 2;
            } else {
                Snd_PlaySe(1);
                func_800BF980();
                Menu_ResetChoiceBox(0);
                D_8010D230[5] = 1;
                D_8010D1F8[3] = RS_SELL;
                i = buf[D_8010D230[0] + D_8010D230[1]];
                D_8010D230[14] = gReflectorStats[i].unk0 / 4;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D1F8[3] = 0;
        }
        break;
    case 2:
#ifdef VERSION_JP
        /* JP swaps at once, with no confirm dialog. One copy of the refusal
         * for each failed test, as in src/job/sm/800A32D4.c. */
        if (gSave.unk320 == 0) {
            Snd_PlaySe(4);
            D_8010D1F8[3] = 100;
            break;
        }
        if (gSave.unk323 == 0) {
            Snd_PlaySe(4);
            D_8010D1F8[3] = 100;
            break;
        }
        if (gSave.unk348 < 3) {
            i = buf[D_8010D230[0] + D_8010D230[1]];
            if (gSave.unk348 < 2) {
                if (i >= D_800E4F38[1]) {
                    Snd_PlaySe(4);
                    D_8010D1F8[3] = 100;
                    break;
                }
            } else {
                if (i >= D_800E4F38[2]) {
                    Snd_PlaySe(4);
                    D_8010D1F8[3] = 100;
                    break;
                }
            }
        }
        Snd_PlaySe(10);
#else
        if (gSave.unk320 != 0 && gSave.unk323 != 0) {
            s32 c;

            if (gSave.unk348 >= 3) {
                goto ok;
            }
            i = buf[D_8010D230[0] + D_8010D230[1]];
            if (gSave.unk348 < 2) {
                c = i < D_800E4F38[1];
            } else {
                c = i < D_800E4F38[2];
            }
            if (c != 0) {
                goto ok;
            }
        }
        Snd_PlaySe(4);
        D_8010D1F8[3] = 4;
        break;
    ok:
        Snd_PlaySe(10);
        D_8010D1F8[3] = 3;
        break;
    case 3:
        func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0x70, 0x6C, 0x60, 0x10, 0x48, 0xE0, 0x380, 0x1E9);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x60, 0x18, 0, 0x38, 0x390, 0x1E5);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        if (gPadPressed & 0xF0F0)
#endif
        {
            s32 m;
            s32 c;

            m = D_8010D230[3];
            if (gSave.unk395 < 78) {
                i = gSave.unk395;
                if (gSave.unk29D[i] == 0) {
                    c = 0;
                    for (j = 0; j < 2; j++) {
                        if (i >= D_800E4F38[j + 1]) {
                            c++;
                        }
                    }
                    if (D_8010D230[4] == c) {
                        m++;
                    }
                }
                gSave.unk29D[i]++;
            }
            i = buf[D_8010D230[0] + D_8010D230[1]];
            gSave.unk395 = i;
            if (--gSave.unk29D[i] < 2) {
                m--;
            }
            if (m < D_8010D230[3] && m > 0) {
                c = D_8010D230[3] - 1;
                if (D_8010D230[0] + D_8010D230[1] >= c) {
                    if (D_8010D230[1] > 0) {
                        D_8010D230[1]--;
                    } else {
                        D_8010D230[0]--;
                    }
                } else if (D_8010D230[1] + 7 >= c) {
                    if (D_8010D230[1] > 0) {
                        D_8010D230[1]--;
                    }
                }
            }
            D_8010D230[2] = 1;
            D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
            D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
            D_8010D1F8[3] = 100;
        }
        break;
#ifndef VERSION_JP
    case 4:
        func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0x74, 0x6C, 0x58, 0x10, 0xA8, 0xE0, 0x380, 0x1E9);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x60, 0x18, 0, 0x38, 0x390, 0x1E5);
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 2);
        if (gPadPressed & 0xF0F0) {
            D_8010D1F8[3] = 100;
        }
        break;
#endif
    case RS_SELL:
        if (gPadPressed & 0x5000) {
            Snd_PlaySe(0);
            D_8010D230[5]++;
        } else {
            if (D_80092150 != 0) {
                if (gPadPressed & SM_PAD_OK) {
                    if (D_8010D230[5] == 0) {
                        Snd_PlaySe(9);
                        i = buf[D_8010D230[0] + D_8010D230[1]];
                        if (--gSave.unk29D[i] == 0) {
                            s32 c;

                            c = D_8010D230[3] - 1;
                            if (c > 0) {
                                if (D_8010D230[0] + D_8010D230[1] >= c) {
                                    if (D_8010D230[1] > 0) {
                                        D_8010D230[1]--;
                                    } else {
                                        D_8010D230[0]--;
                                    }
                                } else if (D_8010D230[1] + 7 >= c) {
                                    if (D_8010D230[1] > 0) {
                                        D_8010D230[1]--;
                                    }
                                }
                            }
                        }
                        D_8010D230[2] = 1;
                        D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
                        D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
                        gSave.unk224 += D_8010D230[14];
                        if (gSave.unk224 > 99999999) {
                            gSave.unk224 = 99999999;
                        }
                        D_8010D1F8[3] = 100;
                    } else {
                        Snd_PlaySe(1);
                        D_8010D1F8[3] = 1;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    D_8010D1F8[3] = 1;
                }
            }
            D_8010D230[5] &= 1;
        }
        Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
#ifdef VERSION_JP
        func_800BF5CC(D_8010D230[14], 0x48, 0xB0, 4);
#else
        func_800BF5CC(D_8010D230[14], 0x18, 0xD0, 4);
#endif
        func_800BF9AC(D_800E4EA4, 8, 0xB0);
        break;
    default:
        D_8010D1F8[3] = 0;
        break;
    }
    if (D_8010D230[3] != 0) {
        n = 8;
        if (D_8010D230[3] - D_8010D230[1] < 9) {
            n = D_8010D230[3] - D_8010D230[1];
        }
        for (j = D_8010D230[1]; j < D_8010D230[1] + n; j++) {
            if (buf[j] & 1) {
                Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            }
            /* REFACTOR(weight): a loop that runs once. Its notes raise the
             * loop depth of the name loop and its preheader by one, so the
             * two givs of the name loop go before k in global-alloc and take
             * s0 and s1. k then takes s2 in all its rows. The k = buf[j] in
             * it keeps the buf pointer giv before the j * 16 giv. */
            do {
                k = buf[j];
#ifdef VERSION_JP
                for (i = 0; i < 8; i++) {
                    Text_DrawGlyph(gReflectorNames[k][i], i * 12 + 0x18, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
                }
#else
                for (i = 0; i < 12; i++) {
                    Text_DrawGlyph(gReflectorNames[k][i], i * 8 + 0x18, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
                }
#endif
            } while (0);
            func_800BF5CC(gSave.unk29D[k], 0x90, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
        }
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 3);
        func_8001AF50(1, 0x50000000, -0x88, -0x50, 0x90, 0x10, 0x96, 0x32, 0);
        i = 1;
        if (D_8010D1F8[3] == 0) {
            j = (D_8008A774 * 8) & 0xFF;
            if (j & 0x80) {
                k = 0x11F - j;
            } else {
                k = j + 0x20;
            }
        } else {
            k = 0x80;
        }
        D_800931F8[i].unk6 = D_8010D230[0] * 16 - 0x50;
        D_800931F8[i].unkC = k;
        D_800931F8[i].unkD = k;
        D_800931F8[i].unkE = k;
        func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
        /* REFACTOR(weight): an empty loop; see src/job/sm/800A32D4.c. */
        do {
        } while (0);
        if (D_8010D1F8[3] != RS_SELL) {
            lim = 78;
            if (gSave.unk395 < 78) {
                lim = gSave.unk395;
            }
            w = buf[D_8010D230[0] + D_8010D230[1]];
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(D_800E47B8[3][i + 1], i * 16 + 0x10, 0xB0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(D_800E47B8[3][i + 1], i * 8 + 8, 0xB0, 3);
            }
#endif
            func_800BF5CC(gReflectorStats[w].unk4, 0x50, 0xB0, 3);
            k = gReflectorStats[w].unk4 - gReflectorStats[lim].unk4;
            g = 0x4D7;
            if (k < 0) {
                k = -k;
                g = 0x4DA;
            }
            Text_DrawGlyph(g, 0x80, 0xB0, 3);
            func_800BF5CC(k, 0x90, 0xB0, 2);
#ifdef VERSION_JP
            Text_DrawGlyph(D_800E0354_jp, 0x68, 0xB0, 3);
#else
            Text_DrawGlyph(0x54, 0x68, 0xB0, 3);
#endif
            Text_DrawGlyph(D_800E4F08[0], 0x70, 0xB0, 3);
            Text_DrawGlyph(D_800E4F08[1], 0xA0, 0xB0, 3);
#ifdef VERSION_JP
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(D_800E47B8[4][i + 1], i * 16 + 0x10, 0xC0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(D_800E47B8[4][i + 1], i * 8 + 8, 0xC0, 3);
            }
#endif
            func_800BF5CC(gReflectorStats[w].unk2, 0x50, 0xC0, 3);
            k = gReflectorStats[w].unk2 - gReflectorStats[lim].unk2;
            g = 0x4D7;
            if (k < 0) {
                k = -k;
                g = 0x4DA;
            }
            Text_DrawGlyph(g, 0x80, 0xC0, 3);
            func_800BF5CC(k, 0x90, 0xC0, 3);
            Text_DrawGlyph(D_800E4850, 0x68, 0xC0, 3);
            Text_DrawGlyph(D_800E4F08[0], 0x70, 0xC0, 3);
            Text_DrawGlyph(D_800E4F08[1], 0xA8, 0xC0, 3);
#ifdef VERSION_JP
            for (i = 0; i < 2; i++) {
                Text_DrawGlyph(D_800E47B8[5][i + 1], i * 16 + 0x10, 0xD0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(D_800E47B8[5][i + 1], i * 8 + 8, 0xD0, 3);
            }
#endif
            k = gReflectorStats[w].unk6;
            if (k < 0) {
                k = -k;
                Text_DrawGlyph(0x4DA, 0x40, 0xD0, 3);
            }
            func_800BF5CC(k, 0x48, 0xD0, 2);
            func_800BF5CC((s16)(gReflectorStats[w].unk8 / 10), 0x60, 0xD0, 1);
            k = (gReflectorStats[w].unk6 * 100 + gReflectorStats[w].unk8) - (gReflectorStats[lim].unk6 * 100 + gReflectorStats[lim].unk8);
            if (k < 0) {
                k = -k;
                g = 0x4DA;
            } else {
                g = 0x4D7;
            }
            Text_DrawGlyph(g, 0x80, 0xD0, 3);
            func_800BF5CC(k / 100, 0x90, 0xD0, 2);
            func_800BF5CC(k % 100 / 10, 0xA8, 0xD0, 1);
            Text_DrawGlyph(D_800E4682, 0x68, 0xD0, 3);
            Text_DrawGlyph(D_800E4F08[0], 0x70, 0xD0, 3);
            Text_DrawGlyph(D_800E4F08[1], 0xB0, 0xD0, 3);
            Text_DrawGlyph(0x5A8, 0x58, 0xD0, 3);
            Text_DrawGlyph(0x5A8, 0xA0, 0xD0, 3);
#ifdef VERSION_JP
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(D_800E4F08[i + 2], i * 16 + 0xC0, 0xD0, 3);
            }
            func_800BF5CC(gReflectorStats[w].unk0 / 4, 0xF8, 0xD0, 4);
            Text_DrawGlyph(D_800E4688, 0x118, 0xD0, 3);
#else
            for (i = 0; i < 5; i++) {
                Text_DrawGlyph(D_800E4F08[i + 2], i * 8 + 0xB8, 0xD0, 3);
            }
            func_800BF5CC(gReflectorStats[w].unk0 / 4, 0xF0, 0xD0, 4);
            Text_DrawGlyph(D_800E4688, 0x110, 0xD0, 3);
#endif
        }
    }
    func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0xE4, 0x10, 0x40, 0x18, 0x40, 0x70, 0x380, 0x1E9);
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 3);
    i = gSave.unk224;
    if (i > 999999) {
        i = 999999;
    }
    func_800BF5CC(i, 0xE8, 0x10, 6);
    func_8001AE4C(4, 0, 0x312, 0x100, 0, 0x118, 0x10, 8, 0x10, 0xF8, 0xA0, 0x380, 0x1E4);
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 3);
    func_8001AE4C(3, 0, 0x300, 0x100, 0, 0x38, 0x18, 0x48, 0x10, 0x90, 0x80, 0x380, 0x1E4);
    func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(3, 0, 0x300, 0x100, 0, 0x78, 0x18, 0x10, 0x10, D_800E4F00[D_8010D230[4]][0],
                  D_800E4F00[D_8010D230[4]][1], 0x380, 0x1E4);
    func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x38, 0x18, 0x50, 0x10, 0xB0, 0x38, 0x390, 0x1E5);
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    i = D_8008A774 & 8;
    if (i == 0) {
        func_8001AE4C(3, 0, 0x300, 0x100, 0, 0x28, 0x1C, 8, 8, 0xD8, 0x80, 0x380, 0x1E4);
        func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
        func_8001AE4C(3, 0, 0x300, 0x100, 0, 0x90, 0x1C, 8, 8, 0xD8, 0x88, 0x380, 0x1E4);
        func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
    }
    func_8001AF50(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[0], D_8005AC58[D_800972FC], 4);
    func_8001AF50(2, 0x60000000, 0x28, -0x48, 0x68, 0x68, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[2], D_8005AC58[D_800972FC], 4);
    func_8001AF50(3, 0x60000000, -0x90, -0x58, 0xA0, 0x88, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[3], D_8005AC58[D_800972FC], 4);
    func_8001AF50(3, 0x60000000, 0x45, -0x67, 0x3E, 0xE, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[3], D_8005AC58[D_800972FC], 4);
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092170[8 + i], D_8008A7D8[D_800972FC], 1);
    }
}
