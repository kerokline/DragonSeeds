#include "common.h"

/* JP (JP disc) draws rows of 13 glyphs 12 pixels wide. */
#ifdef VERSION_JP
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define ROW_LEN 16
#define ROW_GLYPH_W 8
#endif

#ifdef VERSION_JP
/* JP (JP disc) has another layout of gSave (as in JOB/TM.X JP
   0x800A3B4C): 0xD80 bytes for each element, 0x72 for each entry, and the
   fields after the name 0x10 bytes lower. The fields keep their US names.
   The entry count is a guess. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[0x16];
    /* 0x18 */ u8 unk28;
    /* 0x19 */ u8 unk29;
    /* 0x1A */ u8 unk2A[0x45];
    /* 0x5F */ u8 unk6F;
    /* 0x60 */ u8 unk70;
    /* 0x61 */ u8 unk71;
    /* 0x62 */ u8 unk72;
    /* 0x63 */ u8 unk73;
    /* 0x64 */ u8 unk74;
    /* 0x65 */ u8 unk75;
    /* 0x66 */ u8 unk76;
    /* 0x67 */ u8 unk77;
    /* 0x68 */ u8 unk78;
    /* 0x69 */ u8 unk79;
    /* 0x6A */ u8 unk7A;
    /* 0x6B */ u8 unk7B;
    /* 0x6C */ s16 unk7C;
    /* 0x6E */ s16 unk7E;
    /* 0x70 */ u8 unk80[2];
} Entry;

typedef struct {
    u8 unk0[0x310];
    Entry unk320[23];
    u8 unkD4E[0x32];
} D_80084350_t;
#else
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[0x26];
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A[0x45];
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
    /* 0x80 */ u8 unk80[2];
} Entry;

typedef struct {
    u8 unk0[0x320];
    Entry unk320[25];
    u8 unkFD2[0x2E];
} D_80084350_t;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A784_t;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} D_800AB238_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} D_8008A998_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_80093820_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rect6;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A784_t gVmStep;
extern Pair D_800AB140;
extern s16 D_8008A756;
extern s8 gNowLoading;
extern D_80084350_t gSave[];
extern Tbl gWeaponStats[];
extern Tbl gReflectorStats[];
extern u8 gModelForms[][6];
extern D_800AB238_t gDuelWagers[];
extern D_80084340_t gBattleSetup;
extern D_8008A998_t gBattleCtx;
extern s32 gVmModeState;
extern D_80093820_t gVmWager[];
extern s32 gPadPaused;
extern s32 gMenuFrameTimer;
extern u8 D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];
extern s16 D_800AAD98[][ROW_LEN];
extern Rect6 gMenuButtons[];

void Duel_ResetWager(s32 arg0);
s32 Duel_RunWagerPanel(s32 arg0, s32 arg1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dragon_CalcBattleStats(s32 arg0, s32 arg1);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#define E(p) gSave[p].unk320[gDuelWagers[p].unk18]

/* US 0x800A0D88 (JOB/VM.X) */
void Duel_PlaceWagers(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (gVmStep.unk2 != 0) {
        Duel_ResetWager(0);
        Duel_ResetWager(1);
        D_800AB140.unk4 = 0;
        gVmStep.unk2 = 0;
    }
    switch (D_800AB140.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800AB140.unk4++;
    case 1:
        if (D_8008A756 == 0) {
            D_800AB140.unk4++;
        }
        Duel_RunWagerPanel(1, 0);
        Duel_RunWagerPanel(1, 1);
        break;
    case 2:
        D_800AB140.unk4++;
    case 3:
        res[0] = Duel_RunWagerPanel(0, 0);
        res[1] = Duel_RunWagerPanel(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            D_800AB140.unk4++;
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        D_800AB140.unk4++;
    case 5:
        if (D_8008A756 == 0) {
            gNowLoading = 1;
            D_800AB140.unk4++;
        }
        Duel_RunWagerPanel(1, 0);
        Duel_RunWagerPanel(1, 1);
        break;
    default:
        E(0).unk7C = E(0).unk1;
        E(0).unk7E = gModelForms[E(0).unk29][E(0).unk28];
        E(0).unk70 = gWeaponStats[E(0).unk6F].unk2;
        E(0).unk72 = gWeaponStats[E(0).unk6F].unk4;
        E(0).unk74 = gWeaponStats[E(0).unk6F].unkA;
        E(0).unk76 = gReflectorStats[E(0).unk75].unk2;
        E(0).unk78 = gReflectorStats[E(0).unk75].unk4;
        E(0).unk7A = gReflectorStats[E(0).unk75].unkA;
        E(1).unk7C = E(1).unk1;
        E(1).unk7E = gModelForms[E(1).unk29][E(1).unk28];
        E(1).unk70 = gWeaponStats[E(1).unk6F].unk2;
        E(1).unk72 = gWeaponStats[E(1).unk6F].unk4;
        E(1).unk74 = gWeaponStats[E(1).unk6F].unkA;
        E(1).unk76 = gReflectorStats[E(1).unk75].unk2;
        E(1).unk78 = gReflectorStats[E(1).unk75].unk4;
        E(1).unk7A = gReflectorStats[E(1).unk75].unkA;
        Dragon_CalcBattleStats(0, gDuelWagers[0].unk18);
        Dragon_CalcBattleStats(1, gDuelWagers[1].unk18);
        gBattleSetup.unk0 = 1;
        gBattleSetup.unk2 = 2;
        gBattleSetup.unk6 = 2;
        gBattleSetup.unk4 = 0;
        gBattleCtx.unk0 = 0x10003;
        gBattleCtx.unk4 = 0;
        gBattleCtx.unk14 = 0;
        gBattleCtx.unk8 = 4;
        gBattleCtx.unkC = 4;
        gBattleCtx.unk18 = 0;
        gBattleCtx.unk20 = 0;
        gBattleCtx.unk1C = 0;
        gBattleCtx.unk24 = 0;
        gBattleCtx.unk28 = 0;
        gBattleCtx.unk2C = 0;
        gBattleCtx.unk30 = 0;
        gVmModeState = 0x10003;
        gBattleSetup.unk8 = gDuelWagers[0].unk18;
        gBattleSetup.unkA = gDuelWagers[1].unk18;
        gVmWager[0].unk0 = gDuelWagers[0].unk20;
        gVmWager[0].unk4 = gDuelWagers[0].unk24;
        gVmWager[0].unk8 = gDuelWagers[0].unk18;
        gVmWager[1].unk0 = gDuelWagers[1].unk20;
        gVmWager[1].unk4 = gDuelWagers[1].unk24;
        gVmWager[1].unk8 = gDuelWagers[1].unk18;
        *(s32 *)&gVmStep = 0x10003;
        break;
    }
#ifdef VERSION_JP
    gMenuFrameTimer++;
#else
    if (gPadPaused == 0) {
        gMenuFrameTimer++;
    }
#endif
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    Menu_DrawFrame(1, 0x20, 0x10, 1);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0x38, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < ROW_LEN; j++) {
            Text_DrawGlyph(D_800AAD98[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x28, 3);
        }
    }
    for (i = 0; i < 2; i++) {
        Text_DrawGlyph(i + 0x22, i * 0xA0 + 0x40, 0x50, 3);
        Text_DrawGlyph(0x3A, i * 0xA0 + 0x50, 0x50, 3);
    }
    i = 6;
    Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[i].unk0, gMenuButtons[i].unk2, gMenuButtons[i].unk4,
                  gMenuButtons[i].unk6, gMenuButtons[i].unk8, gMenuButtons[i].unkA, 0x3B0, 0x1E4);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_80092248 + 0x6C, &gOt3[D_800972FC], 1);
}
