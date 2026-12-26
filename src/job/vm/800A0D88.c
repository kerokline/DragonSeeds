#include "vm.h"

/* JP (JP disc) draws rows of 13 glyphs 12 pixels wide. */
#ifdef VERSION_JP
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define ROW_LEN 16
#define ROW_GLYPH_W 8
#endif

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
        gVmSubStep.unk4 = 0;
        gVmStep.s.unk2 = 0;
    }
    switch (gVmSubStep.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gVmSubStep.unk4++;
    case 1:
        if (gFade.unk6 == 0) {
            gVmSubStep.unk4++;
        }
        Duel_RunWagerPanel(1, 0);
        Duel_RunWagerPanel(1, 1);
        break;
    case 2:
        gVmSubStep.unk4++;
    case 3:
        res[0] = Duel_RunWagerPanel(0, 0);
        res[1] = Duel_RunWagerPanel(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            gVmSubStep.unk4++;
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        gVmSubStep.unk4++;
    case 5:
        if (gFade.unk6 == 0) {
            gNowLoading = 1;
            gVmSubStep.unk4++;
        }
        Duel_RunWagerPanel(1, 0);
        Duel_RunWagerPanel(1, 1);
        break;
    default:
        E(0).battleSpecies = E(0).species;
        E(0).battleForm = gModelForms[E(0).stage[1]][E(0).stage[0]];
        E(0).gear[0].unk1 = gWeaponStats[E(0).gear[0].unk0].power;
        E(0).gear[0].unk3 = gWeaponStats[E(0).gear[0].unk0].luck;
        E(0).gear[0].unk5 = gWeaponStats[E(0).gear[0].unk0].type;
        E(0).gear[1].unk1 = gReflectorStats[E(0).gear[1].unk0].rate;
        E(0).gear[1].unk3 = gReflectorStats[E(0).gear[1].unk0].charges;
        E(0).gear[1].unk5 = gReflectorStats[E(0).gear[1].unk0].type;
        E(1).battleSpecies = E(1).species;
        E(1).battleForm = gModelForms[E(1).stage[1]][E(1).stage[0]];
        E(1).gear[0].unk1 = gWeaponStats[E(1).gear[0].unk0].power;
        E(1).gear[0].unk3 = gWeaponStats[E(1).gear[0].unk0].luck;
        E(1).gear[0].unk5 = gWeaponStats[E(1).gear[0].unk0].type;
        E(1).gear[1].unk1 = gReflectorStats[E(1).gear[1].unk0].rate;
        E(1).gear[1].unk3 = gReflectorStats[E(1).gear[1].unk0].charges;
        E(1).gear[1].unk5 = gReflectorStats[E(1).gear[1].unk0].type;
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
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < ROW_LEN; j++) {
            Text_DrawGlyph(gDuelWagerHeadText[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x28, 3);
        }
    }
    for (i = 0; i < 2; i++) {
        Text_DrawGlyph(i + 0x22, i * 0xA0 + 0x40, 0x50, 3);
        Text_DrawGlyph(0x3A, i * 0xA0 + 0x50, 0x50, 3);
    }
    i = 6;
    Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[i].x, gMenuButtons[i].y, gMenuButtons[i].w,
                  gMenuButtons[i].h, gMenuButtons[i].u, gMenuButtons[i].v, 0x3B0, 0x1E4);
    GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    GsSortSprite((u8 *)&gSprites[6] + 0x6C, &gOt3[gActiveBuffer], 1);
}
