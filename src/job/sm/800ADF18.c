/* Tournament_Run (US 0x800ADF18, JOB/SM.X). */
#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_LoadBgm(s32 arg0);
void File_Load(char *name, void *dst);
void Lzss_Decode(void *src, void *dst, void *stop);
void Tim_LoadAt(void *tim, s32 x, s32 y, s32 cx, s32 cy);
void DrawSync(s32 arg0);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Tim_LoadBackground(s32 arg0);
void Snd_StopXa(void);
void Portrait_Load(s32 arg0);
void Snd_PlayBgm(s16 arg0);
void Snd_Unload(s32 arg0);
void Snd_PlayXa(s32 arg0);
void Snd_UpdateXa(void);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void printf(char *arg0, s32 arg1);
void Snd_PlaySe(s32 arg0);
s32 Rng_Range(s32 arg0);
s32 Gear_Level(s32 arg0, s32 arg1);
s32 Tournament_PickGear(s32 arg0, s32 arg1);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void Menu_ResetChoiceBox(s32 arg0);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
/* Functions in this overlay. */
void Dragon_CalcDamageEvasion(s32 arg0, s32 arg1);
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);
s32 Menu_OpenScale(s32 arg0, s32 arg1);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Tournament_DrawPanel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                          s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);
void Ending_Load(void);
s32 Ending_Run(s32 arg0);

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
    Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4)

#define COUNT_UP(f) \
    gSave[0].unk320[0].f++; \
    if ((s16)gSave[0].unk320[0].f >= 10000) { \
        gSave[0].unk320[0].f = 9999; \
    }

#define TAIL_TALK() \
    Dlg_AnimateFace(0); \
    Portrait_Draw(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x48); \
    GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4)

/* Count the opponent with the same model. */
#define SAME_MODEL(row) \
    species = gTournamentOpponents[row][i * 4]; \
    if (gSave[0].unk320[0].species == species && \
        gModelForms[gTournamentOpponents[row][i * 4 + 3]] \
                  [gTournamentOpponents[row][i * 4 + 2]] == \
            gModelForms[gSave[0].unk320[0].stage[1]][gSave[0].unk320[0].stage[0]]) { \
        n = (i + 1) & 1; \
        printf(gTournamentModelDebugFormat, i); \
    }

/* Put the opponent in the dragon record of save block 1. */
#define LOAD_OPPONENT(tbl, stats, row, spr) \
    foeSpecies = tbl[row][gTournamentEntry * 4]; \
    type = tbl[row][gTournamentEntry * 4 + 1]; \
    stage = tbl[row][gTournamentEntry * 4 + 2]; \
    path = tbl[row][gTournamentEntry * 4 + 3]; \
    gSave[1].unk320[0].species = foeSpecies; \
    gSave[1].unk320[0].type = type; \
    gSave[1].unk320[0].stage[0] = stage; \
    gSave[1].unk320[0].stage[1] = path; \
    gSave[1].unk320[0].unk36 = stats[row].weight; \
    gSave[1].unk320[0].unk38 = stats[row].weightFrac; \
    gSave[1].unk320[0].unk3A = stats[row].hp; \
    gSave[1].unk320[0].unk3C = 0; \
    gSave[1].unk320[0].unk3E = stats[row].speed; \
    gSave[1].unk320[0].unk40 = 0; \
    gSave[1].unk320[0].unk42 = stats[row].muscle; \
    gSave[1].unk320[0].unk44 = 0; \
    gSave[1].unk320[0].unk46 = stats[row].special; \
    gSave[1].unk320[0].unk48 = 0; \
    gSave[1].unk320[0].attacks = stats[row].attacks; \
    weight = gSave[1].unk320[0].unk36 * 100 + gSave[1].unk320[0].unk38; \
    i = gTournamentStatSpread[gBattleCtx[2]][0] * 100 + spr; \
    weight += Rng_Range(i + 1); \
    if (weight > 99989) { \
        gSave[1].unk320[0].unk36 = 999; \
        gSave[1].unk320[0].unk38 = 90; \
    } else { \
        gSave[1].unk320[0].unk36 = weight / 100; \
        gSave[1].unk320[0].unk38 = weight % 100; \
    } \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][2] + 1); \
    gSave[1].unk320[0].unk3A += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][3] + 1); \
    gSave[1].unk320[0].unk3E += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][4] + 1); \
    gSave[1].unk320[0].unk42 += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][5] + 1); \
    gSave[1].unk320[0].unk46 += i; \
    i = Rng_Range(gTournamentStatSpread[gBattleCtx[2]][6] + 1); \
    gSave[1].unk320[0].attacks += i; \
    gSave[1].unk320[0].gear[0].unk0 = Tournament_PickGear(0, stats[row].gearTier); \
    gSave[1].unk320[0].gear[1].unk0 = Tournament_PickGear(1, stats[row].gearTier); \
    Dragon_CalcDamageEvasion(1, 0); \
    switch (gModelForms[path][stage]) { \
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
    gSave[n].unk320[0].battleSpecies = gSave[n].unk320[0].species; \
    gSave[n].unk320[0].battleForm = gModelForms[gSave[n].unk320[0].stage[1]][gSave[n].unk320[0].stage[0]]; \
    gSave[n].unk320[0].gear[0].unk1 = gWeaponStats[gSave[n].unk320[0].gear[0].unk0].power; \
    gSave[n].unk320[0].gear[0].unk3 = gWeaponStats[gSave[n].unk320[0].gear[0].unk0].luck; \
    gSave[n].unk320[0].gear[0].unk4 = Gear_Level(0, gSave[n].unk320[0].gear[0].unk0); \
    gSave[n].unk320[0].gear[0].unk5 = gWeaponStats[gSave[n].unk320[0].gear[0].unk0].type; \
    gSave[n].unk320[0].gear[1].unk1 = gReflectorStats[gSave[n].unk320[0].gear[1].unk0].rate; \
    gSave[n].unk320[0].gear[1].unk3 = gReflectorStats[gSave[n].unk320[0].gear[1].unk0].charges; \
    gSave[n].unk320[0].gear[1].unk4 = Gear_Level(1, gSave[n].unk320[0].gear[1].unk0); \
    gSave[n].unk320[0].gear[1].unk5 = gReflectorStats[gSave[n].unk320[0].gear[1].unk0].type;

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
        gTournamentEntry = Rng_Range(2); \
    } else { \
        gTournamentEntry = n; \
    }

#define SETUP_FINAL(next, rank, prize) \
    gBattleSetup.unk0 = 1; \
    gBattleSetup.unk2 = 1; \
    gBattleSetup.unk4 = 0; \
    gBattleSetup.unk6 = 2; \
    gBattleSetup.unk8[0] = 0; \
    gBattleSetup.unk8[1] = 0; \
    gBattleCtx[0] = 0x1000D; \
    gBattleCtx[1] = next; \
    CTX_START(0, rank, prize) \
    gNowLoading = 1; \
    gStoryState.w = 0x10009;

#define CHOICE_YESNO() \
    if (gChoiceBox.unk8 != 0) { \
        if (gPadPressed & 0x5000) { \
            Snd_PlaySe(0); \
            D_8010D230[4]++; \
        } else if (gPadPressed & SM_PAD_OK) { \
            Snd_PlaySe(1); \
            if (D_8010D230[4] == 0) { \
                D_8010D230[3] = 0; \
                gSceneState[2]++; \
            } else { \
                D_8010D230[3] = 1; \
                gSceneState[2]++; \
            } \
        } else if (gPadPressed & SM_PAD_BACK) { \
            Snd_PlaySe(4); \
            D_8010D230[3] = 1; \
            gSceneState[2]++; \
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
    GlyphS *tx;
    s32 my;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Snd_LoadBgm(0xA);
        File_Load(gTournamentPicturesFile, PS1_ADDR(0x80160000));
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        PANEL_DLG();
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Portrait_Load(gTownPortraits[5]);
        Tim_LoadBackground(gTownBackgrounds[5]);
        base = PS1_ADDR(0x80160000);
        i = *(s32 *)(base + 0x38);
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x280, 0, 0x2C0, 0x1F0);
        DrawSync(0);
        i = *(s32 *)(base + 0x34);
        Lzss_Decode(i + base, PS1_ADDR(0x80120000), 0);
        Tim_LoadAt(PS1_ADDR(0x80120000), 0x1C0, 0xF0, 0x2C0, 0x1F0);
        DrawSync(0);
        Snd_PlayBgm(0);
        gSmScene.s.unk2 = 0;
    }
    switch (gSceneState[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8010D230[4] = 0;
        D_8010D230[0] = 0x110;
        gSceneState[1]++;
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
            if (!(gSave[0].unkC4E & 1)) {
                gSceneState[1] = 2;
            } else {
                gSceneState[1] = 4;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x48);
        PANEL_DLG();
        SMOOTH_SLIDE(14, 0, D_8010D230[0]);
        for (i = 0; i < 2; i++) {
            Sprite_Set(8, 1, gTournamentPanelSprites[i].x, gTournamentPanelSprites[i].y, 0x1000000, 0,
                          gTournamentPanelSprites[i].unk6 + D_8010D230[0], 0x100, gTournamentPanelSprites[i].unk4, 0,
                          (u8)gTournamentPanelSprites[i].y, 0x2C0, 0x1F0);
            Sprite_Set(9, 1, gTournamentPanelSprites[i].x + 0x80, gTournamentPanelSprites[i].y, 0x1000000, 0x100,
                          gTournamentPanelSprites[i].unk6 + D_8010D230[0], 0x40, gTournamentPanelSprites[i].unk4, 0,
                          (u8)gTournamentPanelSprites[i].y, 0x2C0, 0x1F0);
            GsSortSprite(&gSprites[8], &gOt2[gActiveBuffer], 0);
            GsSortSprite(&gSprites[9], &gOt2[gActiveBuffer], 0);
        }
        SMOOTH_SLIDE_END();
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        break;
    case 2:
        gForestWildCursor[0] = 0;
        gForestWildCursor[1] = 0;
        Menu_ResetChoiceBox(0);
        gSave[0].unkC4E |= 1;
        gSceneState[1]++;
    case 3:
        switch (gForestWildCursor[0]) {
        case 0:
            Dlg_ResetText();
            D_8010D230[5] = 0;
            gForestWildCursor[0]++;
        case 1:
            Dlg_DrawText(gTournamentFirstText, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (gChoiceBox.unk8 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            gForestWildCursor[0] = 2;
                        } else {
                            gForestWildCursor[0] = 0xA;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        gForestWildCursor[0] = 0xA;
                    }
                }
                D_8010D230[5] &= 1;
                Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            }
            break;
        case 2:
            Dlg_ResetText();
            gForestWildCursor[0]++;
        case 3:
            Dlg_DrawText(gTournamentIntroText, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gForestWildCursor[0]++;
                }
            }
            break;
        default:
            gSceneState[1] = 6;
            break;
        }
        TAIL_TALK();
        break;
    case 4:
        gForestWildCursor[0] = 0;
        gForestWildCursor[1] = 0;
        gSceneState[1]++;
    case 5:
        switch (gForestWildCursor[0]) {
        case 0:
            Dlg_ResetText();
            gForestWildCursor[1] = Rng_Range(3);
            gForestWildCursor[0]++;
        case 1:
            mx = -1;
            if (gForestWildCursor[1] == 0) {
                mx = TN_MARK_5;
            }
            if (gForestWildCursor[1] == 2) {
                mx = 0;
            }
            tx = gTournamentGreetTexts[gForestWildCursor[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gForestWildCursor[0]++;
                }
            }
            break;
        case 2:
            if (gSave[0].unk320[0].rank[0] == 0 && gSave[0].unk320[0].rank[1] == 0 &&
                gSave[0].unk320[0].kind == 1 && gSave[0].unk320[0].awake == 1 && gSave[0].unk228[3] < 0x10) {
                Dlg_ResetText();
                D_8010D230[6] = Rng_Range(3);
                gForestWildCursor[0]++;
            } else {
                gForestWildCursor[0] = 0x64;
            }
            D_8010D230[6] &= 3;
            printf(gTournamentChampionDebugFormat, D_8010D230[6]);
            break;
        case 3:
            tx = gTournamentChampionTexts[D_8010D230[6]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[6] == 0) {
                    Dlg_DrawPageIcon(4);
                    if (gPadPressed & SM_PAD_CLOSE) {
                        Snd_PlaySe(3);
                        gForestWildCursor[0]++;
                    }
                } else if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                    gForestWildCursor[0]++;
                }
            }
            break;
        case 4:
            if (D_8010D230[6] == 0) {
                gSceneState[1] = 0x14;
                break;
            }
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            gForestWildCursor[0]++;
        case 5:
            if (gFade.unk6 == 0) {
                gSceneState[1] = 0x64;
            }
            tx = gTournamentChampionTexts[D_8010D230[6]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            break;
        default:
            gSceneState[1] = 6;
            break;
        }
        TAIL_TALK();
        break;
    case 6:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Dlg_ResetText();
        gSprites[2].my = 8;
        gSprites[2].mx = 0;
        gSprites[2].scaley = 0;
        gSprites[3].mx = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        gSceneState[1]++;
    case 7:
        Dlg_DrawText(gTournamentMenuText, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            SMOOTH_PLACE(2040, 0, D_8010D230[3]);
            for (i = 0; i < 3; i++) {
                gSprites[2].scaley = gSprites[3].scaley = Menu_OpenScale(D_8010D230[3], i);
                gSprites[2].u = gTournamentMenuUv[i][0];
                gSprites[2].v = gTournamentMenuUv[i][2];
                WIDE_ANCHOR(WIDE_LEFT);
                gSprites[2].x = -0x8C;
                gSprites[2].y = i * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[2], i * 2, 0);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
                gSprites[3].cy = 0x1E6;
                gSprites[3].x = -0x90;
                gSprites[3].y = i * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[3], i * 2 + 1, 0);
                GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
                WIDE_ANCHOR(WIDE_CENTER);
            }
            if (TN_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 0xA) {
                gSceneState[1]++;
            }
        }
        TAIL_TALK();
        break;
    case 8:
        D_8010D230[1] = 0;
        gSprites[2].mx = 0;
        gSprites[2].my = 0;
        gSprites[2].scaley = 0x1000;
        gSprites[3].mx = 0;
        gSprites[3].my = 0;
        gSprites[3].scaley = 0x1000;
        gSceneState[1]++;
    case 9:
        Dlg_DrawText(gTournamentMenuText, 8, 0xB0, -1, -1);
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
                gSceneState[1] = 0xE;
                if (gSave[0].unk228[3] >= 0x12) {
                    D_8010D230[6] = 0;
                } else if (gSave[0].unk320[0].kind == 0) {
                    D_8010D230[6] = 1;
                } else if (gSave[0].unk320[0].kind == 2) {
                    D_8010D230[6] = 2;
                } else if (gSave[0].unk320[0].awake == 0) {
                    D_8010D230[6] = 3;
                } else if (gSave[0].unk320[0].gear[0].unk0 >= 0x64 || gSave[0].unk320[0].gear[1].unk0 >= 0x4E) {
                    D_8010D230[6] = 4;
                } else if (gSave[0].unk320[0].rank[0] == 0) {
                    if (gSave[0].unk320[0].rank[1] == 0) {
                        gSceneState[1] = 0x14;
                    } else if (gSave[0].unk320[0].rank[1] == 1) {
                        if (!(gSave[0].unkC4E & 8)) {
                            gSceneState[1] = 0x1E;
                        } else {
                            gSceneState[1] = 0x14;
                        }
                    } else if (gSave[0].unk320[0].rank[1] == 2) {
                        if (!(gSave[0].unkC4E & 0x20)) {
                            gSceneState[1] = 0x18;
                        } else {
                            gSceneState[1] = 0x14;
                        }
                    } else {
                        gSceneState[1] = 0x14;
                    }
                } else if (gSave[0].unk320[0].rank[0] == 1 && gSave[0].unk320[0].rank[1] == 0) {
                    gSceneState[1] = 0x14;
                } else {
                    gSceneState[1] = 0x10;
                }
                break;
            case 1:
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                gSceneState[1] = 0xA;
                break;
            case 2:
            default:
                gSceneState[1] = 0xC;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            gSceneState[1] = 0xA;
        }
        for (i = 0; i < 3; i++) {
            gSprites[2].u = gTournamentMenuUv[i][0];
            gSprites[2].v = gTournamentMenuUv[i][2];
            WIDE_ANCHOR(WIDE_LEFT);
            gSprites[2].x = -0x8C;
            gSprites[2].y = i * 0x18 - 0x5C;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            if (D_8010D230[1] == i) {
                gSprites[3].cy = 0x1E7;
            } else {
                gSprites[3].cy = 0x1E6;
            }
            gSprites[3].x = -0x90;
            gSprites[3].y = i * 0x18 - 0x60;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        TAIL_TALK();
        break;
    case 10:
        Dlg_ResetText();
        D_8010D230[0] = 0;
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 11:
        Dlg_DrawText(gTournamentLeaveText, 8, 0xB0, -1, -1);
        switch (gSceneState[2]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[2]++;
            }
            break;
        case 1:
            if (gFade.unk6 == 0) {
                gSceneState[2] = 2;
            }
            break;
        default:
            gSceneState[1] = 0x64;
            break;
        }
        TAIL_TALK();
        break;
    case 12:
        Dlg_ResetText();
        gSceneState[1]++;
    case 13:
        Dlg_DrawText(gTournamentRulesText, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone != 0) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                gSceneState[1] = 6;
            }
        }
        TAIL_TALK();
        break;
    case 14:
        Dlg_ResetText();
        gSceneState[1]++;
    case 15:
        my = -1;
#ifdef VERSION_JP
        if (D_8010D230[6] == 3) {
            my = 0;
        }
        tx = gTournamentRefusedTexts[D_8010D230[6]];
        Dlg_DrawText(tx, 8, 0xB0, -1, my);
#else
        tx = gTournamentRefusedTexts[D_8010D230[6]];
        Dlg_DrawText(tx, 8, 0xB0, my, my);
#endif
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone != 0) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                gSceneState[1] = 6;
            }
        }
        TAIL_TALK();
        break;
    case 16:
        Box_Set(1, 0x50000000, -0xA0, -0x18, 0x10, 0x12, 0x96, 0x32, 0);
        D_8010D230[7] = gSave[0].unk320[0].rank[0];
        if (gSave[0].unk320[0].rank[1] == 0) {
            D_8010D230[7]--;
            D_8010D230[6] = 4;
        } else {
            D_8010D230[6] = gSave[0].unk320[0].rank[1] - 1;
        }
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 17:
        switch (gSceneState[2]) {
        case 0:
            Dlg_ResetText();
            gSceneState[2]++;
        case 1:
            Dlg_DrawText(gTournamentRankPickText, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    gSceneState[2]++;
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSceneState[1] = 6;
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
                    s32 t1 = gFrameCount * 8;
                    n = t1 & 0xFF;
                    if (t1 & 0x80) {
                        species = 0x11F - n;
                    } else {
                        species = n + 0x20;
                    }
                }
                gBoxes[1].y = -0x16;
                gBoxes[1].r = gBoxes[1].g = gBoxes[1].b = species;
                gBoxes[1].x = D_8010D230[6] * 0x18 - 0x80;
                WIDE_ANCHOR(WIDE_LEFT);
                SMOOTH_PULSE(1, D_8010D230[6]);
                GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
                WIDE_ANCHOR(WIDE_CENTER);
            }
            break;
        case 2:
            Dlg_ResetText();
            D_8010D230[5] = 0;
            Menu_ResetChoiceBox(0);
            if (D_8010D230[6] == 0) {
                D_8010D230[8] = D_8010D230[7];
            } else {
                D_8010D230[8] = Rng_Range(3) + 4;
            }
            gSceneState[2]++;
        case 3:
            my = -1;
            if (D_8010D230[8] == 1) {
                my = TN_MARK_17;
            }
            tx = gTournamentRankTexts[D_8010D230[8]];
            Dlg_DrawText(tx, 8, 0xB0, -1, my);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (gChoiceBox.unk8 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            gSceneState[2]++;
                        } else {
                            gSceneState[2] = 0;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        gSceneState[2] = 0;
                    }
                }
                D_8010D230[5] &= 1;
                Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            }
            gBoxes[1].y = -0x16;
            gBoxes[1].r = gBoxes[1].g = gBoxes[1].b = 0x80;
            gBoxes[1].x = D_8010D230[6] * 0x18 - 0x80;
            WIDE_ANCHOR(WIDE_LEFT);
            SMOOTH_PULSE(1, D_8010D230[6]);
            GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
            WIDE_ANCHOR(WIDE_CENTER);
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 5:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
            WIDE_ANCHOR(WIDE_CENTER);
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
            gSceneState[1]++;
            break;
        }
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(5, 0, 0x340, 0x100, 0, TN_CLASS_X, 0x20, gTournamentPanelRects[D_8010D230[7]][0],
                      gTournamentPanelRects[D_8010D230[7]][1], gTournamentPanelRects[D_8010D230[7]][2],
                      gTournamentPanelRects[D_8010D230[7]][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
#ifndef VERSION_JP
        Sprite_Set(5, 0, 0x340, 0x100, 0, gTournamentPanelRects[D_8010D230[7]][0] + 0x18, 0x20, 0x30,
                      0x18, 0x30, 0, 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
#endif
        Sprite_Set(5, 0, 0x340, 0x100, 0, TN_RANK_X, 0x4C, gTournamentPanelRects[4][0], gTournamentPanelRects[4][1],
                      gTournamentPanelRects[4][2], gTournamentPanelRects[4][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        for (i = 0; i < 5; i++) {
            Sprite_Set(5, 0, 0x340, 0x100, 0, i * 0x18 + 0x20, 0x60, 0x10, 0x18,
                          gTournamentPanelRects[5][2] + i * 16, gTournamentPanelRects[5][3], 0x380, 0x1E5);
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        }
        Sprite_Set(5, 0, 0x340, 0x100, 0, TN_CLASS_X, 0x7C, gTournamentPanelRects[6][0], gTournamentPanelRects[6][1],
                      gTournamentPanelRects[6][2], gTournamentPanelRects[6][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        i = gTournamentPrizes[D_8010D230[7]][D_8010D230[6]];
        Num_SplitDigits(&i, digits);
        for (i = 0; i < 5; i++) {
            if (i != 0 || digits[3] != 0) {
                if (i != 1 || digits[4] != 0 || digits[3] != 0) {
                    if (i != 2 || digits[5] != 0 || digits[4] != 0 || digits[3] != 0) {
                        if (i != 3 || digits[6] != 0 || digits[5] != 0 || digits[4] != 0 ||
                            digits[3] != 0) {
                            Sprite_Set(5, 0, 0x340, 0x100, 0, i * 16 + 0x28, 0x90, 0x10, 0x18,
                                          gTournamentPanelRects[7][2] + digits[i + 3] * 16,
                                          gTournamentPanelRects[7][3], 0x380, 0x1E5);
                            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
                        }
                    }
                }
            }
        }
        Sprite_Set(5, 0, 0x340, 0x100, 0, 0x78, 0x90, gTournamentPanelRects[8][0], gTournamentPanelRects[8][1],
                      gTournamentPanelRects[8][2], gTournamentPanelRects[8][3], 0x380, 0x1E5);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 3);
        for (i = 0; i < 3; i++) {
#ifdef VERSION_JP
            Sprite_Set(5, 0, 0x380, 0x1B0, 0, 0x10, i * 0x30 + 0x18, 0xA0, 0x30, 0, 0x1B0,
                          0x390, 0x1E4);
#else
            Sprite_Set(5, 0, 0x390, 0x170, 0, 0x10, i * 0x30 + 0x18, 0xA8, 0x30, 0x40, 0x70,
                          0x390, 0x1E4);
#endif
            GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 4);
        }
        WIDE_ANCHOR(WIDE_CENTER);
        TAIL_TALK();
        break;
    case 18:
        D_8010D230[1] = 0;
        D_8010D230[3] = 0;
        if (gBattleCtx[5] != 0) {
            Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
            COUNT_UP(unk2C[0])
            if (gBattleCtx[6] == 0) {
                D_8010D230[1] = gBattleCtx[5] * 3;
                COUNT_UP(unk2C[1])
                if (gBattleCtx[9] == 1) {
                    COUNT_UP(unk2C[3])
                }
                if (gBattleCtx[5] >= 3) {
                    gSave[0].unk224 += gBattleCtx[4];
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    if (gBattleCtx[2] < gSave[0].unk320[0].rank[0]) {
                        gSave[0].unk320[0].rank[0] = gBattleCtx[2];
                        gSave[0].unk320[0].rank[1] = gBattleCtx[3];
                    } else if (gBattleCtx[3] < gSave[0].unk320[0].rank[1]) {
                        gSave[0].unk320[0].rank[0] = gBattleCtx[2];
                        gSave[0].unk320[0].rank[1] = gBattleCtx[3];
                    }
                    D_8010D230[3] = 1;
                    if (gBattleCtx[3] == 0) {
                        D_8010D230[1] = gBattleCtx[2] * 3 + 0xC;
                    }
                    if (gBattleCtx[2] == 1 && gBattleCtx[3] == 0 && !(gSave[0].unkC4E & 0x40)) {
                        if (gSave[0].unkFD4[0][0] != 0) {
                            gSave[0].unkC4E |= 0x40;
                            gSave[0].unk238 |= 2;
                        }
                    }
                    if (gBattleCtx[2] > 0) {
                        gSave[0].unkFD4[gBattleCtx[2] - 1][gBattleCtx[3]] |= 1;
                    }
                    if (gBattleCtx[3] == 0) {
                        gSave[0].unk320[0].greetBits |= 0x70;
                    }
                }
            } else {
                COUNT_UP(unk2C[2])
                if (gBattleCtx[8] == 1) {
                    gSave[0].unk320[0].kind = 0;
                    D_8010D230[1] = 0x18;
                } else if (gBattleCtx[5] < 3) {
                    D_8010D230[1] = 0x1B;
                } else {
                    D_8010D230[1] = 0x1E;
                }
                gSave[0].unk224 += gBattleCtx[4] / gTournamentLossDivisors[gBattleCtx[5]];
                if (gSave[0].unk224 > 99999999) {
                    gSave[0].unk224 = 99999999;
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
                gTournamentEntry = Rng_Range(2);
            } else {
                gTournamentEntry = n;
            }
            LOAD_OPPONENT(gTournamentOpponents, gTournamentOpponentStats, row, gTournamentStatSpread[gBattleCtx[2]][1])
            D_8010D230[8] = gTournamentOpponents[row][gTournamentEntry * 4];
            D_8010D230[9] = gTournamentOpponents[row][gTournamentEntry * 4 + 1];
        } else {
            D_8010D230[7] = 0;
            D_8010D230[8] = 0;
            D_8010D230[9] = 0;
        }
        Dlg_ResetText();
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 19:
        switch (gSceneState[2]) {
        case 0:
            D_8010D230[1] += Rng_Range(3);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 1:
            mx = gTournamentMapPos[D_8010D230[1]].x;
            my = gTournamentMapPos[D_8010D230[1]].y;
            tx = gTournamentCommentTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                gSceneState[2]++;
            }
            break;
        case 2:
            if (D_8010D230[3] != 0) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
            } else {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
            }
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gSceneState[2]++;
            break;
        case 3:
            if (gFade.unk6 == 0) {
                gSceneState[2] = 4;
                if (D_8010D230[3] == 0) {
                    gNowLoading = 1;
                    gVsLoadPending = 1;
                }
            }
            break;
        default:
            if (D_8010D230[3] != 0) {
                gSceneState[1] = 0x64;
                Dragon_ApplyGrowth(1, 0, 0, 3, 0, 0, 0);
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                gBattleSetup.unk0 = 1;
                gBattleSetup.unk2 = 1;
                gBattleSetup.unk6 = gTournamentArenas[gBattleCtx[2]];
                gBattleSetup.unk4 = 0;
                gBattleSetup.unk8[0] = 0;
                gBattleSetup.unk8[1] = 0;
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
                gNowLoading = 1;
                gStoryState.w = 0x10009;
                gSceneState[1] = 0x12;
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
        Box_Set(1, 0x50000000, -0xA0, -0x18, 0x10, 0x12, 0x96, 0x32, 0);
        D_8010D230[6] = 0;
        D_8010D230[7] = 0;
        D_8010D230[5] = 0;
        D_8010D230[7] = gSave[0].unk320[0].rank[0];
        if (gSave[0].unk320[0].rank[1] == 0) {
            if (gSave[0].unk320[0].rank[0] == 0) {
                D_8010D230[7] = 0;
                D_8010D230[6] = 0;
                D_8010D230[5] = 1;
            } else {
                D_8010D230[7]--;
                D_8010D230[6] = 4;
            }
        } else {
            D_8010D230[6] = gSave[0].unk320[0].rank[1] - 1;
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
        D_8010D230[8] = gWdcOpponents[row][gTournamentEntry * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][gTournamentEntry * 4 + 1];
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 21:
        switch (gSceneState[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            Menu_ResetChoiceBox(0);
            D_8010D230[4] = 0;
            gSceneState[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                Dlg_ResetText();
                gSceneState[2]++;
            }
            break;
        case 2:
            mx = gTournamentMapPos[D_8010D230[1]].x;
            my = gTournamentMapPos[D_8010D230[1]].y;
            tx = gTournamentCommentTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[5] == 0) {
                    if (gChoiceBox.unk8 != 0) {
                        if (gPadPressed & 0x5000) {
                            Snd_PlaySe(0);
                            D_8010D230[4]++;
                        } else if (gPadPressed & SM_PAD_OK) {
                            Snd_PlaySe(1);
                            if (D_8010D230[4] == 0) {
                                gSceneState[2]++;
                            } else {
                                gSceneState[1] = 6;
                            }
                        } else if (gPadPressed & SM_PAD_BACK) {
                            Snd_PlaySe(4);
                            gSceneState[1] = 6;
                        }
                    }
                    D_8010D230[4] &= 1;
                    Menu_DrawChoiceBox(D_8010D230[4], 0, 2);
                } else if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                    Snd_PlaySe(1);
                    Fade_Start(0x10001, 0x20, 0x60000000, 0);
                    Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                    gSceneState[2] = 6;
                }
            }
            break;
        case 3:
            Dlg_ResetText();
            gSceneState[2]++;
        case 4:
            Dlg_DrawText(gTournamentGoodLuckText, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[2]++;
            }
            break;
        case 5:
            Dlg_DrawText(gTournamentGoodLuckText, 8, 0xB0, -1, -1);
            if (gFade.unk6 == 0) {
                gNowLoading = 1;
                gSceneState[2] = 0x64;
            }
            break;
        case 6:
            mx = gTournamentMapPos[D_8010D230[1]].x;
            my = gTournamentMapPos[D_8010D230[1]].y;
            tx = gTournamentCommentTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            if (gFade.unk6 == 0) {
                gNowLoading = 1;
                gSceneState[2] = 0x64;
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
            gBattleSetup.unk8[0] = 0;
            gBattleSetup.unk8[1] = 0;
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
            gNowLoading = 1;
            gStoryState.w = 0x10009;
            gSceneState[1] = 0x16;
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
        if (gSave[0].unk320[0].rank[0] == 0 && gSave[0].unk320[0].rank[1] == 0) {
            D_8010D230[5] = 1;
        }
        D_8010D230[4] = 0;
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C[0])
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
            COUNT_UP(unk2C[1])
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk2C[3])
            }
            gSave[0].unk224 += gBattleCtx[4];
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
            if (gBattleCtx[2] < gSave[0].unk320[0].rank[0]) {
                gSave[0].unk320[0].rank[0] = gBattleCtx[2];
                gSave[0].unk320[0].rank[1] = gBattleCtx[3];
            } else if (gBattleCtx[3] < gSave[0].unk320[0].rank[1]) {
                gSave[0].unk320[0].rank[0] = gBattleCtx[2];
                gSave[0].unk320[0].rank[1] = gBattleCtx[3];
            }
            if (gBattleCtx[2] == 0 && gBattleCtx[3] == 0 && !(gSave[0].unk320[0].greetBits & 1)) {
                slot = 16;
                for (i = 0; i < 16; i++) {
                    if (gSave[0].unkC54[i].unk34 == 0) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 16) {
                    for (i = 0; i < 15; i++) {
                        gSave[0].unkC54[i] = gSave[0].unkC54[i + 1];
                    }
                    slot = 15;
                }
                for (i = 0; i < TN_NAME_LEN; i++) {
                    gSave[0].unkC54[slot].unk0[i] = gSave[0].unk320[0].name[i];
                }
                gSave[0].unkC54[slot].unk20 = gSave[0].unk320[0].age[0];
                gSave[0].unkC54[slot].unk22 = gSave[0].unk320[0].species;
                for (i = 0; i < 4; i++) {
                    gSave[0].unkC54[slot].unk24[i] = gSave[0].unk228[i];
                }
                gSave[0].unkC54[slot].unk34 = 1;
                D_8010D230[4] = 1;
                gSave[0].unk320[0].greetBits |= 0x71;
            }
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk2C[2])
            if (gBattleCtx[8] == 1) {
                gSave[0].unk320[0].kind = 0;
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
                    D_8010D230[1] = RULE(RULE_WDC_LINES, Rng_Range(3) + 0x35, 0x35);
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
                    gSave[0].unk320[0].rank[0] = 0;
                    gSave[0].unk320[0].rank[1] = 1;
                }
            }
            gSave[0].unk224 += gBattleCtx[4] / 4;
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
        }
        Dlg_ResetText();
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 23:
        switch (gSceneState[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                Dlg_ResetText();
                gSceneState[2]++;
            }
            break;
        case 2:
            mx = gTournamentMapPos[D_8010D230[1]].x;
            my = gTournamentMapPos[D_8010D230[1]].y;
            tx = gTournamentCommentTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[2]++;
            }
            break;
        case 3:
            if (gFade.unk6 == 0) {
                gSceneState[2] = 4;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            if (gBattleCtx[6] == 0 && gBattleCtx[2] == 0 && gBattleCtx[3] == 0 &&
                D_8010D230[5] == 0) {
                gSceneState[1] = 0x25;
            } else {
                gSceneState[1] = 0x64;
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
        D_8010D230[8] = gWdcOpponents[row][gTournamentEntry * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][gTournamentEntry * 4 + 1];
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_8010D230[5] = 0;
        gSceneState[1]++;
    case 25:
        if (gFade.unk6 == 0) {
            gSceneState[1]++;
        }
        Dlg_DrawText(gTournamentMenuText, 8, 0xB0, -1, -1);
        for (i = 0; i < 3; i++) {
            gSprites[2].u = gTournamentMenuUv[i][0];
            gSprites[2].v = gTournamentMenuUv[i][2];
            WIDE_ANCHOR(WIDE_LEFT);
            gSprites[2].x = -0x8C;
            gSprites[2].y = i * 0x18 - 0x5C;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            if (D_8010D230[1] == i) {
                gSprites[3].cy = 0x1E7;
            } else {
                gSprites[3].cy = 0x1E6;
            }
            gSprites[3].x = -0x90;
            gSprites[3].y = i * 0x18 - 0x60;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        Portrait_Draw(TN_TALK_X, -0x68, D_8010D230[2], 0x48);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 26:
        Portrait_Load(4);
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 27:
        switch (gSceneState[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 2:
            Dlg_ResetText();
            if (!(gSave[0].unkC4E & 0x10)) {
                D_8010D230[1] = 3;
            } else {
                D_8010D230[1] = Rng_Range(3);
            }
            gSceneState[2]++;
        case 3:
            tx = gWdcFirstEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gSceneState[2]++;
                }
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 4:
            Dlg_ResetText();
            if (!(gSave[0].unkC4E & 0x10)) {
                D_8010D230[1] = 7;
            } else {
                D_8010D230[1] = Rng_Range(3) + 4;
            }
            D_8010D230[4] = 0;
            gSave[0].unkC4E |= 0x10;
            Menu_ResetChoiceBox(0);
            gSceneState[2]++;
        case 5:
            tx = gWdcFirstEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                CHOICE_YESNO()
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 6:
            Dlg_ResetText();
            if (D_8010D230[3] == 0) {
                D_8010D230[1] = 8;
            } else {
                D_8010D230[1] = 9;
            }
            gSceneState[2]++;
        case 7:
            tx = gWdcFirstEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                gSceneState[2]++;
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 8:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            if (D_8010D230[3] == 0) {
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            }
            gSceneState[2]++;
        case 9:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
                if (D_8010D230[3] == 0) {
                    gNowLoading = 1;
                }
            }
            tx = gWdcFirstEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        default:
            if (D_8010D230[3] != 0) {
                Portrait_Load(gTownPortraits[5]);
                gSceneState[1] = 6;
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                SETUP_FINAL(0x1C, 1, gTournamentPrizes[0][1])
                gSceneState[1] = 0x1C;
            }
            break;
        }
        Tournament_DrawPanel(3, 0x10, 0x18, 2, gTournamentPrizes[gBattleCtx[2]][gBattleCtx[3]], 1,
                             0, 8, 3, 3, 3);
        Dlg_AnimateFace(0);
        Portrait_Draw(TN_TALK_X, -0x68, D_8010D230[2], 0x30);
        break;
    case 28:
        Portrait_Load(4);
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C[0])
        if (gBattleCtx[6] == 0) {
            D_8010D230[1] = 0xA;
            D_8010D230[3] = 0;
            COUNT_UP(unk2C[1])
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk2C[3])
            }
            gSave[0].unk224 += gBattleCtx[4];
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
            gSave[0].unk320[0].rank[0] = gBattleCtx[2];
            gSave[0].unk320[0].rank[1] = gBattleCtx[3];
            gSave[0].unkC4E |= 0x20;
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk2C[2])
            if (gBattleCtx[8] == 1) {
                gSave[0].unk320[0].kind = 0;
                D_8010D230[1] = 0xE;
            } else {
                D_8010D230[1] = Rng_Range(3) + 0xB;
            }
            gSave[0].unk224 += gBattleCtx[4] / 4;
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
        }
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 29:
        switch (gSceneState[2]) {
        case 0:
            D_8010D230[4] = 0x30;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 2:
            Dlg_ResetText();
            gSceneState[2]++;
        case 3:
            tx = gWdcFirstEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                gSceneState[2]++;
            }
            break;
        case 4:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 5:
            Portrait_Load(gTownPortraits[5]);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[4] = 0x48;
            gSceneState[2]++;
        case 6:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 7:
            Dlg_ResetText();
            gSceneState[2]++;
        case 8:
            if (D_8010D230[3] != 2) {
                Dlg_DrawText(gWdcFirstEventWinText, 8, 0xB0, -1, -1);
            } else {
#ifdef VERSION_JP
                Dlg_DrawText(gWdcFirstEventLossText, 8, 0xB0, 13, -1);
#else
                Dlg_DrawText(gWdcFirstEventLossText, 8, 0xB0, -1, -1);
#endif
            }
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                gSceneState[2]++;
            }
            break;
        case 9:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gSceneState[2]++;
        case 10:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            gSceneState[1] = 0x64;
            break;
        }
        if (gSceneState[2] >= 5) {
            RESULT_PANEL()
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], D_8010D230[4]);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 30:
        row = 5;
        n = 2;
        CTX_START(0, 0, gTournamentPrizes[0][0])
        for (i = 0; i < 2; i++) {
            SAME_MODEL(row)
        }
        PICK_PATH()
        LOAD_OPPONENT(gWdcOpponents, gWdcOpponentStats, row, WDC_WEIGHT_SPREAD)
        D_8010D230[8] = gWdcOpponents[row][gTournamentEntry * 4];
        if (D_8010D230[8] >= 10) {
            D_8010D230[8] -= 10;
        }
        D_8010D230[9] = gWdcOpponents[row][gTournamentEntry * 4 + 1];
        D_8010D230[5] = 0;
        gSceneState[1]++;
    case 31:
        gSceneState[1]++;
    case 32:
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 33:
        switch (gSceneState[2]) {
        case 0:
            Dlg_ResetText();
            if (!(gSave[0].unkC4E & 4)) {
                D_8010D230[1] = 3;
            } else {
                D_8010D230[1] = Rng_Range(3);
            }
            D_8010D230[6] = 0x48;
            gSceneState[2]++;
        case 1:
#ifdef VERSION_JP
            mx = gWdcSecondEventMarks[D_8010D230[1]].x;
            my = gWdcSecondEventMarks[D_8010D230[1]].y;
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
#else
            mx = -1;
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, mx);
#endif
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gSceneState[2]++;
                }
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 2:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gSceneState[2]++;
        case 3:
#ifdef VERSION_JP
            mx = gWdcSecondEventMarks[D_8010D230[1]].x;
            my = gWdcSecondEventMarks[D_8010D230[1]].y;
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, my);
#else
            mx = -1;
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, mx, mx);
#endif
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 4:
            Portrait_Load(8);
            Snd_Unload(4);
            Snd_LoadBgm(1);
            Snd_PlayBgm(0);
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[6] = 0x38;
            gSceneState[2]++;
        case 5:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 6:
            Dlg_ResetText();
            if (!(gSave[0].unkC4E & 4)) {
                D_8010D230[1] = 7;
            } else {
                D_8010D230[1] = Rng_Range(3) + 4;
            }
            D_8010D230[4] = 0;
            gSave[0].unkC4E |= 4;
            Menu_ResetChoiceBox(0);
            gSceneState[2]++;
        case 7:
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                CHOICE_YESNO()
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 8:
            Dlg_ResetText();
            if (D_8010D230[3] == 0) {
                D_8010D230[1] = 8;
            } else {
                D_8010D230[1] = 9;
            }
            gSceneState[2]++;
        case 9:
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                gSceneState[2]++;
            }
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        case 10:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gSceneState[2]++;
        case 11:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
                if (D_8010D230[3] == 0) {
                    gNowLoading = 1;
                    gVsLoadPending = 1;
                }
            }
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
            break;
        default:
            if (D_8010D230[3] != 0) {
                Snd_Unload(4);
                Snd_LoadBgm(0xA);
                File_Load(gTournamentPicturesFile, PS1_ADDR(0x80160000));
                Portrait_Load(gTownPortraits[5]);
                Snd_PlayBgm(0);
                gSceneState[1] = 6;
            } else {
                SETUP_FIGHTER(0)
                SETUP_FIGHTER(1)
                SETUP_FINAL(0x22, 0, gTournamentPrizes[0][0])
#ifdef VERSION_JP
                gSceneState[1] = 0x22;
#endif
            }
            break;
        }
        if (gSceneState[2] >= 4) {
            Tournament_DrawPanel(1, 0x10, 0x40, 0, gBattleCtx[4], 3, 3, 0, 3, 3, 3);
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(TN_TALK_X, -0x68, D_8010D230[2], D_8010D230[6]);
        break;
    case 34:
        Portrait_Load(8);
        D_8010D230[7] = gBattleCtx[2];
        D_8010D230[6] = gBattleCtx[3];
        Dragon_ApplyGrowth(1, 0, 0, 0, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        COUNT_UP(unk2C[0])
        if (gBattleCtx[6] == 0) {
            D_8010D230[1] = 0xA;
            D_8010D230[3] = 0;
            COUNT_UP(unk2C[1])
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk2C[3])
            }
            gSave[0].unk224 += gBattleCtx[4];
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
            gSave[0].unk320[0].rank[0] = gBattleCtx[2];
            gSave[0].unk320[0].rank[1] = gBattleCtx[3];
            gSave[0].unkC4E |= 8;
            if (gBattleCtx[2] == 0 && gBattleCtx[3] == 0 && !(gSave[0].unk320[0].greetBits & 1)) {
                slot = 16;
                for (i = 0; i < 16; i++) {
                    if (gSave[0].unkC54[i].unk34 == 0) {
                        slot = i;
                        break;
                    }
                }
                if (slot >= 16) {
                    for (i = 0; i < 15; i++) {
                        gSave[0].unkC54[i] = gSave[0].unkC54[i + 1];
                    }
                    slot = 15;
                }
                for (i = 0; i < TN_NAME_LEN; i++) {
                    gSave[0].unkC54[slot].unk0[i] = gSave[0].unk320[0].name[i];
                }
                gSave[0].unkC54[slot].unk20 = gSave[0].unk320[0].age[0];
                gSave[0].unkC54[slot].unk22 = gSave[0].unk320[0].species;
                for (i = 0; i < 4; i++) {
                    gSave[0].unkC54[slot].unk24[i] = gSave[0].unk228[i];
                }
                gSave[0].unkC54[slot].unk34 = 1;
                gSave[0].unk320[0].greetBits |= 0x71;
            }
        } else {
            D_8010D230[3] = 2;
            COUNT_UP(unk2C[2])
            if (gBattleCtx[8] == 1) {
                gSave[0].unk320[0].kind = 0;
                D_8010D230[1] = 0xE;
            } else {
                D_8010D230[1] = Rng_Range(3) + 0xB;
            }
        }
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 35:
        switch (gSceneState[2]) {
        case 0:
            D_8010D230[4] = 0x30;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        case 2:
            Dlg_ResetText();
            gSceneState[2]++;
        case 3:
            tx = gWdcSecondEventTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[2]++;
            }
            break;
        case 4:
            if (gFade.unk6 == 0) {
                gSceneState[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
            if (D_8010D230[3] == 2) {
                gSceneState[1] = 0x64;
            } else {
                gSceneState[1] = 0x24;
            }
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(TN_TALK_X, D_8010D230[0] - 0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 36:
        D_8010D230[3] = 0;
        gSceneState[1] = 0x26;
        break;
    case 37:
        D_8010D230[3] = 1;
        gSceneState[1] = 0x26;
        break;
    case 38:
        Ending_Load();
        Snd_PlayXa(0x30001);
        gSceneState[1] = 0x27;
    case 39:
        if (Ending_Run(D_8010D230[3]) != 0) {
            gNowLoading = 1;
            gSceneState[1] = 0x64;
        }
        Box_Set(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        i = 2;
        gBoxes[i].attribute = gTownLightColors[i * 2][0];
        gBoxes[i].r = gTownLightColors[i * 2][1];
        gBoxes[i].g = gTownLightColors[i * 2][2];
        gBoxes[i].b = gTownLightColors[i * 2][3];
        GsSortBoxFill(&gBoxes[i], &gOt3[gActiveBuffer], 1);
        Snd_UpdateXa();
        break;
    default:
        Snd_StopXa();
        gSceneState[0] = 5;
        gSmScene.w = 0x10001;
        break;
    }
    SMOOTH_SLIDE(15, 0, D_8010D230[0]);
    for (i = 0; i < 2; i++) {
        gSprites[8 + i].y = D_8010D230[0] - 0x78;
        GsSortSprite(&gSprites[8 + i], &gOt3[gActiveBuffer], 1);
    }
    SMOOTH_SLIDE_END();
}
