#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800187F4(s32 arg0);
void func_800168F4(void *arg0, s32 arg1);
void func_800197AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);
void func_8001A7B8(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80016AE0(s32 arg0, s32 arg1, s32 arg2);
void func_8001AC08(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80046C6C(s32 arg0);
void Snd_PlaySe(s32 arg0);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035440(Unk24 *arg0, void *arg1, s32 arg2);
s32 Rng_Range(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
void Menu_ResetChoiceBox(s32 arg0);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
s32 func_800340D0(s32 arg0);
void func_8004A140();
void func_8001B324(s32 *arg0, s32 *arg1);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
/* Functions in this overlay. */
void func_800BF980(void);
void func_800BFAE4(s32 arg0);
void func_800BFB7C(s32 arg0);
void func_800BFC08(s32 arg0);
s32 func_800BFCCC(s32 arg0, s32 arg1);
void func_800BBD68(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

typedef struct {
    s16 unk0;
    s16 unk2;
} UnkA778;

/* The dragon record, 0x82 bytes. The names are the offsets. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ u8 pad4[0x14]; /* JP names are shorter: the fields after
                                 this are 0x10 lower */
#else
    /* 0x04 */ u8 pad4[0x24];
#endif
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 pad2C[0x26];
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 pad5F[0x10];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ u8 unk72;
    /* 0x73 */ u8 unk73;
    /* 0x74 */ u8 unk74;
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76;
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 unk78;
    /* 0x79 */ u8 unk79;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ s16 unk80;
} Rec;

#ifdef VERSION_JP
/* The JP save block, 0xD80 bytes. */
typedef struct {
    /* 0x000 */ u8 pad0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 pad228[0x310 - 0x218];
    /* 0x310 */ Rec rec;
    /* 0x382 */ u8 pad3A2[0xB20 - 0x382];
    /* 0xB20 */ u16 unkC50;
    /* 0xB22 */ u8 padC52[0xD80 - 0xB22];
} SaveBlk;
#else
typedef struct {
    /* 0x000 */ u8 pad0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 pad228[0x320 - 0x228];
    /* 0x320 */ Rec rec;
    /* 0x3A2 */ u8 pad3A2[0xC50 - 0x3A2];
    /* 0xC50 */ u16 unkC50;
    /* 0xC52 */ u8 padC52[0x1000 - 0xC52];
} SaveBlk;
#endif

extern UnkA778 D_8008A778;
extern s16 D_8008A756;
extern Unk24 D_80092078;
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern s32 D_80092150;
extern s32 D_8010D1F8[];
extern s32 D_8010D1FC;
extern s32 D_8010D200;
extern s32 D_8010D204;
extern s32 D_8010D230[];
extern s32 D_8010D234;
extern s32 D_8010D238;
extern s32 D_8010D23C;
extern s32 D_8010D240;
extern s32 D_8010D244;
extern s32 gPadPaused;
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern SaveBlk gSave[];
extern s32 gBattleCtx[];
extern s16 gBattleSetup[];
extern u8 D_800884C0;
/* An array here, so the store is MEM_IN_STRUCT and sched1 keeps it after
   the gBattleCtx stores. Other files declare it as a pair of s16. */
extern s32 gStoryState[];

extern u8 D_8009DF50[];
extern u8 D_8009DF5C[];
extern char D_8009DE64[];
extern char D_8009DE6C[];
extern char D_8009DF68[];
extern char D_8009DF6C[];
extern s32 D_800E48DC;
extern s32 D_800E48FC;
extern u8 D_800E4694[][6];
extern u8 gWeaponStats[][12];
extern u8 gReflectorStats[][12];
extern s32 D_800E4F20[];
extern s32 D_800E4F38[];
extern u8 D_800E46DC[][6];
extern s16 D_800F0C26;
extern u16 D_800F37BC[];
extern u16 *D_800F4C28[];
extern s8 D_800F4C68[][2];
extern u16 D_800F4C88[];
extern u16 D_800F4D20[];
extern u16 D_800F4DB8[];
extern u16 *D_800F5194[];
extern u16 *D_800F55B8[];
extern u16 *D_800F6644[];
extern u16 D_800F6668[];
extern u16 *D_800F6D44[];
extern u8 D_800F6D64[][4];
extern u8 D_800F6D70[][4];
extern u8 D_800F6D7C[][4];
extern s16 D_800F6DA4[][4];
#ifdef VERSION_JP
extern u16 D_800F66DC[4][13];
#else
extern u16 D_800F66DC[4][19];
#endif
extern s32 gTrainingFees[];

#define S D_8010D1F8
#define W D_8010D230
#define TAIL() func_80035440(&D_80092078, D_8005AC58[D_800972FC], 4)

#ifdef VERSION_JP
#define TR_UNPAUSED 1
#define TR_COUNT W[3]
/* JP gives text 2 of some tables another colour. */
#define TR_TEXT2(n, c) \
    if ((n) == 2) { ta = -1; col = (c); } else { ta = -1; col = ta; } \
    Dlg_DrawText(tx, 8, 0xB0, ta, col)
/* The result lines: JP rows are 13 glyphs, the number is at glyph 6,
   and the digit glyphs start at 0x21. */
#define TR_ROW 13
#define TR_NUM 6
#define TR_BLANK 0x2710
#define TR_DIGIT 0x21
/* The colour of the closing line: JP has one for line 5 and one for 7. */
#define TR_LAST_COLOR(c) \
    c = -1; \
    if (D_8010D234 == 5) { \
        c = 0; \
    } \
    if (D_8010D234 == 7) { \
        c = 15; \
    }
#else
#define TR_LAST_COLOR(c) c = D_8010D234 == 7 ? 0x26 : -1
#define TR_UNPAUSED (gPadPaused == 0)
#define TR_COUNT D_8010D23C
#define TR_ROW 19
#define TR_NUM 9
#define TR_BLANK 0xFA0
#define TR_DIGIT 0x5B6
#endif

/* US 0x800B8EF0, JP 0x800B6C74 */
void Training_Run(void) {
    s32 it;
    s32 i;
    s32 cls;
    s32 *rp;
    u16 *tx;
    s32 q;
    s32 ta;
    s32 j;
    s32 k;
    s32 col;
    u16 buf[4][TR_ROW];
    s32 digits[8];

    if (D_8008A778.unk2 != 0) {
        func_800187F4(8);
        func_800168F4(D_8009DF50, 0x80160000);
        for (it = 0; it < 15; it++) {
            W[it] = 0;
        }
        func_800197AC(0, 0xAC, 0x140, 0x44);
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(6, 1, 0x240, it * 0x24 + 0x100, 0x1000000, 0x90, it * 32 + 0x10, 0x80,
                      0x20, 0, it * 32, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001ACC4(D_800E48DC);
        func_80019130(D_800E48FC);
        func_8001A7B8(0);
        D_8008A778.unk2 = 0;
    }
    switch (S[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        func_800168F4(D_8009DF5C, 0x80160000);
        for (i = 0, rp = (s32 *)0x80160000; i < 1; i++) {
            it = rp[i + 1];
            func_80016AE0(it + (s32)rp, 0x80120000, 0);
            func_8001AC08(0x80120000, D_800F6DA4[i][0], D_800F6DA4[i][1], D_800F6DA4[i][2],
                          D_800F6DA4[i][3]);
            func_80046C6C(0);
        }
        S[1]++;
    case 1:
        if (D_8008A756 == 0) {
            S[1]++;
        }
        break;
    case 2:
        W[4] = 0;
        if (gSave[0].rec.unk0 == 0) {
            W[1] = 1;
            W[4] = 1;
            if (!(gSave[0].unkC50 & 1)) {
                D_8010D200 = 0;
            } else {
                D_8010D200 = 2;
            }
        } else if (gSave[0].rec.unk3 == 0) {
            W[1] = 2;
            W[4] = 1;
            if (gSave[0].unkC50 & 1) {
                D_8010D200 = 2;
            } else {
                D_8010D200 = 0;
            }
        } else if (gSave[0].rec.unk6F >= 100 || gSave[0].rec.unk75 >= 78) {
            W[1] = 0;
            W[4] = 1;
            if (gSave[0].unkC50 & 1) {
                D_8010D200 = 2;
            } else {
                D_8010D200 = 0;
            }
        } else if ((gSave[0].unkC50 & 1) == 0) {
            W[1] = 3;
            W[4] = 0;
            D_8010D200 = 0;
        } else if (gSave[0].rec.unk2B == 0 && (gSave[0].rec.unk5E & 0x10)) {
            D_8010D200 = 4;
            W[1] = gSave[0].rec.unk2A + 12;
        } else {
            W[1] = Rng_Range(8) + 4;
            W[4] = 0;
            D_8010D200 = 2;
        }
        gSave[0].rec.unk5E &= 0xEF;
        gSave[0].unkC50 |= 1;
        S[1]++;
    case 3:
        switch (S[2]) {
        case 0:
            func_800BF980();
            S[2]++;
        case 1:
            Dlg_DrawText(D_800F37BC, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            TAIL();
            break;
        case 2:
            func_800BF980();
            S[2]++;
        case 3:
            ta = D_800F4C68[W[1]][0];
            col = D_800F4C68[W[1]][1];
            tx = D_800F4C28[W[1]];
            Dlg_DrawText(tx, 8, 0xB0, ta, col);
            func_800BFAE4(4);
            if (gDlgTextDone) {
                if (W[4] == 0) {
                    func_800BFB7C(4);
                }
                if (gPadPressed & SM_PAD_CLOSE) {
                    if (W[4] == 0) {
                        Snd_PlaySe(3);
                        D_8010D1FC = 4;
                    } else {
                        D_8010D200 = 6;
                    }
                }
            }
            TAIL();
            break;
        case 4:
            func_800BF980();
            S[2]++;
        case 5:
            ta = D_800F4C68[D_8010D234][0];
            col = D_800F4C68[D_8010D234][1];
            tx = D_800F4C28[D_8010D234];
            Dlg_DrawText(tx, 8, 0xB0, ta, col);
            func_800BFAE4(4);
            if (gDlgTextDone) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    D_8010D1FC = 4;
                }
            }
            TAIL();
            break;
        case 6:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 7:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            tx = D_800F4C28[D_8010D234];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            TAIL();
            break;
        default:
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            S[1] = 100;
            goto done;
        }
        break;
    case 4:
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_800BF980();
        D_80092170[2].unk1A = 8;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1E = 0;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0xC;
        D_80092170[3].unk1E = 0;
        D_8010D23C = 0;
        S[1]++;
    case 5:
        Dlg_DrawText(D_800F4C88, 8, 0xB0, -1, -1);
        if (gDlgTextDone) {
            for (it = 0; it < 3; it++) {
                D_80092170[2].unk1E = D_80092170[3].unk1E = func_800BFCCC(W[3], it);
                D_80092170[2].unkE = D_800F6D64[it][0];
                D_80092170[2].unkF = D_800F6D64[it][2];
                D_80092170[2].unk4 = -0x8C;
                D_80092170[2].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
                D_80092170[3].unk12 = 0x1E6;
                D_80092170[3].unk4 = -0x90;
                D_80092170[3].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
            }
            if (TR_UNPAUSED) {
                W[3]++;
            }
            if (TR_COUNT >= 10) {
                S[1]++;
            }
        }
        TAIL();
        break;
    case 6:
        D_8010D234 = 0;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1A = 0;
        D_80092170[2].unk1E = 0x1000;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0;
        D_80092170[3].unk1E = 0x1000;
        S[1]++;
    case 7:
#ifndef VERSION_JP
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
        Dlg_DrawText(D_800F4C88, 8, 0xB0, -1, -1);
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            W[1]--;
            if (W[1] < 0) {
                W[1] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            W[1]++;
            if (W[1] >= 3) {
                W[1] = 0;
            }
        }
        for (it = 0; it < 3; it++) {
            D_80092170[2].unkE = D_800F6D64[it][0];
            D_80092170[2].unkF = D_800F6D64[it][2];
            D_80092170[2].unk4 = -0x8C;
            D_80092170[2].unk6 = it * 0x18 - 0x5C;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
            if (D_8010D234 == it) {
                D_80092170[3].unk12 = 0x1E7;
            } else {
                D_80092170[3].unk12 = 0x1E6;
            }
            D_80092170[3].unk4 = -0x90;
            D_80092170[3].unk6 = it * 0x18 - 0x60;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            switch (D_8010D234) {
            case 0:
                D_8010D1FC = 12;
                break;
            case 1:
                D_8010D1FC = 8;
                break;
            case 2:
            default:
                D_8010D1FC = 10;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D1FC = 8;
        }
        TAIL();
        break;
    case 8:
        func_800BF980();
        S[2] = 0;
        S[1]++;
    case 9:
        Dlg_DrawText(D_800F4D20, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        switch (S[2]) {
        case 0:
            if (gDlgTextDone) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    S[2] = 1;
                }
            }
            break;
        case 1:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 2:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8010D1FC = 100;
            break;
        }
        TAIL();
        break;
    case 10:
        func_800BF980();
        S[1]++;
    case 11:
        Dlg_DrawText(D_800F4DB8, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (gDlgTextDone) {
            func_800BFB7C(4);
            Snd_PlaySe(3);
            if (gPadPressed & SM_PAD_CLOSE) {
                D_8010D1FC = 4;
            }
        }
        TAIL();
        break;
    case 12:
        func_800BF980();
        W[1] = 0;
        W[5] = 0;
        it = gSave[0].rec.unk28;
        if (gTrainingFees[it] <= gSave[0].unk224) {
            W[1] = it;
        } else {
            W[1] = 6;
        }
        Menu_ResetChoiceBox(0);
        S[2] = 0;
        S[1]++;
    case 13:
        tx = D_800F5194[D_8010D234];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (gDlgTextDone) {
            switch (S[2]) {
            case 0:
                S[2] = 1;
            case 1:
                if (W[1] < 6) {
                    if (D_80092150 != 0) {
                        if (gPadPressed & 0x5000) {
                            Snd_PlaySe(0);
                            W[5]++;
                        } else if (gPadPressed & SM_PAD_OK) {
                            Snd_PlaySe(1);
                            if (W[5] == 0) {
                                S[2]++;
                                it = gSave[0].rec.unk28;
                                gSave[0].unk224 -= gTrainingFees[it];
                            } else {
                                D_8010D1FC = 4;
                            }
                        } else if (gPadPressed & SM_PAD_BACK) {
                            Snd_PlaySe(4);
                            D_8010D1FC = 4;
                        }
                    }
                    W[5] &= 1;
                    Menu_DrawChoiceBox(W[5], 0, 2);
                } else {
                    if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                        Snd_PlaySe(4);
                        D_8010D1FC = 4;
                    }
                }
                break;
            case 2:
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                S[2]++;
            case 3:
                if (D_8008A756 == 0) {
                    S[2]++;
                }
                Menu_DrawChoiceBox(D_8010D244, 0, 2);
                break;
            default:
                S[1]++;
                break;
            }
        }
        TAIL();
        break;
    case 14:
        func_8001AE4C(2, 0, 0x2C0, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E9);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        D_80092170[2].unk1A = 8;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1E = 0;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0xC;
        D_80092170[3].unk1E = 0;
        D_8010D23C = 0;
        func_8001ACC4(9);
        S[2] = 0;
        S[1]++;
    case 15:
        switch (S[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            S[2]++;
        case 1:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            break;
        case 2:
            func_800BF980();
            S[2]++;
        case 3:
#ifdef VERSION_JP
            tx = D_800F55B8[D_8010D204];
            TR_TEXT2(D_8010D204, 0x10);
#else
            col = -1;
            tx = D_800F55B8[S[3]];
            Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
            func_800BFAE4(4);
            if (gDlgTextDone) {
                S[2]++;
            }
            break;
        case 4:
            D_8010D23C = 0;
            S[2]++;
        case 5:
            for (it = 0; it < 3; it++) {
                D_80092170[2].unk1E = D_80092170[3].unk1E = func_800BFCCC(W[3], it);
                D_80092170[2].unkE = D_800F6D70[it][0];
                D_80092170[2].unkF = D_800F6D70[it][2];
                D_80092170[2].unk4 = -0x8C;
                D_80092170[2].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
                D_80092170[3].unk12 = 0x1E6;
                D_80092170[3].unk4 = -0x90;
                D_80092170[3].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
            }
            if (TR_UNPAUSED) {
                W[3]++;
            }
            if (TR_COUNT >= 10) {
                S[1]++;
            }
#ifdef VERSION_JP
            tx = D_800F55B8[D_8010D204];
            TR_TEXT2(D_8010D204, 0x10);
#else
            col = -1;
            tx = D_800F55B8[D_8010D204];
            Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
#ifndef VERSION_JP
            func_800BFAE4(4);
#endif
            break;
        default:
            S[1] = 0x10;
            break;
        }
        TAIL();
        break;
    case 16:
        D_80092170[2].unk1E = 0x1000;
        D_80092170[3].unk1E = 0x1000;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1A = 0;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0;
        W[4] = 0;
        W[1] = S[3];
        S[1]++;
    case 17:
#ifndef VERSION_JP
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x8A, 0x38, 0x10, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
        if (gPadRepeat & 0x1000) {
            func_800BF980();
            Snd_PlaySe(0);
            W[1]--;
            if (W[1] < 0) {
                W[1] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            func_800BF980();
            Snd_PlaySe(0);
            W[1]++;
            if (W[1] >= 3) {
                W[1] = 0;
            }
        }
        for (it = 0; it < 3; it++) {
            D_80092170[2].unkE = D_800F6D70[it][0];
            D_80092170[2].unkF = D_800F6D70[it][2];
            D_80092170[2].unk4 = -0x8C;
            D_80092170[2].unk6 = it * 0x18 - 0x5C;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
            if (D_8010D234 == it) {
                D_80092170[3].unk12 = 0x1E7;
            } else {
                D_80092170[3].unk12 = 0x1E6;
            }
            D_80092170[3].unk4 = -0x90;
            D_80092170[3].unk6 = it * 0x18 - 0x60;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        }
#ifdef VERSION_JP
        tx = D_800F55B8[D_8010D234];
        TR_TEXT2(D_8010D234, 0x10);
#else
        col = -1;
        tx = D_800F55B8[W[1]];
        Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
#ifndef VERSION_JP
        func_800BFAE4(4);
#endif
        if (gDlgTextDone) {
#ifndef VERSION_JP
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x9A, 0x38, 0x10, 0xB8, 0xB0, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                switch (W[1]) {
                case 0:
                    S[1] = 0x12;
                    S[3] = 0;
                    for (i = 1, rp = (s32 *)0x80160000; i < 5; i++) {
                        it = rp[i + 1];
                        func_80016AE0(it + (s32)rp, 0x80120000, 0);
                        func_8001AC08(0x80120000, D_800F6DA4[i][0], D_800F6DA4[i][1],
                                      D_800F6DA4[i][2], D_800F6DA4[i][3]);
                        func_80046C6C(0);
                    }
                    break;
                case 1:
                    S[1] = 0x12;
                    S[3] = 1;
                    for (i = 5, rp = (s32 *)0x80160000; i < 9; i++) {
                        it = rp[i + 1];
                        func_80016AE0(it + (s32)rp, 0x80120000, 0);
                        func_8001AC08(0x80120000, D_800F6DA4[i][0], D_800F6DA4[i][1],
                                      D_800F6DA4[i][2], D_800F6DA4[i][3]);
                        func_80046C6C(0);
                    }
                    break;
                case 2:
                default:
                    S[1] = 0x12;
                    S[3] = 2;
                    break;
                }
            }
        }
        TAIL();
        break;
    case 18:
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_800BF980();
        D_80092170[2].unk1A = 8;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1E = 0;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0xC;
        D_80092170[3].unk1E = 0;
        D_8010D23C = 0;
        S[1]++;
    case 19:
        tx = D_800F6644[D_8010D204];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (gDlgTextDone) {
            for (it = 0; it < 3; it++) {
                D_80092170[2].unk1E = D_80092170[3].unk1E = func_800BFCCC(W[3], it);
                D_80092170[2].unkE = D_800F6D7C[it][0];
                D_80092170[2].unkF = D_800F6D7C[it][2];
                D_80092170[2].unk4 = -0x8C;
                D_80092170[2].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
                D_80092170[3].unk12 = 0x1E6;
                D_80092170[3].unk4 = -0x90;
                D_80092170[3].unk6 = it * 0x18 - 0x54;
                func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
            }
            if (TR_UNPAUSED) {
                W[3]++;
            }
            if (W[4] >= 0x400) {
                W[4] = 0x400;
            } else {
                W[4] = (W[4] + 0x40) & 0xFFF;
            }
            if (W[3] >= 10 && W[4] >= 0x400) {
                S[1]++;
            }
        }
        it = (func_800340D0(D_8010D240) * 200) >> 12;
        func_800BBD68(D_8010D204, 200 - it, 0);
        TAIL();
        break;
    case 20:
        D_8010D234 = 0;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1A = 0;
        D_80092170[2].unk1E = 0x1000;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0;
        D_80092170[3].unk1E = 0x1000;
        S[1]++;
    case 21:
#ifndef VERSION_JP
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
        tx = D_800F6644[D_8010D204];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            W[1]--;
            if (W[1] < 0) {
                W[1] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            W[1]++;
            if (W[1] >= 3) {
                W[1] = 0;
            }
        }
        for (it = 0; it < 3; it++) {
            D_80092170[2].unkE = D_800F6D7C[it][0];
            D_80092170[2].unkF = D_800F6D7C[it][2];
            D_80092170[2].unk4 = -0x8C;
            D_80092170[2].unk6 = it * 0x18 - 0x5C;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
            if (D_8010D234 == it) {
                D_80092170[3].unk12 = 0x1E7;
            } else {
                D_80092170[3].unk12 = 0x1E6;
            }
            D_80092170[3].unk4 = -0x90;
            D_80092170[3].unk6 = it * 0x18 - 0x60;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            switch (D_8010D234) {
            case 0:
                D_8010D1FC = 0x1A;
                break;
            case 1:
                D_8010D1FC = 0x16;
                break;
            case 2:
            default:
                D_8010D1FC = 0x18;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D1FC = 0x16;
        }
        func_800BBD68(D_8010D204, 0, 0);
        TAIL();
        break;
    case 22:
        func_800BF980();
        S[2] = 0;
        D_8010D240 = 0x400;
        S[1]++;
    case 23:
        tx = D_800F6644[S[3] + 3];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (S[2] == 0) {
            if (gDlgTextDone) {
                func_800BFB7C(4);
                if (D_8010D240 > 0) {
                    goto dec;
                }
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
        } else {
            S[1] = 14;
        }
        if (W[4] <= 0) {
            W[4] = 0;
        } else {
        dec:
            W[4] = (W[4] - 0x40) & 0xFFF;
        }
        it = (func_800340D0(D_8010D240) * 200) >> 12;
        func_800BBD68(D_8010D204, 200 - it, 0);
        TAIL();
        break;
    case 24:
        func_800BF980();
        S[1]++;
    case 25:
#ifdef VERSION_JP
        tx = D_800F6644[D_8010D204 + 6];
        TR_TEXT2(D_8010D204, 0);
#else
        col = -1;
        tx = D_800F6644[S[3] + 6];
        Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
        func_800BFAE4(4);
        if (gDlgTextDone) {
            func_800BFB7C(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                S[1] = 0x12;
            }
        }
        func_800BBD68(D_8010D204, 0, 0);
        TAIL();
        break;
    case 26:
        S[2] = 0;
        S[1]++;
    case 27:
        switch (S[2]) {
        case 0:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            if (S[3] == 2) {
                func_8001A840(1, 0, 0x10E, 0x1E);
            }
            S[2]++;
        case 1:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            break;
        default:
            S[1]++;
            break;
        }
        func_800BBD68(D_8010D204, 0, 0);
        break;
    case 28:
        S[1]++;
    case 29:
        switch (D_8010D204) {
        case 0:
            *(s32 *)&D_8008A778 = 0x10010;
            break;
        case 1:
            *(s32 *)&D_8008A778 = 0x10011;
            break;
        case 2:
            gSave[0].rec.unk7C = gSave[0].rec.unk1;
            gSave[0].rec.unk7E = D_800E4694[gSave[0].rec.unk29][gSave[0].rec.unk28];
            gSave[0].rec.unk70 = gWeaponStats[gSave[0].rec.unk6F][2];
            gSave[0].rec.unk72 = gWeaponStats[gSave[0].rec.unk6F][4];
            cls = 0;
            for (j = 1; j < 3; j++) {
                if (gSave[0].rec.unk6F >= D_800E4F20[j]) {
                    cls++;
                }
            }
            func_8004A140(D_8009DE64, cls);
            j = gSave[0].rec.unk75;
            gSave[0].rec.unk73 = cls;
            gSave[0].rec.unk74 = gWeaponStats[gSave[0].rec.unk6F][10];
            gSave[0].rec.unk76 = gReflectorStats[gSave[0].rec.unk75][2];
            do { /* REFACTOR(layout) */
                gSave[0].rec.unk78 = gReflectorStats[gSave[0].rec.unk75][4];
                cls = 0;
            } while (0);
            for (k = 1; k < 3; k++) {
                if (j >= D_800E4F38[k]) {
                    cls++;
                }
            }
            func_8004A140(D_8009DE6C, cls);
            gSave[0].rec.unk79 = cls;
            gSave[0].rec.unk7A = gReflectorStats[gSave[0].rec.unk75][10];
            gSave[1].rec = gSave[0].rec;
            gBattleSetup[0] = 1;
            gBattleSetup[1] = 1;
            ((u8 *)gBattleSetup)[6] = 3;
            gBattleSetup[2] = 0;
            gBattleSetup[4] = 0;
            gBattleSetup[5] = 0;
            gBattleCtx[0] = 0x1000F;
            gBattleCtx[1] = 30;
            gBattleCtx[2] = 4;
            gBattleCtx[3] = 3;
            D_800884C0 = 1;
            gBattleCtx[5] = 0;
            gBattleCtx[6] = 0;
            gBattleCtx[8] = 0;
            gBattleCtx[7] = 0;
            gBattleCtx[9] = 0;
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            gStoryState[0] = 0x10009;
            D_8010D1FC = 30;
            gBattleCtx[4] = D_800F0C26;
            break;
        }
        break;
    case 30:
        if (gSave[0].rec.unk0 == 1 && D_800E46DC[gSave[0].rec.unk29 % 3][gSave[0].rec.unk28] != 6) {
            func_8004A140(D_8009DF68);
            Dragon_ApplyGrowth(1, 0, 0, 1, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        } else {
            func_8004A140(D_8009DF6C);
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
        }
        func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001ACC4(5);
        S[2] = 0;
        S[1]++;
    case 31:
        switch (S[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            S[2]++;
        case 1:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            break;
        case 2:
            func_800BF980();
            S[2]++;
        case 3:
            Dlg_DrawText(D_800F6668, 8, 0xB0, -1, -1);
            if (gDlgTextDone) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            break;
        case 4:
            func_800BF980();
            W[10] = ((gSave[0].rec.unk56 * 100 + gSave[0].rec.unk58) * gBattleCtx[11]) / 100;
            q = (gSave[0].rec.unk52 * 100 + gSave[0].rec.unk54) * gBattleCtx[10] * 15 / 10;
            W[12] = q / 100;
            W[11] = ((gSave[0].rec.unk5A * 100 + gSave[0].rec.unk5C) * gBattleCtx[12]) / 100;
            S[2]++;
        case 5:
            for (i = 0; i < 4; i++) {
                for (it = 0; it < TR_ROW; it++) {
                    buf[i][it] = D_800F66DC[i][it];
                }
            }
            {
                s32 *pi = &it;
                s32 *w = W;
                s32 *pd = digits;
                s32 x;
                it = w[10];
                func_8001B324(pi, pd);
                i = digits[6];
                x = TR_BLANK;
                if (i != 0) {
                    x = i + TR_DIGIT;
                }
                buf[0][TR_NUM] = x;
                buf[0][TR_NUM + 1] = (u16)digits[7] + TR_DIGIT;
                it = w[11];
                func_8001B324(pi, pd);
                i = digits[6];
                x = TR_BLANK;
                if (i != 0) {
                    x = i + TR_DIGIT;
                }
                buf[1][TR_NUM] = x;
                buf[1][TR_NUM + 1] = (u16)digits[7] + TR_DIGIT;
                it = w[12];
                func_8001B324(pi, pd);
                i = digits[6];
                x = TR_BLANK;
                if (i != 0) {
                    x = i + TR_DIGIT;
                }
                buf[2][TR_NUM] = x;
                buf[2][TR_NUM + 1] = (u16)digits[7] + TR_DIGIT;
            }
            Dlg_DrawText(buf, 8, 0xB0, -1, -1);
            if (gDlgTextDone) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            break;
        case 6:
            func_800BF980();
            D_8010D234 = Rng_Range(8);
            S[2]++;
        case 7:
            TR_LAST_COLOR(col);
            tx = D_800F6D44[D_8010D234];
            Dlg_DrawText(tx, 8, 0xB0, -1, col);
            func_800BFAE4(4);
            if (gDlgTextDone) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    S[2]++;
                }
            }
            break;
        case 8:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 9:
            if (D_8008A756 == 0) {
                S[2]++;
            }
            TR_LAST_COLOR(col);
            tx = D_800F6D44[D_8010D234];
            Dlg_DrawText(tx, 8, 0xB0, -1, col);
            break;
        default:
            S[1] = 100;
            break;
        }
        TAIL();
        break;
    default:
        S[0] = 6;
        *(s32 *)&D_8008A778 = 0x10001;
        break;
    }
done:
    func_800BFC08(0);
    func_800193DC(-8, -0x68, D_8010D238, 0x38);
    for (it = 0; it < 2; it++) {
        func_80035610(&D_80092290[it], D_8008A7D8[D_800972FC], 1);
    }
}
