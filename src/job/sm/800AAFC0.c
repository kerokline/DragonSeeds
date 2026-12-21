#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800187F4(s32 arg0);
void func_800168F4(char *name, s32 dst);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_800197AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8001ACC4(s32 arg0);
void func_80019130(s32 arg0);
void func_8001A7B8(s16 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void Snd_PlaySe(s32 arg0);
s32 Rng_Range(s32 arg0);
s32 Gear_Level(s32 arg0, s32 arg1);
s32 Wager_PickGear(s32 arg0, s32 arg1);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Menu_ResetChoiceBox(s32 arg0);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
/* Functions in this overlay. */
void func_800BF980(void);
void func_800BFAE4(s32 arg0);
void func_800BFB7C(s32 arg0);
void func_800BFC08(s32 arg0);
s32 func_800BFCCC(s32 arg0, s32 arg1);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800BCA04(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_DrawText(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

typedef struct { u8 b0, b1, b2, b3; } S4;

/* A dragon record, 0x80 bytes. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ u8 pad4[0x14]; /* JP names are shorter: the fields after
                                 this are 0x10 lower, and the record is 0x70 */
#else
    /* 0x04 */ u8 pad4[0x24];
#endif
    /* 0x28 */ union { u32 w; struct { u8 a, b, c, d; } b; } u28;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u16 unk2E;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u8 pad34[6];
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 pad3E[8];
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u8 pad4A[0x16];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 pad61;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 pad66[9];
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
} Rec;

#ifdef VERSION_JP
/* The JP save block, 0xD80 bytes. The dragon record 0 is at 0x310. */
typedef struct {
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x310 - 0x218];
    /* 0x310 */ Rec rec;
    /* 0x380 */ u8 unk3A0[0xB1C - 0x380];
    /* 0xB1C */ union { u32 w; struct { u16 lo, hi; } h; } c4c;
    /* 0xB20 */ u8 unkC50[0xD80 - 0xB20];
} Save;
#else
/* A save block, 0x1000 bytes. The dragon record 0 is at 0x320. */
typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x320 - 0x228];
    /* 0x320 */ Rec rec;
    /* 0x3A0 */ u8 unk3A0[0xC4C - 0x3A0];
    /* 0xC4C */ union { u32 w; struct { u16 lo, hi; } h; } c4c;
    /* 0xC50 */ u8 unkC50[0x1000 - 0xC50];
} Save;
#endif

/* A weapon or reflector row, 12 bytes. */
typedef struct {
    u8 unk0[2];
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5[5];
    u8 unkA;
    u8 unkB;
} Gear;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
} BSetup;

extern s16 D_8008A77A;
extern char D_8009DBEC[];
extern s32 D_8010D230[];
extern s32 D_8010D234;
extern s32 D_8010D238;
extern s32 D_8010D23C;
extern s32 D_8010D240;
extern s32 D_8010D244;
extern s32 D_8010D1F8[];
extern s32 D_8010D1FC;
extern s32 D_8010D200;
extern s32 D_8010D204;
extern s32 D_800E48CC;
extern s32 D_800E48EC;
extern s32 D_800E4924[];
extern S4 gWagerOpponents[];
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextDone;
extern s16 D_8008A756;
extern s32 D_8008A774;
extern s32 D_8008A778;
extern s32 D_8008A9A4;
extern s32 D_8008A9A8;
extern s32 D_8008A9B0;
extern s32 D_80092150;

extern u8 D_80084698;
extern s16 D_800856D2;
extern u8 D_800884C0;
extern Unk24 D_80092170[];
extern Unk24 D_80092194[];
extern Unk24 D_80092200[];
extern Unk24 D_80092290[];
extern u8 D_80092078[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern s32 D_800E6B90[];
extern u16 D_800EA2EC[];
extern u16 D_800EA384[];
extern u16 D_800E6BCC[];
extern u8 D_800EA890[];
extern s32 D_800EA89C[][2];
extern u8 D_800EA8B4[];
#ifdef VERSION_JP
extern s16 D_800EA8C0[][4];
#else
extern s16 D_800EA8C0[][7];
#endif
extern s32 D_800E7844[];
extern s32 D_800E84E8[];
extern s32 D_800E918C[];
extern s32 D_800E9DE4[];
extern s32 D_800EA2D0[];
#ifdef VERSION_JP
/* JP names are 6 glyphs, and JP reads the money glyphs from a table. */
extern s16 D_800E494C[][6];
extern u16 D_800E49EC[][2];
extern s16 D_800DFA00[][8];
extern s16 D_800DDBA8[][2];
extern s16 D_800E4680[];
#define WG_UNPAUSED 1
/* JP reads the frame count as an array element, and the third bet
   through the index that the code before it tested to be 2. */
#define WG_FRAMES D_8010D230[4]
#define WG_BET2(n) D_8010D230[(n) + 11]
#else
#define WG_FRAMES D_8010D240
#define WG_BET2(n) D_8010D230[13]
extern s16 D_800E494C[][8];
extern u16 D_800E49EC[][2];
extern s16 D_800DFA00[][12];
extern s16 D_800DDBA8[][7];
extern s16 D_800E4688;
#define WG_UNPAUSED (gPadPaused == 0)
#endif
extern u8 D_800E46DC[][6];
extern u8 D_800E4694[][6];
extern Save gSave[];
extern Gear gWeaponStats[];
extern Gear gReflectorStats[];
extern BSetup gBattleSetup;
extern s32 gBattleCtx[];
/* The story state: a word, or two halves. */
typedef union {
    s32 w;
    struct { s16 unk0; s16 unk2; } s;
} StoryState;
extern StoryState gStoryState;

#define PANEL_DLG() \
    func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4)

#define MONEY_TAIL() \
    func_8001AE4C(4, 0, 0x2C0, 0x100, 0, 0xE4, 0x10, 0x40, 0x18, 0x40, 0x70, 0x380, 0x1E9); \
    func_80035610(D_80092200, D_8005AC58[D_800972FC], 3); \
    i = gSave[0].unk224; \
    if (i > 999999) { \
        i = 999999; \
    } \
    func_800BF5CC(i, 0xE8, 0x10, 6); \
    func_8001AE4C(4, 0, 0x312, 0x100, 0, 0x118, 0x10, 8, 0x10, 0xF8, 0xA0, 0x380, 0x1E4); \
    func_80035610(D_80092200, D_8005AC58[D_800972FC], 3); \
    func_80035440(D_80092078, D_8005AC58[D_800972FC], 4)

#define COUNT_UP(f) \
    gSave[0].rec.f++; \
    if ((s16)gSave[0].rec.f >= 10000) { \
        gSave[0].rec.f = 9999; \
    }

/* US 0x800AAFC0 */
void Wager_Run(void) {
    s32 i;
    s32 k;
    s32 arg;
    Save *sv;
    S4 *w;
    S4 *p;
    s32 *q;

    if (D_8008A77A != 0) {
        func_800187F4(9);
        func_800168F4(D_8009DBEC, 0x80160000);
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        func_8001AF50(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        func_800197AC(0, 0xAC, 0x140, 0x44);
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_8001AE4C(4, 1, 0x280, 0, 0x1000000, 0, 0, 0x50, 0x80, 0, 0, 0x2C0, 0x1F3);
        func_8001AE4C(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001ACC4(D_800E48CC);
        func_80019130(D_800E48EC);
        for (i = 0; i < 3; i++) {
            func_8001AD7C(D_800E4924[gWagerOpponents[i].b0], 0x280 + i * 0x40, 0, 0x2C0, i + 0x1F3);
        }
        func_8001A7B8(0);
        D_8008A77A = 0;
    }
    switch (D_8010D1F8[1]) {
    case 0:
        D_8010D230[4] = 0;
        D_8010D230[6] = 0xB0;
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8010D1F8[1]++;
    case 1:
        if (D_8010D230[6] > 0) {
            if (WG_UNPAUSED) {
                D_8010D230[6] -= 0x10;
            }
        } else {
            D_8010D230[6] = 0;
        }
        func_800BFC08(0);
        func_800193DC(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        if (WG_UNPAUSED) {
            D_8010D230[4]++;
        }
        if (D_8010D230[4] >= 0x1E) {
            D_8010D1F8[1]++;
        }
        break;
    case 2:
        D_8010D230[4] = 0;
        if (!(gSave[0].c4c.w & 0x40002) &&
            (gSave[0].rec.u28.w & 0xFFFF0000) == 0x01000000) {
            D_8010D230[1] = 0xD;
            D_8010D230[4] = 1;
            gSave[0].c4c.h.lo |= 2;
        } else if (D_800E46DC[gSave[0].rec.u28.b.b % 3][gSave[0].rec.u28.b.a] == 6) {
            D_8010D230[1] = 0xE;
            D_8010D230[4] = 1;
        } else if (!(gSave[0].c4c.h.lo & 1)) {
            if (gSave[0].rec.unk0 == 0) {
                D_8010D230[1] = 2;
                D_8010D230[4] = 1;
            } else if (gSave[0].rec.unk3 == 0) {
                D_8010D230[1] = 3;
                D_8010D230[4] = 1;
            } else if (gSave[0].rec.unk6F < 100 && gSave[0].rec.unk75 < 0x4E) {
                D_8010D234 = 0;
            } else {
                D_8010D230[1] = 1;
                D_8010D230[4] = 1;
            }
        } else {
            if (gSave[0].rec.unk0 == 0) {
                D_8010D230[1] = 6;
                D_8010D230[4] = 1;
            } else if (gSave[0].rec.unk3 == 0) {
                D_8010D230[1] = 7;
                D_8010D230[4] = 1;
            } else if (gSave[0].rec.unk6F < 100 && gSave[0].rec.unk75 < 0x4E) {
                D_8010D234 = Rng_Range(5) + 8;
            } else {
                D_8010D230[1] = 5;
                D_8010D230[4] = 1;
            }
        }
        D_8010D1F8[2] = 0;
        gSave[0].c4c.h.lo |= 1;
        D_8010D1F8[1]++;
    case 3:
        switch (D_8010D1F8[2]) {
        case 0:
            func_800BF980();
            D_8010D1F8[2]++;
        case 1:
            arg = D_800E6B90[D_8010D230[1]];
            Dlg_DrawText(arg, 8, 0xB0, -1, -1);
            PANEL_DLG();
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[1] < 4) {
                    func_800BFB7C(4);
                }
                if (gPadPressed & SM_PAD_CLOSE) {
                    if (D_8010D230[1] < 4) {
                        Snd_PlaySe(3);
                        D_8010D1F8[2]++;
                    } else if (D_8010D230[4] == 0) {
                        D_8010D200 = 0x64;
                    } else {
                        D_8010D200 = 4;
                    }
                }
            }
            break;
        case 2:
            func_800BF980();
            D_8010D230[1] += 4;
            D_8010D1F8[2]++;
        case 3:
            arg = D_800E6B90[D_8010D230[1]];
            Dlg_DrawText(arg, 8, 0xB0, -1, -1);
            PANEL_DLG();
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                if (D_8010D230[4] != 0) {
                    D_8010D1F8[2]++;
                } else {
                    D_8010D200 = 0x64;
                }
            }
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_8010D1F8[2]++;
        case 5:
            arg = D_800E6B90[D_8010D234];
            Dlg_DrawText(arg, 8, 0xB0, -1, -1);
            if (D_8008A756 == 0) {
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                D_8010D1FC = 0x64;
            }
            break;
        default:
            arg = D_800E6B90[D_8010D234];
            Dlg_DrawText(arg, 8, 0xB0, -1, -1);
            D_8010D1F8[1]++;
            break;
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 4:
        D_80092170[2].unk1A = 8;
        D_80092170[2].unk1E = 0;
        D_80092170[3].unk1A = 0xC;
        D_80092170[3].unk1E = 0;
        D_8010D23C = 0;
        D_8010D1F8[1]++;
    case 5:
        func_800BCA04(D_800EA890, 3, -1, D_8010D230[3]);
        if (WG_UNPAUSED) {
            D_8010D230[3]++;
        }
        if (D_8010D230[3] >= 10) {
            D_8010D1F8[1]++;
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D230[2], 0x38);
        break;
    case 6:
        D_8010D1F8[2] = 0;
        D_80092170[2].unk1E = 0x1000;
        D_80092170[3].unk1E = 0x1000;
        D_8010D1F8[1]++;
    case 7:
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--D_8010D1F8[2] < 0) {
                D_8010D1F8[2] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++D_8010D1F8[2] >= 3) {
                D_8010D1F8[2] = 0;
            }
        }
        func_800BCA04(D_800EA890, 3, D_8010D1F8[2], 0x1E);
        if (gPadPressed & SM_PAD_OK) {
            if (D_8010D1F8[2] == 0) {
                Snd_PlaySe(1);
                D_8010D1F8[1] = 0xC;
            }
            if (D_8010D1F8[2] == 1) {
                Snd_PlaySe(1);
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                D_8010D1F8[1] = 8;
            }
            if (D_8010D1F8[2] == 2) {
                Snd_PlaySe(1);
                D_8010D1F8[1] = 0xA;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8010D1F8[1] = 8;
        }
#ifndef VERSION_JP
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(D_80092194, D_8005AC58[D_800972FC], 2);
#endif
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        break;
    case 8:
        func_800BF980();
        D_8010D230[0] = 0;
        D_8010D1F8[1]++;
    case 9:
        Dlg_DrawText((s32)D_800EA2EC, 8, 0xB0, -1, -1);
        switch (D_8010D230[0]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                D_8010D230[0]++;
            }
            break;
        case 1:
            if (D_8008A756 == 0) {
                D_8010D230[0] = 2;
            }
            break;
        default:
            D_8010D1FC = 0x64;
            break;
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 10:
        func_800BF980();
        D_8010D1F8[1]++;
    case 11:
        Dlg_DrawText((s32)D_800EA384, 8, 0xB0, -1, -1);
        PANEL_DLG();
        func_800BFAE4(4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            D_8010D1FC = 4;
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 12:
        func_800BF980();
        D_8010D1F8[1]++;
    case 13:
        Dlg_DrawText((s32)D_800E6BCC, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            D_8010D1F8[1]++;
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 14:
        D_8010D230[3] = 0;
        D_8010D230[4] = 0;
        D_8010D230[6] = 0;
        k = gSave[0].unk224 > 1000;
        D_8010D204 = 0;
        for (i = 0; i < 3; i++) {
            D_8010D230[11 + i] = D_800EA89C[i][k];
        }
        D_8010D1F8[1]++;
    case 15:
        if (D_8010D230[6] < 0xB0) {
            D_8010D230[6] += 0x10;
        } else {
            D_8010D230[6] = 0xB0;
        }
        func_800BFC08(0);
        func_800193DC(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        for (i = 0; i < 3; i++) {
            func_8001AE4C(4, 1, 0x280 + i * 0x40, 0, 0x1000000, i * 0x50 + 0x18 + i * 16, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            D_80092170[4].unk16 = 0x80;
            D_80092170[4].unk15 = 0x80;
            D_80092170[4].unk14 = 0x80;
            D_80092170[4].unk1C = func_800BFCCC(D_8010D230[3], 0);
            func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
        }
        if (WG_UNPAUSED) {
            D_8010D230[3]++;
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x18) {
            D_8010D1F8[1]++;
        }
        break;
    case 16:
        func_800BF980();
        D_8010D1F8[1]++;
    case 17:
        if ((gPadPressed & 0x8000) && D_8010D1F8[3] > 0) {
            func_800BF980();
            Snd_PlaySe(0);
            D_8010D1F8[3]--;
        } else if ((gPadPressed & 0x2000) && D_8010D1F8[3] < 2) {
            func_800BF980();
            Snd_PlaySe(0);
            D_8010D1F8[3]++;
        }
        if (D_8010D204 == 2) {
            if ((gPadRepeat & 0x4000) && WG_BET2(D_8010D204) > 1000) {
                WG_BET2(D_8010D204) -= 1000;
                Snd_PlaySe(0x13);
            } else if ((gPadRepeat & 0x1000) && D_8010D230[D_8010D204 + 11] < 9000) {
                D_8010D230[D_8010D204 + 11] += 1000;
                Snd_PlaySe(0x13);
            }
        }
        if (gDlgTextDone != 0) {
            if (gPadPressed & SM_PAD_OK) {
                if (D_8010D230[D_8010D1F8[3] + 11] <= gSave[0].unk224) {
                    Snd_PlaySe(1);
                    D_8010D1F8[1] = 0x14;
                } else {
                    Snd_PlaySe(4);
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                D_8010D1FC = 0x12;
            }
        }
        func_800BF5CC(D_8010D230[D_8010D1F8[3] + 11], 0xF0, 0xC8, 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
        Text_DrawGlyph(D_800E4680[4], 0x110, 0xC8, 3);
        Text_DrawGlyph(D_800E4680[7], 0xF8, 0xB8, 3);
        Text_DrawGlyph(D_800E4680[8], 0x108, 0xB8, 3);
#else
        Text_DrawGlyph(D_800E4688, 0x110, 0xC8, 3);
        Text_DrawGlyph(0x5C1, 0xF8, 0xB8, 3);
        Text_DrawGlyph(0x5C4, 0x100, 0xB8, 3);
        Text_DrawGlyph(0x5D3, 0x108, 0xB8, 3);
#endif
        i = D_8008A774 & 8;
        if (i == 0) {
            if (D_8010D1F8[3] == 2) {
                if (WG_BET2(D_8010D1F8[3]) < 9000) {
                    func_8001AE4C(1, 0, 0x300, 0x100, 0, 0xF0, 0xC0, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
                    func_80035610(D_80092194, D_8005AC58[D_800972FC], 3);
                }
                if (D_8010D1F8[3] == 2 && WG_BET2(D_8010D1F8[3]) > 1000) {
                    func_8001AE4C(1, 0, 0x300, 0x100, 0, 0xF0, 0xD8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                    func_80035610(D_80092194, D_8005AC58[D_800972FC], 3);
                }
            }
        }
        i = gWagerOpponents[D_8010D204].b3;
        arg = D_800E7844[gWagerOpponents[D_8010D204].b0 * 2 + i];
        Dlg_DrawText(arg, 8, 0xB0, -1, -1);
        for (i = 0; i < 3; i++) {
            func_8001AE4C(4, 1, 0x280 + i * 0x40, 0, 0x1000000, 0x18 + i * 0x60, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            if (i == D_8010D204) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
                D_80092170[4].unk16 = 0x80;
                D_80092170[4].unk15 = 0x80;
                D_80092170[4].unk14 = 0x80;
            } else {
                Text_SetGlyphStyle(0, 0x40, 0x40, 0x40, 0, 0, 0x1000, 0x1000, 0);
                D_80092170[4].unk16 = 0x40;
                D_80092170[4].unk15 = 0x40;
                D_80092170[4].unk14 = 0x40;
            }
#ifdef VERSION_JP
            for (k = 0; k < 6; k++) {
                Text_DrawGlyph(D_800E494C[gWagerOpponents[i].b0][k],
                               D_800E49EC[gWagerOpponents[i].b0][0] + (arg = i * 0x50 + 0x18) + i * 16 + k * 16,
                               0x28, 3);
            }
#else
            k = 0;
            p = &gWagerOpponents[i];
            for (; k < 8; k++) {
                Text_DrawGlyph(D_800E494C[p->b0][k], D_800E49EC[p->b0][0] + (arg = i * 0x50 + 0x18) + i * 16 + k * 8, 0x28, 3);
            }
#endif
            func_80035610(D_80092200, D_8005AC58[D_800972FC], 4);
        }
        MONEY_TAIL();
        break;
    case 18:
        D_8010D230[3] = 10;
        D_8010D230[4] = 0;
        D_8010D1F8[1]++;
        D_8010D230[6] = 0xB0;
    case 19:
        if (D_8010D230[6] > 0) {
            D_8010D230[6] -= 0x10;
        } else {
            D_8010D230[6] = 0;
        }
        func_800BFC08(0);
        func_800193DC(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        for (i = 0; i < 3; i++) {
            func_8001AE4C(4, 1, 0x280 + i * 0x40, 0, 0x1000000, 0x18 + i * 0x60, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            D_80092170[13 + i].unk16 = 0x80;
            D_80092170[13 + i].unk15 = 0x80;
            D_80092170[4].unk14 = 0x80;
            D_80092170[4].unk1C = func_800BFCCC(D_8010D230[3], 0);
            func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
        }
        if (WG_UNPAUSED) {
            if (D_8010D230[3] > 0) {
                D_8010D230[3]--;
            }
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x1E) {
            D_8010D1FC = 4;
        }
        break;
    case 20:
        gSave[0].rec.unk7C = gSave[0].rec.unk1;
        gSave[0].rec.unk7E = D_800E4694[gSave[0].rec.u28.b.b][gSave[0].rec.u28.b.a];
        gSave[0].rec.unk70 = gWeaponStats[gSave[0].rec.unk6F].unk2;
        gSave[0].rec.unk72 = gWeaponStats[gSave[0].rec.unk6F].unk4;
        gSave[0].rec.unk73 = Gear_Level(0, gSave[0].rec.unk6F);
        gSave[0].rec.unk74 = gWeaponStats[gSave[0].rec.unk6F].unkA;
        gSave[0].rec.unk76 = gReflectorStats[gSave[0].rec.unk75].unk2;
        gSave[0].rec.unk78 = gReflectorStats[gSave[0].rec.unk75].unk4;
        gSave[0].rec.unk79 = Gear_Level(1, gSave[0].rec.unk75);
        gSave[0].rec.unk7A = gReflectorStats[gSave[0].rec.unk75].unkA;
        gSave[1].rec.unk7C = D_800EA8B4[gWagerOpponents[D_8010D204].b0];
        i = gSave[0].rec.u28.b.b;
        if (i < 6) {
            i += 6;
        } else {
            i -= 6;
        }
        if (D_80084698 >= 4) {
            switch (i) {
            case 0:
            case 1:
            case 2:
                i = 0;
                break;
            case 3:
            case 4:
            case 5:
                i = 3;
                break;
            case 6:
            case 7:
            case 8:
                i = 6;
                break;
            case 9:
            case 10:
            case 11:
            default:
                i = 9;
                break;
            }
        }
        sv = gSave;
        w = gWagerOpponents;
        q = D_8010D1F8;
        sv[1].rec.unk7E = D_800E4694[i][sv[0].rec.u28.b.a];
        sv[1].rec.unk2 = w[q[3]].b2;
        sv[1].rec.unk6F = Wager_PickGear(0, sv[0].rec.u28.b.a);
        sv[1].rec.unk75 = Wager_PickGear(1, sv[0].rec.u28.b.a);
        sv[1].rec.unk70 = gWeaponStats[sv[1].rec.unk6F].unk2;
        sv[1].rec.unk72 = gWeaponStats[sv[1].rec.unk6F].unk4;
        sv[1].rec.unk73 = Gear_Level(0, sv[1].rec.unk6F);
        sv[1].rec.unk74 = gWeaponStats[sv[1].rec.unk6F].unkA;
        sv[1].rec.unk76 = gReflectorStats[sv[1].rec.unk75].unk2;
        sv[1].rec.unk78 = gReflectorStats[sv[1].rec.unk75].unk4;
        sv[1].rec.unk79 = Gear_Level(1, sv[1].rec.unk75);
        sv[1].rec.unk7A = gReflectorStats[sv[1].rec.unk75].unkA;
        i = sv[0].rec.unk3A * 100 + sv[0].rec.unk3C;
        i = i * w[q[3]].b1 / 100;
        if (i > 99989) {
            sv[1].rec.unk3A = 999;
            sv[1].rec.unk3C = 90;
        } else {
            sv[1].rec.unk3A = i / 100;
            sv[1].rec.unk3C = i % 100;
        }
        i = gSave[0].rec.unk46 * 100 + gSave[0].rec.unk48;
        i = i * gWagerOpponents[D_8010D204].b1 / 100;
        if (i > 99989) {
            gSave[1].rec.unk46 = 999;
            gSave[1].rec.unk48 = 90;
        } else {
            gSave[1].rec.unk46 = i / 100;
            gSave[1].rec.unk48 = i % 100;
        }
        i = gSave[0].rec.unk60;
        i = i * gWagerOpponents[D_8010D204].b1 / 100;
        if (i >= 99) {
            gSave[1].rec.unk60 = 99;
        } else {
            gSave[1].rec.unk60 = i;
        }
        i = gSave[0].rec.unk64;
        i = i * gWagerOpponents[D_8010D204].b1 / 100;
        if (i >= 999) {
            gSave[1].rec.unk64 = 999;
        } else {
            gSave[1].rec.unk64 = i;
        }
        D_800856D2 = 0x28;
        func_800BF980();
        D_8010D230[0] = 0;
        D_8010D230[5] = 0;
        Menu_ResetChoiceBox(0);
        D_8010D1F8[1]++;
    case 21:
        i = gWagerOpponents[D_8010D1F8[3]].b3;
        arg = D_800E84E8[gWagerOpponents[D_8010D1F8[3]].b0 * 2 + i];
        Dlg_DrawText(arg, 8, 0xB0, -1, -1);
#ifndef VERSION_JP
        PANEL_DLG();
        func_800BFAE4(4);
#endif
        if (gDlgTextDone != 0) {
            switch (D_8010D230[0]) {
            case 0:
                if (D_80092150 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            Fade_Start(0x10001, 0x20, 0x60000000, 0);
                            func_8001A840(1, 0, 0x10E, 0x1E);
                            D_8010D230[0] = 2;
                        } else {
                            D_8010D230[0] = 1;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        D_8010D230[0] = 1;
                    }
                }
                D_8010D230[5] &= 1;
                break;
            case 1:
                D_8010D1F8[1] = 0x10;
                break;
            case 2:
                if (D_8008A756 == 0) {
                    D_800884C0 = 1;
                    D_8010D230[0] = 3;
                }
                break;
            default:
                gBattleSetup.unk0 = 1;
                gBattleSetup.unk2 = 1;
                gBattleSetup.unk4 = 0;
                gBattleSetup.unk6 = 1;
                gBattleSetup.unk8 = 0;
                gBattleSetup.unkA = 0;
                gBattleCtx[0] = 0x1000C;
                gBattleCtx[1] = 0x16;
                gBattleCtx[2] = 4;
                gBattleCtx[3] = D_8010D1F8[3];
                gBattleCtx[4] = D_8010D230[D_8010D1F8[3] + 11];
                gBattleCtx[6] = 0;
                gBattleCtx[8] = 0;
                gBattleCtx[10] = 0;
                gBattleCtx[11] = 0;
                gBattleCtx[12] = 0;
                gBattleCtx[7] = 0;
                gBattleCtx[9] = 0;
                gStoryState.w = 0x10009;
                D_8010D1F8[1] = 0x16;
                break;
            }
            Menu_DrawChoiceBox(D_8010D244, 0, 2);
        }
        i = D_8010D204;
        func_8001AE4C(4, 1, i * 0x40 + 0x280, 0, 0x1000000, 0x18, 0x18, 0x50, 0x80, 0, 0, 0x2C0, i + 0x1F3);
        func_80035610(D_80092200, D_8005AC58[D_800972FC], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
        for (k = 0; k < 6; k++) {
            Text_DrawGlyph(D_800E494C[gWagerOpponents[i].b0][k], 0xB0 + k * 12, 0x28, 3);
        }
#else
        for (k = 0; k < 8; k++) {
            Text_DrawGlyph(D_800E494C[gWagerOpponents[i].b0][k], 0xB0 + k * 8, 0x28, 3);
        }
#endif
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        k = D_800EA8B4[gWagerOpponents[D_8010D204].b0];
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
#ifdef VERSION_JP
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(D_800DFA00[k][i], 0xB0 + i * 12, 0x40, 3);
        }
        Text_DrawGlyph(D_800DDBA8[gWagerOpponents[D_8010D204].b2][0], 0xB0, 0x50, 3);
        Text_DrawGlyph(0x4AB, 0xC0, 0x50, 3);
#else
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(D_800DFA00[k][i], 0xB0 + i * 8, 0x40, 3);
        }
        i = gWagerOpponents[D_8010D204].b2;
        for (k = 0; k < 4; k++) {
            Text_DrawGlyph(D_800DDBA8[i][k], 0xB0 + k * 8, 0x50, 3);
        }
#endif
        func_800BF5CC(gSave[1].rec.unk64, 0x100, 0x60, 3);
        func_800BF5CC(gSave[1].rec.unk46, 0x100, 0x70, 3);
        func_800BF5CC(gSave[1].rec.unk3A, 0x100, 0x80, 3);
#ifdef VERSION_JP
        for (k = 0; k < 3; k++) {
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(D_800EA8C0[k][i], 0xB0 + i * 16, 0x60 + k * 0x10, 3);
            }
        }
        Text_DrawGlyph(D_800E4680[7], 0x18, 0x98, 3);
        Text_DrawGlyph(D_800E4680[8], 0x28, 0x98, 3);
        Text_DrawGlyph(D_800E4680[4], 0x58, 0x98, 3);
#else
        for (k = 0; k < 3; k++) {
            for (i = 0; i < 7; i++) {
                Text_DrawGlyph(D_800EA8C0[k][i], 0xB0 + i * 8, 0x60 + k * 0x10, 3);
            }
        }
        Text_DrawGlyph(0x5C1, 0x18, 0x98, 3);
        Text_DrawGlyph(0x5C4, 0x20, 0x98, 3);
        Text_DrawGlyph(0x5D3, 0x28, 0x98, 3);
        Text_DrawGlyph(D_800E4688, 0x58, 0x98, 3);
#endif
        func_800BF5CC(D_8010D230[D_8010D204 + 11], 0x38, 0x98, 4);
        MONEY_TAIL();
        break;
    case 22:
        func_800BF980();
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Dragon_ApplyGrowth(1, 0, 0, 1, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        D_8010D244 = gWagerOpponents[gBattleCtx[3]].b0 * 2 + Rng_Range(2);
        D_8010D1F8[1]++;
    case 23:
        if (D_8008A756 == 0) {
            if (D_8008A9B0 == 0) {
                arg = D_800E918C[D_8010D244];
            } else {
                arg = D_800E9DE4[D_8010D244];
            }
            Dlg_DrawText(arg, 8, 0xB0, -1, -1);
            PANEL_DLG();
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                D_8010D1F8[1]++;
            }
        }
        k = D_8008A9A4;
        func_8001AE4C(4, 1, k * 0x40 + 0x280, 0, 0x1000000, 0x78, 0x28, 0x50, 0x80, 0, 0,
                      0x2C0, k + 0x1F3);
        D_80092170[4].unk1C = 0x1000;
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 24:
        D_8010D230[3] = 10;
        D_8010D230[4] = 0;
        D_8010D1F8[1]++;
        D_8010D230[6] = 0xB0;
    case 25:
        if (D_8010D230[6] > 0) {
            if (WG_UNPAUSED) {
                D_8010D230[6] -= 0x10;
            }
        } else {
            D_8010D230[6] = 0;
        }
        func_800BFC08(0);
        func_800193DC(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        k = D_8008A9A4;
        func_8001AE4C(4, 1, k * 0x40 + 0x280, 0, 0x1000000, 0x78, 0x28, 0x50, 0x80, 0, 0,
                      0x2C0, k + 0x1F3);
        D_80092170[4].unk1C = func_800BFCCC(D_8010D230[3], 0);
        func_80035610(&D_80092170[4], D_8008A7B0[D_800972FC], 0);
        if (WG_UNPAUSED) {
            if (D_8010D230[3] > 0) {
                D_8010D230[3]--;
            }
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x1E) {
            D_8010D1F8[1]++;
        }
        break;
    case 26:
        func_800BF980();
        COUNT_UP(unk2C)
        if (gBattleCtx[6] == 0) {
            COUNT_UP(unk2E)
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk32)
            }
            D_8010D244 = Rng_Range(5);
            gSave[0].unk224 += D_8008A9A8;
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
        } else {
            gSave[0].unk224 -= gBattleCtx[4];
            COUNT_UP(unk30)
            if (gBattleCtx[8] == 0) {
                D_8010D244 = 5;
            } else {
                gSave[0].rec.unk0 = 0;
                D_8010D244 = 6;
            }
        }
        D_8010D1F8[1]++;
    case 27:
        arg = D_800EA2D0[D_8010D244];
        PANEL_DLG();
        func_800BFAE4(4);
        Dlg_DrawText(arg, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            func_800BFB7C(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                D_8010D1FC = 8;
            }
        }
        func_800BFC08(0);
        func_800193DC(-8, -0x68, D_8010D238, 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    default:
        D_8010D1F8[0] = 2;
        D_8008A778 = 0x10001;
        break;
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], D_8008A7D8[D_800972FC], 1);
    }
}
