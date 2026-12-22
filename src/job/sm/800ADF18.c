/* Tournament_Run (US 0x800ADF18, JOB/SM.X). */
#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800187F4(s32 arg0);
void func_800168F4(char *name, s32 dst);
void func_80016AE0(s32 src, s32 dst, s32 arg2);
void func_8001AC08(s32 tim, s32 x, s32 y, s32 cx, s32 cy);
void func_80046C6C(s32 arg0);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_800197AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_8001ACC4(s32 arg0);
void func_8001A938(void);
void func_80019130(s32 arg0);
void func_8001A7B8(s16 arg0);
void func_80018BBC(s32 arg0);
void func_80018CC4(s32 arg0);
void func_80018E8C(void);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001B324(s32 *arg0, s32 *arg1);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_8004A140(char *arg0, s32 arg1);
void Snd_PlaySe(s32 arg0);
s32 Rng_Range(s32 arg0);
s32 Gear_Level(s32 arg0, s32 arg1);
s32 Tournament_PickGear(s32 arg0, s32 arg1);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Menu_ResetChoiceBox(s32 arg0);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
/* Functions in this overlay. */
void func_800BF310(s32 arg0, s32 arg1);
void func_800BF980(void);
void func_800BFAE4(s32 arg0);
void func_800BFB7C(s32 arg0);
void func_800BFC08(s32 arg0);
s32 func_800BFCCC(s32 arg0, s32 arg1);
void Dlg_DrawText(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                          s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);
void Ending_Load(void);
s32 Ending_Run(s32 arg0);

/* A dragon record, 0x80 bytes on US and 0x70 on JP. JP names are 6 glyphs:
 * the fields after the name are 0x10 lower. The field names are the US
 * offsets. */
typedef struct {
    /* 0x00 */ union { u32 w; struct { u8 unk0, unk1, unk2, unk3; } b; } u0;
#ifdef VERSION_JP
    /* 0x04 */ u16 name[6];
    /* 0x10 */ u8 pad18[4];
#else
    /* 0x04 */ u16 name[10];
    /* 0x18 */ u8 pad18[0xC];
#endif
    /* 0x24 */ u16 age;
    /* 0x26 */ u8 pad26[2];
    /* 0x28 */ union { u32 w; struct { u8 a, b, c, d; } b; } u28;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ u16 unk2E;
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u8 pad34[2];
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u8 pad4A[0x14];
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 pad5F;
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

/* An entry of the champion list, 0x38 bytes on US and 0x24 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ u16 name[6];
#else
    /* 0x00 */ u16 name[10];
    /* 0x14 */ u8 pad14[0xC];
#endif
    /* 0x20 */ u16 age;
    /* 0x22 */ s16 species;
    /* 0x24 */ s32 date[4];
    /* 0x34 */ u8 used;
    /* 0x35 */ u8 pad35[3];
} Champ;

#ifdef VERSION_JP
/* A JP save block, 0xD80 bytes. The dragon record 0 is at 0x310. */
typedef struct {
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 money;
    /* 0x218 */ s32 date[4]; /* year, month, day, hour */
    /* 0x228 */ u8 unk238;
    /* 0x229 */ u8 unk239[0x310 - 0x229];
    /* 0x310 */ Rec rec;
    /* 0x380 */ u8 unk3A0[0xB1E - 0x380];
    /* 0xB1E */ u16 flags;
    /* 0xB20 */ u8 unkC50[4];
    /* 0xB24 */ Champ champ[16];
    /* 0xD64 */ u8 trophy[3][5];
    /* 0xD73 */ u8 unkFE3[0xD80 - 0xD73];
} Save;
#else
/* A save block, 0x1000 bytes. The dragon record 0 is at 0x320. */
typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 money;
    /* 0x228 */ s32 date[4]; /* year, month, day, hour */
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0x320 - 0x239];
    /* 0x320 */ Rec rec;
    /* 0x3A0 */ u8 unk3A0[0xC4E - 0x3A0];
    /* 0xC4E */ u16 flags;
    /* 0xC50 */ u8 unkC50[4];
    /* 0xC54 */ Champ champ[16];
    /* 0xFD4 */ u8 trophy[3][5];
    /* 0xFE3 */ u8 unkFE3[0x1000 - 0xFE3];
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

/* The base values of an opponent, 16 bytes. */
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Stats;

typedef struct {
    s16 x;
    s16 y;
    s16 unk4;
    s16 unk6;
} Pos8;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} B4;

typedef union {
    s32 w;
    struct { s16 unk0; s16 unk2; } s;
} StoryState;

extern s16 D_8008A77A;
extern char D_8009DCB8[];
extern char D_8009DCC4[];
extern char D_8009DCCC[];
extern s32 D_8010D230[];
extern s32 D_8010D270;
extern s32 D_8010D1E0[];
extern s32 D_8010D1F8[];
extern s32 D_800E48D8;
extern s32 D_800E48F8;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextDone;
extern s16 D_8008A756;
extern s32 D_8008A748;
extern s32 D_8008A774;
extern s32 D_8008A778;
extern s32 D_80092150;
extern u8 D_800884C0;
extern Unk24 D_80092170[];
extern Unk24 D_80092224[];
extern Unk24 D_80092290[];
extern u8 D_80092078[];
/* A sprite record, 16 bytes. */
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8[4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Unk10;
extern Unk10 D_800931F8[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern u8 D_800E4694[][6];
extern s32 D_800E4AE4[][4];
extern u16 D_800EA8F4[];
extern u16 D_800EAAE4[];
extern s32 D_800EB3F8[];
extern u16 D_800EB404[];
extern u16 D_800EB49C[];
extern u16 D_800EB534[];
extern s32 D_800EC084[];
extern s32 D_800EC404[];
extern u16 D_800EC414[];
extern s32 D_800ECB60[];
extern s32 D_800EEF60[];
typedef struct {
    s8 x;
    s8 y;
} Msg2;
extern Msg2 D_800EF040[];
#ifdef VERSION_JP
extern Msg2 D_800E9CD8_jp[]; /* JP-only: the marks of the D_800F0AFC texts */
#endif
extern u16 D_800EF0B0[];
extern u16 D_800EFC78[];
extern u16 D_800EFF70[];
extern s32 D_800F0008[];
extern s32 D_800F0AFC[];
extern B4 D_800F0B38[];
extern Pos8 D_800F0B44[];
extern B4 D_800F0B54[];
extern s16 gTournamentPrizes[][5];
extern u8 gTournamentLossDivisors[];
extern s16 gTournamentOpponents[][8];
extern Stats gTournamentOpponentStats[];
extern s16 gTournamentStatSpread[][8];
extern s16 gWdcOpponents[][8];
extern Stats gWdcOpponentStats[];
extern u8 D_800F1334[];
extern Save gSave[];
extern Gear gWeaponStats[];
extern Gear gReflectorStats[];
extern BSetup gBattleSetup;
extern s32 gBattleCtx[];
extern StoryState gStoryState;

#ifdef VERSION_JP
#define TN_UNPAUSED 1
#define TN_NAME_LEN 6
#define TN_TALK_X (-8)
/* A place in a text where the glyph colour changes: an argument of
 * Dlg_DrawText. */
#define TN_MARK_5 13
#define TN_MARK_17 1
#define TN_CLASS_X 0x20
#define TN_RANK_X 0x30
#else
#define TN_UNPAUSED (gPadPaused == 0)
#define TN_NAME_LEN 10
#define TN_TALK_X 4
#define TN_MARK_5 0x13
#define TN_MARK_17 0x26
#define TN_CLASS_X 0x18
#define TN_RANK_X 0x18
#endif

#define PANEL_DLG() \
    func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4)

#define COUNT_UP(f) \
    gSave[0].rec.f++; \
    if ((s16)gSave[0].rec.f >= 10000) { \
        gSave[0].rec.f = 9999; \
    }

#define TAIL_TALK() \
    func_800BFC08(0); \
    func_800193DC(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x48); \
    func_80035440(D_80092078, D_8005AC58[D_800972FC], 4)

/* Count the opponent with the same model. */
#define SAME_MODEL(row) \
    species = gTournamentOpponents[row][i * 4]; \
    if (gSave[0].rec.u0.b.unk1 == species && \
        D_800E4694[gTournamentOpponents[row][i * 4 + 3]] \
                  [gTournamentOpponents[row][i * 4 + 2]] == \
            D_800E4694[gSave[0].rec.u28.b.b][gSave[0].rec.u28.b.a]) { \
        n = (i + 1) & 1; \
        func_8004A140(D_8009DCCC, i); \
    }

/* Put the opponent in the dragon record of save block 1. */
#define LOAD_OPPONENT(tbl, stats, row, spr) \
    foeSpecies = tbl[row][D_8010D270 * 4]; \
    type = tbl[row][D_8010D270 * 4 + 1]; \
    stage = tbl[row][D_8010D270 * 4 + 2]; \
    path = tbl[row][D_8010D270 * 4 + 3]; \
    gSave[1].rec.u0.b.unk1 = foeSpecies; \
    gSave[1].rec.u0.b.unk2 = type; \
    gSave[1].rec.u28.b.a = stage; \
    gSave[1].rec.u28.b.b = path; \
    gSave[1].rec.unk36 = stats[row].unk0; \
    gSave[1].rec.unk38 = stats[row].unk2; \
    gSave[1].rec.unk3A = stats[row].unk4; \
    gSave[1].rec.unk3C = 0; \
    gSave[1].rec.unk3E = stats[row].unk6; \
    gSave[1].rec.unk40 = 0; \
    gSave[1].rec.unk42 = stats[row].unk8; \
    gSave[1].rec.unk44 = 0; \
    gSave[1].rec.unk46 = stats[row].unkA; \
    gSave[1].rec.unk48 = 0; \
    gSave[1].rec.unk60 = stats[row].unkC; \
    weight = gSave[1].rec.unk36 * 100 + gSave[1].rec.unk38; \
    i = gTournamentStatSpread[gBattleCtx[2]][0] * 100 + spr; \
    weight += Rng_Range(i + 1); \
    if (weight > 99989) { \
        gSave[1].rec.unk36 = 999; \
        gSave[1].rec.unk38 = 90; \
    } else { \
        gSave[1].rec.unk36 = weight / 100; \
        gSave[1].rec.unk38 = weight % 100; \
    } \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][2] + 1); \
    gSave[1].rec.unk3A += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][3] + 1); \
    gSave[1].rec.unk3E += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][4] + 1); \
    gSave[1].rec.unk42 += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][5] + 1); \
    gSave[1].rec.unk46 += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][6] + 1); \
    gSave[1].rec.unk60 += i; \
    gSave[1].rec.unk6F = Tournament_PickGear(0, stats[row].unkE); \
    gSave[1].rec.unk75 = Tournament_PickGear(1, stats[row].unkE); \
    func_800BF310(1, 0); \
    switch (D_800E4694[path][stage]) { \
    case 9: \
        D_8010D230[7] = 1; \
        break; \
    case 10: \
        D_8010D230[7] = 2; \
        break; \
    default: \
        D_8010D230[7] = 0; \
        break; \
    }

/* The battle values of the dragon in save block n. */
#define SETUP_FIGHTER(n) \
    gSave[n].rec.unk7C = gSave[n].rec.u0.b.unk1; \
    gSave[n].rec.unk7E = D_800E4694[gSave[n].rec.u28.b.b][gSave[n].rec.u28.b.a]; \
    gSave[n].rec.unk70 = gWeaponStats[gSave[n].rec.unk6F].unk2; \
    gSave[n].rec.unk72 = gWeaponStats[gSave[n].rec.unk6F].unk4; \
    gSave[n].rec.unk73 = Gear_Level(0, gSave[n].rec.unk6F); \
    gSave[n].rec.unk74 = gWeaponStats[gSave[n].rec.unk6F].unkA; \
    gSave[n].rec.unk76 = gReflectorStats[gSave[n].rec.unk75].unk2; \
    gSave[n].rec.unk78 = gReflectorStats[gSave[n].rec.unk75].unk4; \
    gSave[n].rec.unk79 = Gear_Level(1, gSave[n].rec.unk75); \
    gSave[n].rec.unk7A = gReflectorStats[gSave[n].rec.unk75].unkA;

/* The battle context at the start of a match with no choice. */
#define CTX_START(cls, rank, prize) \
    gBattleCtx[5] = 0; \
    gBattleCtx[2] = cls; \
    gBattleCtx[3] = rank; \
    gBattleCtx[4] = prize; \
    gBattleCtx[6] = 0; \
    gBattleCtx[8] = 0; \
    gBattleCtx[7] = 0; \
    gBattleCtx[9] = 0; \
    gBattleCtx[10] = 0; \
    gBattleCtx[11] = 0; \
    gBattleCtx[12] = 0;


#define PICK_PATH() \
    if (n >= 2) { \
        D_8010D270 = Rng_Range(2); \
    } else { \
        D_8010D270 = n; \
    }

#define SETUP_FINAL(next, rank, prize) \
    gBattleSetup.unk0 = 1; \
    gBattleSetup.unk2 = 1; \
    gBattleSetup.unk4 = 0; \
    gBattleSetup.unk6 = 2; \
    gBattleSetup.unk8 = 0; \
    gBattleSetup.unkA = 0; \
    gBattleCtx[0] = 0x1000D; \
    gBattleCtx[1] = next; \
    CTX_START(0, rank, prize) \
    D_800884C0 = 1; \
    gStoryState.w = 0x10009;

#define CHOICE_YESNO() \
    if (D_80092150 != 0) { \
        if (gPadPressed & 0x5000) { \
            Snd_PlaySe(0); \
            D_8010D230[4]++; \
        } else if (gPadPressed & SM_PAD_OK) { \
            Snd_PlaySe(1); \
            if (D_8010D230[4] == 0) { \
                D_8010D230[3] = 0; \
                D_8010D1F8[2]++; \
            } else { \
                D_8010D230[3] = 1; \
                D_8010D1F8[2]++; \
            } \
        } else if (gPadPressed & SM_PAD_BACK) { \
            Snd_PlaySe(4); \
            D_8010D230[3] = 1; \
            D_8010D1F8[2]++; \
        } \
    } \
    D_8010D230[4] &= 1; \
    Menu_DrawChoiceBox(D_8010D230[4], 3, 2);

#define RESULT_PANEL() \
    switch (D_8010D230[3]) { \
    case 0: \
    case 1: \
        if (D_8010D230[5] == 0) { \
            Tournament_DrawPanel(2, 0x10, 0x30, 1, gBattleCtx[4], 3, 0, 0x18, 3, 0, 3); \
        } else { \
            Tournament_DrawPanel(2, 0x10, 0x30, 1, gBattleCtx[4], 3, 3, 0, 3, 3, 0); \
        } \
        break; \
    case 2: \
        Tournament_DrawPanel(1, 0x10, 0x40, 0, gBattleCtx[4] / 4, 3, 3, 0, 3, 3, 3); \
        break; \
    }

/* US 0x800ADF18 */
void Tournament_Run(void) {
    s32 digits[8];
    s32 i;
    s32 mx;
    s32 n;
    s32 slot;
    s32 row;
    s32 species;
    s32 foeSpecies;
    s32 type;
    s32 stage;
    s32 path;
    s32 weight;
    u8 *base;
    s32 tx;
    s32 my;

    if (D_8008A77A != 0) {
        func_800187F4(0xA);
        func_800168F4(D_8009DCB8, 0x80160000);
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
        func_8001AF50(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        func_800197AC(0, 0xAC, 0x140, 0x44);
        func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        func_8001AE4C(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        PANEL_DLG();
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_80019130(D_800E48F8);
        func_8001ACC4(D_800E48D8);
        base = (u8 *)0x80160000;
        i = *(s32 *)(base + 0x38);
        func_80016AE0(i + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, 0x280, 0, 0x2C0, 0x1F0);
        func_80046C6C(0);
        i = *(s32 *)(base + 0x34);
        func_80016AE0(i + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, 0x1C0, 0xF0, 0x2C0, 0x1F0);
        func_80046C6C(0);
        func_8001A7B8(0);
        D_8008A77A = 0;
    }
    switch (D_8010D1F8[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8010D230[4] = 0;
        D_8010D230[0] = 0x110;
        D_8010D1F8[1]++;
    case 1:
        if (gPadPressed & SM_PAD_OK) {
            D_8010D230[0] = 0;
        }
        if (D_8010D230[0] >= 2) {
            if (TN_UNPAUSED) {
                D_8010D230[0] -= 2;
            }
        } else {
            D_8010D230[0] = 0;
            if (TN_UNPAUSED) {
                D_8010D230[4]++;
            }
        }
        if (D_8010D230[4] >= 0xA) {
            if (!(gSave[0].flags & 1)) {
                D_8010D1F8[1] = 2;
            } else {
                D_8010D1F8[1] = 4;
            }
        }
        func_800BFC08(0);
        func_800193DC(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x48);
        PANEL_DLG();
        for (i = 0; i < 2; i++) {
            func_8001AE4C(8, 1, D_800F0B44[i].x, D_800F0B44[i].y, 0x1000000, 0,
                          D_800F0B44[i].unk6 + D_8010D230[0], 0x100, D_800F0B44[i].unk4, 0,
                          (u8)D_800F0B44[i].y, 0x2C0, 0x1F0);
            func_8001AE4C(9, 1, D_800F0B44[i].x + 0x80, D_800F0B44[i].y, 0x1000000, 0x100,
                          D_800F0B44[i].unk6 + D_8010D230[0], 0x40, D_800F0B44[i].unk4, 0,
                          (u8)D_800F0B44[i].y, 0x2C0, 0x1F0);
            func_80035610(&D_80092290[0], D_8008A7B0[D_800972FC], 0);
            func_80035610(&D_80092290[1], D_8008A7B0[D_800972FC], 0);
        }
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        break;
    case 2:
        D_8010D1E0[0] = 0;
        D_8010D1E0[1] = 0;
        Menu_ResetChoiceBox(0);
        gSave[0].flags |= 1;
        D_8010D1F8[1]++;
    case 3:
        switch (D_8010D1E0[0]) {
        case 0:
            func_800BF980();
            D_8010D230[5] = 0;
            D_8010D1E0[0]++;
        case 1:
            Dlg_DrawText((s32)D_800EA8F4, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (D_80092150 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            D_8010D1E0[0] = 2;
                        } else {
                            D_8010D1E0[0] = 0xA;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        D_8010D1E0[0] = 0xA;
                    }
                }
                D_8010D230[5] &= 1;
                Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            }
            break;
        case 2:
            func_800BF980();
            D_8010D1E0[0]++;
        case 3:
            Dlg_DrawText((s32)D_800EAAE4, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    D_8010D1E0[0]++;
                }
            }
            break;
        default:
            D_8010D1F8[1] = 6;
            break;
        }
        TAIL_TALK();
        break;
    case 4:
        D_8010D1E0[0] = 0;
        D_8010D1E0[1] = 0;
        D_8010D1F8[1]++;
    case 5:
        switch (D_8010D1E0[0]) {
        case 0:
            func_800BF980();
            D_8010D1E0[1] = Rng_Range(3);
            D_8010D1E0[0]++;
        case 1:
            mx = -1;
            if (D_8010D1E0[1] == 0) {
                mx = TN_MARK_5;
            }
            if (D_8010D1E0[1] == 2) {
                mx = 0;
            }
            tx = D_800EB3F8[D_8010D1E0[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    D_8010D1E0[0]++;
                }
            }
            break;
        case 2:
            if (!(gSave[0].rec.u28.w & 0xFFFF0000) &&
                (gSave[0].rec.u0.w & 0xFF0000FF) == 0x01000001 && gSave[0].date[3] < 0x10) {
                func_800BF980();
                D_8010D230[6] = Rng_Range(3);
                D_8010D1E0[0]++;
            } else {
                D_8010D1E0[0] = 0x64;
            }
            D_8010D230[6] &= 3;
            func_8004A140(D_8009DCC4, D_8010D230[6]);
            break;
        case 3:
            tx = D_800EC404[D_8010D230[6]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[6] == 0) {
                    func_800BFB7C(4);
                    if (gPadPressed & SM_PAD_CLOSE) {
                        Snd_PlaySe(3);
                        D_8010D1E0[0]++;
                    }
                } else if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                    D_8010D1E0[0]++;
                }
            }
            break;
        case 4:
            if (D_8010D230[6] == 0) {
                D_8010D1F8[1] = 0x14;
                break;
            }
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8010D1E0[0]++;
        case 5:
            if (D_8008A756 == 0) {
                D_8010D1F8[1] = 0x64;
            }
            tx = D_800EC404[D_8010D230[6]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            break;
        default:
            D_8010D1F8[1] = 6;
            break;
        }
        TAIL_TALK();
        break;
    case 6:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        func_800BF980();
        D_80092170[2].unk1A = 8;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1E = 0;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0xC;
        D_80092170[3].unk1E = 0;
        D_8010D230[3] = 0;
        D_8010D1F8[1]++;
    case 7:
        Dlg_DrawText((s32)D_800EB404, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            for (i = 0; i < 3; i++) {
                D_80092170[2].unk1E = D_80092170[3].unk1E = func_800BFCCC(D_8010D230[3], i);
                D_80092170[2].unkE = D_800F0B38[i].unk0;
                D_80092170[2].unkF = D_800F0B38[i].unk2;
                D_80092170[2].unk4 = -0x8C;
                D_80092170[2].unk6 = i * 0x18 - 0x54;
                func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
                D_80092170[3].unk12 = 0x1E6;
                D_80092170[3].unk4 = -0x90;
                D_80092170[3].unk6 = i * 0x18 - 0x54;
                func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
            }
            if (TN_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 0xA) {
                D_8010D1F8[1]++;
            }
        }
        TAIL_TALK();
        break;
    case 8:
        D_8010D230[1] = 0;
        D_80092170[2].unk18 = 0;
        D_80092170[2].unk1A = 0;
        D_80092170[2].unk1E = 0x1000;
        D_80092170[3].unk18 = 0;
        D_80092170[3].unk1A = 0;
        D_80092170[3].unk1E = 0x1000;
        D_8010D1F8[1]++;
    case 9:
        Dlg_DrawText((s32)D_800EB404, 8, 0xB0, -1, -1);
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--D_8010D230[1] < 0) {
                D_8010D230[1] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++D_8010D230[1] >= 3) {
                D_8010D230[1] = 0;
            }
        } else if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            switch (D_8010D230[1]) {
            case 0:
                D_8010D1F8[1] = 0xE;
                if (gSave[0].date[3] >= 0x12) {
                    D_8010D230[6] = 0;
                } else if (gSave[0].rec.u0.b.unk0 == 0) {
                    D_8010D230[6] = 1;
                } else if (gSave[0].rec.u0.b.unk0 == 2) {
                    D_8010D230[6] = 2;
                } else if (gSave[0].rec.u0.b.unk3 == 0) {
                    D_8010D230[6] = 3;
                } else if (gSave[0].rec.unk6F >= 0x64 || gSave[0].rec.unk75 >= 0x4E) {
                    D_8010D230[6] = 4;
                } else if (gSave[0].rec.u28.b.c == 0) {
                    if (gSave[0].rec.u28.b.d == 0) {
                        D_8010D1F8[1] = 0x14;
                    } else if (gSave[0].rec.u28.b.d == 1) {
                        if (!(gSave[0].flags & 8)) {
                            D_8010D1F8[1] = 0x1E;
                        } else {
                            D_8010D1F8[1] = 0x14;
                        }
                    } else if (gSave[0].rec.u28.b.d == 2) {
                        if (!(gSave[0].flags & 0x20)) {
                            D_8010D1F8[1] = 0x18;
                        } else {
                            D_8010D1F8[1] = 0x14;
                        }
                    } else {
                        D_8010D1F8[1] = 0x14;
                    }
                } else if ((gSave[0].rec.u28.w & 0xFFFF0000) == 0x10000) {
                    D_8010D1F8[1] = 0x14;
                } else {
                    D_8010D1F8[1] = 0x10;
                }
                break;
            case 1:
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                D_8010D1F8[1] = 0xA;
                break;
            case 2:
            default:
                D_8010D1F8[1] = 0xC;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8010D1F8[1] = 0xA;
        }
        for (i = 0; i < 3; i++) {
            D_80092170[2].unkE = D_800F0B38[i].unk0;
            D_80092170[2].unkF = D_800F0B38[i].unk2;
            D_80092170[2].unk4 = -0x8C;
            D_80092170[2].unk6 = i * 0x18 - 0x5C;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
            if (D_8010D230[1] == i) {
                D_80092170[3].unk12 = 0x1E7;
            } else {
                D_80092170[3].unk12 = 0x1E6;
            }
            D_80092170[3].unk4 = -0x90;
            D_80092170[3].unk6 = i * 0x18 - 0x60;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        }
#ifndef VERSION_JP
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
#endif
        TAIL_TALK();
        break;
    case 10:
        func_800BF980();
        D_8010D230[0] = 0;
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 11:
        Dlg_DrawText((s32)D_800EB49C, 8, 0xB0, -1, -1);
        switch (D_8010D1F8[2]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                D_8010D1F8[2]++;
            }
            break;
        case 1:
            if (D_8008A756 == 0) {
                D_8010D1F8[2] = 2;
            }
            break;
        default:
            D_8010D1F8[1] = 0x64;
            break;
        }
        TAIL_TALK();
        break;
    case 12:
        func_800BF980();
        D_8010D1F8[1]++;
    case 13:
        Dlg_DrawText((s32)D_800EB534, 8, 0xB0, -1, -1);
        func_800BFAE4(4);
        if (gDlgTextDone != 0) {
            func_800BFB7C(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                D_8010D1F8[1] = 6;
            }
        }
        TAIL_TALK();
        break;
    case 14:
        func_800BF980();
        D_8010D1F8[1]++;
    case 15:
        my = -1;
#ifdef VERSION_JP
        if (D_8010D230[6] == 3) {
            my = 0;
        }
        tx = D_800EC084[D_8010D230[6]];
        Dlg_DrawText(tx, 8, 0xB0, -1, my);
#else
        tx = D_800EC084[D_8010D230[6]];
        Dlg_DrawText(tx, 8, 0xB0, my, my);
#endif
        func_800BFAE4(4);
        if (gDlgTextDone != 0) {
            func_800BFB7C(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                D_8010D1F8[1] = 6;
            }
        }
        TAIL_TALK();
        break;
    case 16:
        func_8001AF50(1, 0x50000000, -0xA0, -0x18, 0x10, 0x12, 0x96, 0x32, 0);
        D_8010D230[7] = gSave[0].rec.u28.b.c;
        if (gSave[0].rec.u28.b.d == 0) {
            D_8010D230[7]--;
            D_8010D230[6] = 4;
        } else {
            D_8010D230[6] = gSave[0].rec.u28.b.d - 1;
        }
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 17:
        switch (D_8010D1F8[2]) {
        case 0:
            func_800BF980();
            D_8010D1F8[2]++;
        case 1:
            Dlg_DrawText((s32)D_800EC414, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    D_8010D1F8[2]++;
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    D_8010D1F8[1] = 6;
                } else if (gPadRepeat & 0x2000) {
                    Snd_PlaySe(0);
                    if (++D_8010D230[6] >= 5) {
                        D_8010D230[6] = 0;
                    }
                } else if (gPadRepeat & 0x8000) {
                    Snd_PlaySe(0);
                    if (--D_8010D230[6] < 0) {
                        D_8010D230[6] = 4;
                    }
                }
                {
                    s32 t1 = D_8008A774 * 8;
                    n = t1 & 0xFF;
                    if (t1 & 0x80) {
                        species = 0x11F - n;
                    } else {
                        species = n + 0x20;
                    }
                }
                D_800931F8[1].unk6 = -0x16;
                D_800931F8[1].unkC = D_800931F8[1].unkD = D_800931F8[1].unkE = species;
                D_800931F8[1].unk4 = D_8010D230[6] * 0x18 - 0x80;
                func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
            }
            break;
        case 2:
            func_800BF980();
            D_8010D230[5] = 0;
            Menu_ResetChoiceBox(0);
            if (D_8010D230[6] == 0) {
                D_8010D230[8] = D_8010D230[7];
            } else {
                D_8010D230[8] = Rng_Range(3) + 4;
            }
            D_8010D1F8[2]++;
        case 3:
            my = -1;
            if (D_8010D230[8] == 1) {
                my = TN_MARK_17;
            }
            tx = D_800ECB60[D_8010D230[8]];
            Dlg_DrawText(tx, 8, 0xB0, -1, my);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (D_80092150 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            D_8010D1F8[2]++;
                        } else {
                            D_8010D1F8[2] = 0;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        D_8010D1F8[2] = 0;
                    }
                }
                D_8010D230[5] &= 1;
                Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            }
            D_800931F8[1].unk6 = -0x16;
            D_800931F8[1].unkC = D_800931F8[1].unkD = D_800931F8[1].unkE = 0x80;
            D_800931F8[1].unk4 = D_8010D230[6] * 0x18 - 0x80;
            func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 5:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
            break;
        default:
            gBattleCtx[5] = 0;
            gBattleCtx[2] = D_8010D230[7];
            gBattleCtx[3] = D_8010D230[6];
            gBattleCtx[4] = gTournamentPrizes[D_8010D230[7]][D_8010D230[6]];
            gBattleCtx[6] = 0;
            gBattleCtx[8] = 0;
            gBattleCtx[7] = 0;
            gBattleCtx[9] = 0;
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            D_8010D1F8[1]++;
            break;
        }
        func_8001AE4C(5, 0, 0x340, 0x100, 0, TN_CLASS_X, 0x20, D_800F0B54[D_8010D230[7]].unk0,
                      D_800F0B54[D_8010D230[7]].unk1, D_800F0B54[D_8010D230[7]].unk2,
                      D_800F0B54[D_8010D230[7]].unk3, 0x380, 0x1E5);
        func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
#ifndef VERSION_JP
        func_8001AE4C(5, 0, 0x340, 0x100, 0, D_800F0B54[D_8010D230[7]].unk0 + 0x18, 0x20, 0x30,
                      0x18, 0x30, 0, 0x380, 0x1E5);
        func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
#endif
        func_8001AE4C(5, 0, 0x340, 0x100, 0, TN_RANK_X, 0x4C, D_800F0B54[4].unk0, D_800F0B54[4].unk1,
                      D_800F0B54[4].unk2, D_800F0B54[4].unk3, 0x380, 0x1E5);
        func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
        for (i = 0; i < 5; i++) {
            func_8001AE4C(5, 0, 0x340, 0x100, 0, i * 0x18 + 0x20, 0x60, 0x10, 0x18,
                          D_800F0B54[5].unk2 + i * 16, D_800F0B54[5].unk3, 0x380, 0x1E5);
            func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
        }
        func_8001AE4C(5, 0, 0x340, 0x100, 0, TN_CLASS_X, 0x7C, D_800F0B54[6].unk0, D_800F0B54[6].unk1,
                      D_800F0B54[6].unk2, D_800F0B54[6].unk3, 0x380, 0x1E5);
        func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
        i = gTournamentPrizes[D_8010D230[7]][D_8010D230[6]];
        func_8001B324(&i, digits);
        for (i = 0; i < 5; i++) {
            if (i != 0 || digits[3] != 0) {
                if (i != 1 || digits[4] != 0 || digits[3] != 0) {
                    if (i != 2 || digits[5] != 0 || digits[4] != 0 || digits[3] != 0) {
                        if (i != 3 || digits[6] != 0 || digits[5] != 0 || digits[4] != 0 ||
                            digits[3] != 0) {
                            func_8001AE4C(5, 0, 0x340, 0x100, 0, i * 16 + 0x28, 0x90, 0x10, 0x18,
                                          D_800F0B54[7].unk2 + digits[i + 3] * 16,
                                          D_800F0B54[7].unk3, 0x380, 0x1E5);
                            func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
                        }
                    }
                }
            }
        }
        func_8001AE4C(5, 0, 0x340, 0x100, 0, 0x78, 0x90, D_800F0B54[8].unk0, D_800F0B54[8].unk1,
                      D_800F0B54[8].unk2, D_800F0B54[8].unk3, 0x380, 0x1E5);
        func_80035610(D_80092224, D_8005AC58[D_800972FC], 3);
        for (i = 0; i < 3; i++) {
#ifdef VERSION_JP
            func_8001AE4C(5, 0, 0x380, 0x1B0, 0, 0x10, i * 0x30 + 0x18, 0xA0, 0x30, 0, 0x1B0,
                          0x390, 0x1E4);
#else
            func_8001AE4C(5, 0, 0x390, 0x170, 0, 0x10, i * 0x30 + 0x18, 0xA8, 0x30, 0x40, 0x70,
                          0x390, 0x1E4);
#endif
            func_80035610(D_80092224, D_8005AC58[D_800972FC], 4);
        }
        TAIL_TALK();
        break;
    case 18:
        D_8010D230[1] = 0;
        D_8010D230[3] = 0;
        if (gBattleCtx[5] != 0) {
            Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
            COUNT_UP(unk2C)
            if (gBattleCtx[6] == 0) {
                D_8010D230[1] = gBattleCtx[5] * 3;
                COUNT_UP(unk2E)
                if (gBattleCtx[9] == 1) {
                    COUNT_UP(unk32)
                }
                if (gBattleCtx[5] >= 3) {
                    gSave[0].money += gBattleCtx[4];
                    if (gSave[0].money > 99999999) {
                        gSave[0].money = 99999999;
                    }
                    if (gBattleCtx[2] < gSave[0].rec.u28.b.c) {
                        gSave[0].rec.u28.b.c = gBattleCtx[2];
                        gSave[0].rec.u28.b.d = gBattleCtx[3];
                    } else if (gBattleCtx[3] < gSave[0].rec.u28.b.d) {
                        gSave[0].rec.u28.b.c = gBattleCtx[2];
                        gSave[0].rec.u28.b.d = gBattleCtx[3];
                    }
                    D_8010D230[3] = 1;
                    if (gBattleCtx[3] == 0) {
                        D_8010D230[1] = gBattleCtx[2] * 3 + 0xC;
                    }
                    if (gBattleCtx[2] == 1 && gBattleCtx[3] == 0 && !(gSave[0].flags & 0x40)) {
                        if (gSave[0].trophy[0][0] != 0) {
                            gSave[0].flags |= 0x40;
                            gSave[0].unk238 |= 2;
                        }
                    }
                    if (gBattleCtx[2] > 0) {
                        gSave[0].trophy[gBattleCtx[2] - 1][gBattleCtx[3]] |= 1;
                    }
                    if (gBattleCtx[3] == 0) {
                        gSave[0].rec.unk5E |= 0x70;
                    }
                }
            } else {
                COUNT_UP(unk30)
                if (gBattleCtx[8] == 1) {
                    gSave[0].rec.u0.b.unk0 = 0;
                    D_8010D230[1] = 0x18;
                } else if (gBattleCtx[5] < 3) {
                    D_8010D230[1] = 0x1B;
                } else {
                    D_8010D230[1] = 0x1E;
                }
                gSave[0].money += gBattleCtx[4] / gTournamentLossDivisors[gBattleCtx[5]];
                if (gSave[0].money > 99999999) {
                    gSave[0].money = 99999999;
                }
                D_8010D230[3] = 2;
            }
        }
        if (gBattleCtx[5] < 3) {
            n = 2;
            row = (gBattleCtx[2] - 1) * 15;
            row += gBattleCtx[3] * 3;
            row += gBattleCtx[5];
            for (i = 0; i < 2; i++) {
                SAME_MODEL(row)
            }
            if (n >= 2) {
                D_8010D270 = Rng_Range(2);
            } else {
                D_8010D270 = n;
            }
            LOAD_OPPONENT(gTournamentOpponents, gTournamentOpponentStats, row, gTournamentStatSpread[gBattleCtx[2]][1])
            D_8010D230[8] = gTournamentOpponents[row][D_8010D270 * 4];
            D_8010D230[9] = gTournamentOpponents[row][D_8010D270 * 4 + 1];
        } else {
            D_8010D230[7] = 0;
            D_8010D230[8] = 0;
            D_8010D230[9] = 0;
        }
        func_800BF980();
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 19:
        switch (D_8010D1F8[2]) {
        case 0:
            D_8010D230[1] += Rng_Range(3);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 1:
            mx = D_800EF040[D_8010D230[1]].x;
            my = D_800EF040[D_8010D230[1]].y;
            tx = D_800EEF60[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            if (D_8010D230[3] != 0) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
            } else {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
            }
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_8010D1F8[2]++;
            break;
        case 3:
            if (D_8008A756 == 0) {
                D_8010D1F8[2] = 4;
                if (D_8010D230[3] == 0) {
                    D_800884C0 = 1;
                    D_8008A748 = 1;
                }
            }
            break;
        default:
            if (D_8010D230[3] != 0) {
                D_8010D1F8[1] = 0x64;
                Dragon_ApplyGrowth(1, 0, 0, 3, 0, 0, 0);
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                gBattleSetup.unk0 = 1;
                gBattleSetup.unk2 = 1;
                gBattleSetup.unk6 = D_800F1334[gBattleCtx[2]];
                gBattleSetup.unk4 = 0;
                gBattleSetup.unk8 = 0;
                gBattleSetup.unkA = 0;
                gBattleCtx[0] = 0x1000D;
                gBattleCtx[1] = 0x12;
                gBattleCtx[6] = 0;
                gBattleCtx[8] = 0;
                gBattleCtx[7] = 0;
                gBattleCtx[9] = 0;
                gBattleCtx[10] = 0;
                gBattleCtx[11] = 0;
                gBattleCtx[12] = 0;
                gBattleCtx[5]++;
                D_800884C0 = 1;
                gStoryState.w = 0x10009;
                D_8010D1F8[1] = 0x12;
            }
            break;
        }
        switch (D_8010D230[3]) {
        case 0:
            Tournament_DrawPanel(2, 0x10, 0x30, 3, 0, 1, 0, 4, 0, 3, 3);
            break;
        case 1:
            Tournament_DrawPanel(2, 0x10, 0x30, 1, gBattleCtx[4], 3, 0, 0x18, 3, 0, 3);
            break;
        case 2:
            Tournament_DrawPanel(1, 0x10, 0x40, 0,
                                 gBattleCtx[4] / gTournamentLossDivisors[gBattleCtx[5]], 3, 3, 0,
                                 3, 3, 3);
            break;
        }
        TAIL_TALK();
        break;
    case 20:
        func_8001AF50(1, 0x50000000, -0xA0, -0x18, 0x10, 0x12, 0x96, 0x32, 0);
        D_8010D230[6] = 0;
        D_8010D230[7] = 0;
        D_8010D230[5] = 0;
        D_8010D230[7] = gSave[0].rec.u28.b.c;
        if (gSave[0].rec.u28.b.d == 0) {
            if (gSave[0].rec.u28.b.c == 0) {
                D_8010D230[7] = 0;
                D_8010D230[6] = 0;
                D_8010D230[5] = 1;
            } else {
                D_8010D230[7]--;
                D_8010D230[6] = 4;
            }
        } else {
            D_8010D230[6] = gSave[0].rec.u28.b.d - 1;
        }
        if (D_8010D230[5] != 0) {
            D_8010D230[1] = 0x30;
        } else if (D_8010D230[6] == 0) {
            D_8010D230[1] = Rng_Range(3) + 0x2B;
        } else if (D_8010D230[6] == 1) {
            D_8010D230[1] = 0x27;
        } else {
            D_8010D230[1] = Rng_Range(3) + 0x24;
        }
        n = 2;
        gBattleCtx[5] = 0;
        gBattleCtx[2] = D_8010D230[7];
        gBattleCtx[3] = D_8010D230[6];
        gBattleCtx[4] = gTournamentPrizes[D_8010D230[7]][D_8010D230[6]];
        row = gBattleCtx[3];
        gBattleCtx[6] = 0;
        gBattleCtx[8] = 0;
        gBattleCtx[7] = 0;
        gBattleCtx[9] = 0;
        gBattleCtx[10] = 0;
        gBattleCtx[11] = 0;
        gBattleCtx[12] = 0;
        for (i = 0; i < 2; i++) {
            SAME_MODEL(row)
        }
        PICK_PATH()
        LOAD_OPPONENT(gWdcOpponents, gWdcOpponentStats, row, gTournamentStatSpread[gBattleCtx[2]][1])
        D_8010D230[8] = gWdcOpponents[row][D_8010D270 * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][D_8010D270 * 4 + 1];
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 21:
        switch (D_8010D1F8[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            Menu_ResetChoiceBox(0);
            D_8010D230[4] = 0;
            D_8010D1F8[2]++;
        case 1:
            if (D_8008A756 == 0) {
                func_800BF980();
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            mx = D_800EF040[D_8010D230[1]].x;
            my = D_800EF040[D_8010D230[1]].y;
            tx = D_800EEF60[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[5] == 0) {
                    if (D_80092150 != 0) {
                        if (gPadPressed & 0x5000) {
                            Snd_PlaySe(0);
                            D_8010D230[4]++;
                        } else if (gPadPressed & SM_PAD_OK) {
                            Snd_PlaySe(1);
                            if (D_8010D230[4] == 0) {
                                D_8010D1F8[2]++;
                            } else {
                                D_8010D1F8[1] = 6;
                            }
                        } else if (gPadPressed & SM_PAD_BACK) {
                            Snd_PlaySe(4);
                            D_8010D1F8[1] = 6;
                        }
                    }
                    D_8010D230[4] &= 1;
                    Menu_DrawChoiceBox(D_8010D230[4], 0, 2);
                } else if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                    Snd_PlaySe(1);
                    Fade_Start(0x10001, 0x20, 0x60000000, 0);
                    func_8001A840(1, 0, 0x10E, 0x1E);
                    D_8010D1F8[2] = 6;
                }
            }
            break;
        case 3:
            func_800BF980();
            D_8010D1F8[2]++;
        case 4:
            Dlg_DrawText((s32)D_800EF0B0, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                D_8010D1F8[2]++;
            }
            break;
        case 5:
            Dlg_DrawText((s32)D_800EF0B0, 8, 0xB0, -1, -1);
            if (D_8008A756 == 0) {
                D_800884C0 = 1;
                D_8010D1F8[2] = 0x64;
            }
            break;
        case 6:
            mx = D_800EF040[D_8010D230[1]].x;
            my = D_800EF040[D_8010D230[1]].y;
            tx = D_800EEF60[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            if (D_8008A756 == 0) {
                D_800884C0 = 1;
                D_8010D1F8[2] = 0x64;
            }
            break;
        default:
            SETUP_FIGHTER(0)
            SETUP_FIGHTER(1)
            gBattleSetup.unk0 = 1;
            gBattleSetup.unk2 = 1;
            if (gBattleCtx[2] == 0 && gBattleCtx[3] == 0) {
                gBattleSetup.unk6 = 2;
            } else {
                gBattleSetup.unk6 = 2;
            }
            gBattleSetup.unk4 = 0;
            gBattleSetup.unk8 = 0;
            gBattleSetup.unkA = 0;
            gBattleCtx[0] = 0x1000D;
            gBattleCtx[1] = 0x16;
            gBattleCtx[6] = 0;
            gBattleCtx[8] = 0;
            gBattleCtx[7] = 0;
            gBattleCtx[9] = 0;
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            gBattleCtx[5]++;
            D_800884C0 = 1;
            gStoryState.w = 0x10009;
            D_8010D1F8[1] = 0x16;
            break;
        }
#ifndef VERSION_JP
        my = 8;
        if (D_8010D230[5] == 1) {
            my = 4;
        }
#endif
        Tournament_DrawPanel(3, 0x10, 0x18, 2, gTournamentPrizes[gBattleCtx[2]][gBattleCtx[3]], 1,
#ifdef VERSION_JP
                             0, 8, 3, 3, 3);
#else
                             0, my, 3, 3, 3);
#endif
        TAIL_TALK();
        break;
    case 22:
        D_8010D230[5] = 0;
        if (!(gSave[0].rec.u28.w & 0xFFFF0000)) {
            D_8010D230[5] = 1;
        }
        D_8010D230[4] = 0;
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C)
        if (gBattleCtx[6] == 0) {
            if (D_8010D230[5] != 0) {
                D_8010D230[1] = Rng_Range(3) + 0x31;
            } else if (D_8010D230[6] == 0) {
                D_8010D230[1] = 0x21;
            } else if (D_8010D230[6] == 1) {
                D_8010D230[1] = 0x28;
            } else {
                D_8010D230[1] = Rng_Range(3) + 0x21;
            }
            D_8010D230[3] = 0;
            COUNT_UP(unk2E)
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk32)
            }
            gSave[0].money += gBattleCtx[4];
            if (gSave[0].money > 99999999) {
                gSave[0].money = 99999999;
            }
            if (gBattleCtx[2] < gSave[0].rec.u28.b.c) {
                gSave[0].rec.u28.b.c = gBattleCtx[2];
                gSave[0].rec.u28.b.d = gBattleCtx[3];
            } else if (gBattleCtx[3] < gSave[0].rec.u28.b.d) {
                gSave[0].rec.u28.b.c = gBattleCtx[2];
                gSave[0].rec.u28.b.d = gBattleCtx[3];
            }
            if (gBattleCtx[2] == 0 && gBattleCtx[3] == 0 && !(gSave[0].rec.unk5E & 1)) {
                slot = 16;
                for (i = 0; i < 16; i++) {
                    if (gSave[0].champ[i].used == 0) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 16) {
                    for (i = 0; i < 15; i++) {
                        gSave[0].champ[i] = gSave[0].champ[i + 1];
                    }
                    slot = 15;
                }
                for (i = 0; i < TN_NAME_LEN; i++) {
                    gSave[0].champ[slot].name[i] = gSave[0].rec.name[i];
                }
                gSave[0].champ[slot].age = gSave[0].rec.age;
                gSave[0].champ[slot].species = gSave[0].rec.u0.b.unk1;
                for (i = 0; i < 4; i++) {
                    gSave[0].champ[slot].date[i] = gSave[0].date[i];
                }
                gSave[0].champ[slot].used = 1;
                D_8010D230[4] = 1;
                gSave[0].rec.unk5E |= 0x71;
            }
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk30)
            if (gBattleCtx[8] == 1) {
                gSave[0].rec.u0.b.unk0 = 0;
                if (D_8010D230[5] != 0) {
                    D_8010D230[1] = 0x34;
                } else if (D_8010D230[6] == 0) {
                    D_8010D230[1] = 0x2E;
                } else if (D_8010D230[6] == 1) {
                    D_8010D230[1] = 0x29;
                } else {
                    D_8010D230[1] = Rng_Range(3) + 0x18;
                }
            } else {
                if (D_8010D230[5] != 0) {
#ifdef VERSION_JP
                    D_8010D230[1] = 0x35;
#else
                    D_8010D230[1] = Rng_Range(3) + 0x35;
#endif
                } else if (D_8010D230[6] == 0) {
                    D_8010D230[1] = 0x2F;
                } else if (D_8010D230[6] == 1) {
                    D_8010D230[1] = 0x2A;
                } else {
                    D_8010D230[1] = Rng_Range(3) + 0x1B;
                }
                if (D_8010D230[5] != 0) {
                    gSave[0].rec.u28.b.c = 0;
                    gSave[0].rec.u28.b.d = 1;
                }
            }
            gSave[0].money += gBattleCtx[4] / 4;
            if (gSave[0].money > 99999999) {
                gSave[0].money = 99999999;
            }
        }
        func_800BF980();
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 23:
        switch (D_8010D1F8[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 1:
            if (D_8008A756 == 0) {
                func_800BF980();
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            mx = D_800EF040[D_8010D230[1]].x;
            my = D_800EF040[D_8010D230[1]].y;
            tx = D_800EEF60[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                D_8010D1F8[2]++;
            }
            break;
        case 3:
            if (D_8008A756 == 0) {
                D_8010D1F8[2] = 4;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            if (gBattleCtx[6] == 0 && gBattleCtx[2] == 0 && gBattleCtx[3] == 0 &&
                D_8010D230[5] == 0) {
                D_8010D1F8[1] = 0x25;
            } else {
                D_8010D1F8[1] = 0x64;
            }
            break;
        }
        RESULT_PANEL()
        TAIL_TALK();
        break;
    case 24:
        CTX_START(0, 1, gTournamentPrizes[0][1])
        row = gBattleCtx[3];
        n = 2;
        for (i = 0; i < 2; i++) {
            SAME_MODEL(row)
        }
        PICK_PATH()
        LOAD_OPPONENT(gWdcOpponents, gWdcOpponentStats, row, gTournamentStatSpread[gBattleCtx[2]][1])
        D_8010D230[8] = gWdcOpponents[row][D_8010D270 * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][D_8010D270 * 4 + 1];
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_8010D230[5] = 0;
        D_8010D1F8[1]++;
    case 25:
        if (D_8008A756 == 0) {
            D_8010D1F8[1]++;
        }
        Dlg_DrawText((s32)D_800EB404, 8, 0xB0, -1, -1);
        for (i = 0; i < 3; i++) {
            D_80092170[2].unkE = D_800F0B38[i].unk0;
            D_80092170[2].unkF = D_800F0B38[i].unk2;
            D_80092170[2].unk4 = -0x8C;
            D_80092170[2].unk6 = i * 0x18 - 0x5C;
            func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
            if (D_8010D230[1] == i) {
                D_80092170[3].unk12 = 0x1E7;
            } else {
                D_80092170[3].unk12 = 0x1E6;
            }
            D_80092170[3].unk4 = -0x90;
            D_80092170[3].unk6 = i * 0x18 - 0x60;
            func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        }
        func_800193DC(TN_TALK_X, -0x68, D_8010D230[2], 0x48);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 26:
        func_80019130(4);
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 27:
        switch (D_8010D1F8[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 1:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            func_800BF980();
            if (!(gSave[0].flags & 0x10)) {
                D_8010D230[1] = 3;
            } else {
                D_8010D230[1] = Rng_Range(3);
            }
            D_8010D1F8[2]++;
        case 3:
            tx = D_800F0008[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    D_8010D1F8[2]++;
                }
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 4:
            func_800BF980();
            if (!(gSave[0].flags & 0x10)) {
                D_8010D230[1] = 7;
            } else {
                D_8010D230[1] = Rng_Range(3) + 4;
            }
            D_8010D230[4] = 0;
            gSave[0].flags |= 0x10;
            Menu_ResetChoiceBox(0);
            D_8010D1F8[2]++;
        case 5:
            tx = D_800F0008[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                CHOICE_YESNO()
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 6:
            func_800BF980();
            if (D_8010D230[3] == 0) {
                D_8010D230[1] = 8;
            } else {
                D_8010D230[1] = 9;
            }
            D_8010D1F8[2]++;
        case 7:
            tx = D_800F0008[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                D_8010D1F8[2]++;
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 8:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            if (D_8010D230[3] == 0) {
                func_8001A840(1, 0, 0x10E, 0x1E);
            }
            D_8010D1F8[2]++;
        case 9:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
                if (D_8010D230[3] == 0) {
                    D_800884C0 = 1;
                }
            }
            tx = D_800F0008[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        default:
            if (D_8010D230[3] != 0) {
                func_80019130(D_800E48F8);
                D_8010D1F8[1] = 6;
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                SETUP_FINAL(0x1C, 1, gTournamentPrizes[0][1])
                D_8010D1F8[1] = 0x1C;
            }
            break;
        }
        Tournament_DrawPanel(3, 0x10, 0x18, 2, gTournamentPrizes[gBattleCtx[2]][gBattleCtx[3]], 1,
                             0, 8, 3, 3, 3);
        func_800BFC08(0);
        func_800193DC(TN_TALK_X, -0x68, D_8010D230[2], 0x30);
        break;
    case 28:
        func_80019130(4);
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C)
        if (gBattleCtx[6] == 0) {
            D_8010D230[1] = 0xA;
            D_8010D230[3] = 0;
            COUNT_UP(unk2E)
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk32)
            }
            gSave[0].money += gBattleCtx[4];
            if (gSave[0].money > 99999999) {
                gSave[0].money = 99999999;
            }
            gSave[0].rec.u28.b.c = gBattleCtx[2];
            gSave[0].rec.u28.b.d = gBattleCtx[3];
            gSave[0].flags |= 0x20;
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk30)
            if (gBattleCtx[8] == 1) {
                gSave[0].rec.u0.b.unk0 = 0;
                D_8010D230[1] = 0xE;
            } else {
                D_8010D230[1] = Rng_Range(3) + 0xB;
            }
            gSave[0].money += gBattleCtx[4] / 4;
            if (gSave[0].money > 99999999) {
                gSave[0].money = 99999999;
            }
        }
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 29:
        switch (D_8010D1F8[2]) {
        case 0:
            D_8010D230[4] = 0x30;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 1:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            func_800BF980();
            D_8010D1F8[2]++;
        case 3:
            tx = D_800F0008[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                D_8010D1F8[2]++;
            }
            break;
        case 4:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 5:
            func_80019130(D_800E48F8);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[4] = 0x48;
            D_8010D1F8[2]++;
        case 6:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 7:
            func_800BF980();
            D_8010D1F8[2]++;
        case 8:
            if (D_8010D230[3] != 2) {
                Dlg_DrawText((s32)D_800EFC78, 8, 0xB0, -1, -1);
            } else {
#ifdef VERSION_JP
                Dlg_DrawText((s32)D_800EFF70, 8, 0xB0, 13, -1);
#else
                Dlg_DrawText((s32)D_800EFF70, 8, 0xB0, -1, -1);
#endif
            }
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                D_8010D1F8[2]++;
            }
            break;
        case 9:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_8010D1F8[2]++;
        case 10:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            D_8010D1F8[1] = 0x64;
            break;
        }
        if (D_8010D1F8[2] >= 5) {
            RESULT_PANEL()
        }
        func_800BFC08(0);
        func_800193DC(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], D_8010D230[4]);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 30:
        row = 5;
        n = 2;
        CTX_START(0, 0, gTournamentPrizes[0][0])
        for (i = 0; i < 2; i++) {
            SAME_MODEL(row)
        }
        PICK_PATH()
        LOAD_OPPONENT(gWdcOpponents, gWdcOpponentStats, row, gTournamentStatSpread[5][1])
        D_8010D230[8] = gWdcOpponents[row][D_8010D270 * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][D_8010D270 * 4 + 1];
        D_8010D230[5] = 0;
        D_8010D1F8[1]++;
    case 31:
        D_8010D1F8[1]++;
    case 32:
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 33:
        switch (D_8010D1F8[2]) {
        case 0:
            func_800BF980();
            if (!(gSave[0].flags & 4)) {
                D_8010D230[1] = 3;
            } else {
                D_8010D230[1] = Rng_Range(3);
            }
            D_8010D230[6] = 0x48;
            D_8010D1F8[2]++;
        case 1:
#ifdef VERSION_JP
            mx = D_800E9CD8_jp[D_8010D230[1]].x;
            my = D_800E9CD8_jp[D_8010D230[1]].y;
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
#else
            mx = -1;
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, mx);
#endif
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                func_800BFB7C(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    D_8010D1F8[2]++;
                }
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 2:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_8010D1F8[2]++;
        case 3:
#ifdef VERSION_JP
            mx = D_800E9CD8_jp[D_8010D230[1]].x;
            my = D_800E9CD8_jp[D_8010D230[1]].y;
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
#else
            mx = -1;
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, mx);
#endif
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 4:
            func_80019130(8);
            func_80018BBC(4);
            func_800187F4(1);
            func_8001A7B8(0);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[6] = 0x38;
            D_8010D1F8[2]++;
        case 5:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 6:
            func_800BF980();
            if (!(gSave[0].flags & 4)) {
                D_8010D230[1] = 7;
            } else {
                D_8010D230[1] = Rng_Range(3) + 4;
            }
            D_8010D230[4] = 0;
            gSave[0].flags |= 4;
            Menu_ResetChoiceBox(0);
            D_8010D1F8[2]++;
        case 7:
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0) {
                CHOICE_YESNO()
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 8:
            func_800BF980();
            if (D_8010D230[3] == 0) {
                D_8010D230[1] = 8;
            } else {
                D_8010D230[1] = 9;
            }
            D_8010D1F8[2]++;
        case 9:
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                D_8010D1F8[2]++;
            }
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        case 10:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_8010D1F8[2]++;
        case 11:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
                if (D_8010D230[3] == 0) {
                    D_800884C0 = 1;
                    D_8008A748 = 1;
                }
            }
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
            break;
        default:
            if (D_8010D230[3] != 0) {
                func_80018BBC(4);
                func_800187F4(0xA);
                func_800168F4(D_8009DCB8, 0x80160000);
                func_80019130(D_800E48F8);
                func_8001A7B8(0);
                D_8010D1F8[1] = 6;
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                SETUP_FINAL(0x22, 0, gTournamentPrizes[0][0])
#ifdef VERSION_JP
                D_8010D1F8[1] = 0x22;
#endif
            }
            break;
        }
        if (D_8010D1F8[2] >= 4) {
            Tournament_DrawPanel(1, 0x10, 0x40, 0, gBattleCtx[4], 3, 3, 0, 3, 3, 3);
        }
        func_800BFC08(0);
        func_800193DC(TN_TALK_X, -0x68, D_8010D230[2], D_8010D230[6]);
        break;
    case 34:
        func_80019130(8);
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C)
        if (gBattleCtx[6] == 0) {
            D_8010D230[1] = 0xA;
            D_8010D230[3] = 0;
            COUNT_UP(unk2E)
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk32)
            }
            gSave[0].money += gBattleCtx[4];
            if (gSave[0].money > 99999999) {
                gSave[0].money = 99999999;
            }
            gSave[0].rec.u28.b.c = gBattleCtx[2];
            gSave[0].rec.u28.b.d = gBattleCtx[3];
            gSave[0].flags |= 8;
            if (gBattleCtx[2] == 0 && gBattleCtx[3] == 0 && !(gSave[0].rec.unk5E & 1)) {
                slot = 16;
                for (i = 0; i < 16; i++) {
                    if (gSave[0].champ[i].used == 0) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 16) {
                    for (i = 0; i < 15; i++) {
                        gSave[0].champ[i] = gSave[0].champ[i + 1];
                    }
                    slot = 15;
                }
                for (i = 0; i < TN_NAME_LEN; i++) {
                    gSave[0].champ[slot].name[i] = gSave[0].rec.name[i];
                }
                gSave[0].champ[slot].age = gSave[0].rec.age;
                gSave[0].champ[slot].species = gSave[0].rec.u0.b.unk1;
                for (i = 0; i < 4; i++) {
                    gSave[0].champ[slot].date[i] = gSave[0].date[i];
                }
                gSave[0].champ[slot].used = 1;
                gSave[0].rec.unk5E |= 0x71;
            }
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk30)
            if (gBattleCtx[8] == 1) {
                gSave[0].rec.u0.b.unk0 = 0;
                D_8010D230[1] = 0xE;
            } else {
                D_8010D230[1] = Rng_Range(3) + 0xB;
            }
        }
        D_8010D1F8[2] = 0;
        D_8010D1F8[1]++;
    case 35:
        switch (D_8010D1F8[2]) {
        case 0:
            D_8010D230[4] = 0x30;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D1F8[2]++;
        case 1:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        case 2:
            func_800BF980();
            D_8010D1F8[2]++;
        case 3:
            tx = D_800F0AFC[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            func_800BFAE4(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
                D_8010D1F8[2]++;
            }
            break;
        case 4:
            if (D_8008A756 == 0) {
                D_8010D1F8[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            if (D_8010D230[3] == 2) {
                D_8010D1F8[1] = 0x64;
            } else {
                D_8010D1F8[1] = 0x24;
            }
            break;
        }
        func_800BFC08(0);
        func_800193DC(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x38);
        func_80035440(D_80092078, D_8005AC58[D_800972FC], 4);
        break;
    case 36:
        D_8010D230[3] = 0;
        D_8010D1F8[1] = 0x26;
        break;
    case 37:
        D_8010D230[3] = 1;
        D_8010D1F8[1] = 0x26;
        break;
    case 38:
        Ending_Load();
        func_80018CC4(0x30001);
        D_8010D1F8[1] = 0x27;
    case 39:
        if (Ending_Run(D_8010D230[3]) != 0) {
            D_800884C0 = 1;
            D_8010D1F8[1] = 0x64;
        }
        func_8001AF50(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        i = 2;
        D_800931F8[i].unk0 = D_800E4AE4[i * 2][0];
        D_800931F8[i].unkC = D_800E4AE4[i * 2][1];
        D_800931F8[i].unkD = D_800E4AE4[i * 2][2];
        D_800931F8[i].unkE = D_800E4AE4[i * 2][3];
        func_80035360(&D_800931F8[i], D_8008A7D8[D_800972FC], 1);
        func_80018E8C();
        break;
    default:
        func_8001A938();
        D_8010D1F8[0] = 5;
        D_8008A778 = 0x10001;
        break;
    }
    for (i = 0; i < 2; i++) {
        D_80092170[8 + i].unk6 = D_8010D230[0] - 0x78;
        func_80035610(&D_80092170[8 + i], D_8008A7D8[D_800972FC], 1);
    }
}
