#include "common.h"
#include "exe.h"

/* JP (JP disc) draws rows of 13 glyphs 12 pixels wide. */
#ifdef VERSION_JP
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define ROW_LEN 16
#define ROW_GLYPH_W 8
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
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rect6;

extern Pair D_800AB140;
extern Tbl gWeaponStats[];
extern Tbl gReflectorStats[];
extern u8 gModelForms[][6];
extern D_800AB238_t gDuelWagers[];
extern s32 gMenuFrameTimer;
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
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#define E(p) gSave[p].unk320[gDuelWagers[p].unk18]

/* US 0x800A0D88 (JOB/VM.X) */
void Duel_PlaceWagers(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (gVmStep.s.unk2 != 0) {
        Duel_ResetWager(0);
        Duel_ResetWager(1);
        D_800AB140.unk4 = 0;
        gVmStep.s.unk2 = 0;
    }
    switch (D_800AB140.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800AB140.unk4++;
    case 1:
        if (gFade.unk6 == 0) {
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
        if (gFade.unk6 == 0) {
            gNowLoading = 1;
            D_800AB140.unk4++;
        }
        Duel_RunWagerPanel(1, 0);
        Duel_RunWagerPanel(1, 1);
        break;
    default:
        E(0).unk7C = E(0).unk1;
        E(0).unk7E = gModelForms[E(0).unk28[1]][E(0).unk28[0]];
        E(0).unk6F[0].unk1 = gWeaponStats[E(0).unk6F[0].unk0].unk2;
        E(0).unk6F[0].unk3 = gWeaponStats[E(0).unk6F[0].unk0].unk4;
        E(0).unk6F[0].unk5 = gWeaponStats[E(0).unk6F[0].unk0].unkA;
        E(0).unk6F[1].unk1 = gReflectorStats[E(0).unk6F[1].unk0].unk2;
        E(0).unk6F[1].unk3 = gReflectorStats[E(0).unk6F[1].unk0].unk4;
        E(0).unk6F[1].unk5 = gReflectorStats[E(0).unk6F[1].unk0].unkA;
        E(1).unk7C = E(1).unk1;
        E(1).unk7E = gModelForms[E(1).unk28[1]][E(1).unk28[0]];
        E(1).unk6F[0].unk1 = gWeaponStats[E(1).unk6F[0].unk0].unk2;
        E(1).unk6F[0].unk3 = gWeaponStats[E(1).unk6F[0].unk0].unk4;
        E(1).unk6F[0].unk5 = gWeaponStats[E(1).unk6F[0].unk0].unkA;
        E(1).unk6F[1].unk1 = gReflectorStats[E(1).unk6F[1].unk0].unk2;
        E(1).unk6F[1].unk3 = gReflectorStats[E(1).unk6F[1].unk0].unk4;
        E(1).unk6F[1].unk5 = gReflectorStats[E(1).unk6F[1].unk0].unkA;
        Dragon_CalcBattleStats(0, gDuelWagers[0].unk18);
        Dragon_CalcBattleStats(1, gDuelWagers[1].unk18);
        gBattleSetup.unk0 = 1;
        gBattleSetup.unk2 = 2;
        gBattleSetup.unk6 = 2;
        gBattleSetup.unk4 = 0;
        gBattleCtx[0] = 0x10003;
        gBattleCtx[1] = 0;
        gBattleCtx[5] = 0;
        gBattleCtx[2] = 4;
        gBattleCtx[3] = 4;
        gBattleCtx[6] = 0;
        gBattleCtx[8] = 0;
        gBattleCtx[7] = 0;
        gBattleCtx[9] = 0;
        gBattleCtx[10] = 0;
        gBattleCtx[11] = 0;
        gBattleCtx[12] = 0;
        gVmModeState.w = 0x10003;
        gBattleSetup.unk8[0] = gDuelWagers[0].unk18;
        gBattleSetup.unk8[1] = gDuelWagers[1].unk18;
        gVmWager[0].unk0 = gDuelWagers[0].unk20;
        gVmWager[0].unk4 = gDuelWagers[0].unk24;
        gVmWager[0].unk8 = gDuelWagers[0].unk18;
        gVmWager[1].unk0 = gDuelWagers[1].unk20;
        gVmWager[1].unk4 = gDuelWagers[1].unk24;
        gVmWager[1].unk8 = gDuelWagers[1].unk18;
        gVmStep.w = 0x10003;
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
    GsSortSprite(&gSprites[6], &gOt2[D_800972FC], 0);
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
    GsSortSprite(&gSprites[6], &gOt2[D_800972FC], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite((u8 *)&gSprites[6] + 0x6C, &gOt3[D_800972FC], 1);
}
