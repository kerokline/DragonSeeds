#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_LoadBgm(s32 arg0);
void File_Load(char *name, void *dst);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);
void Snd_PlayBgm(s16 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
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
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);
s32 Menu_OpenScale(s32 arg0, s32 arg1);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Menu_DrawList(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

#ifdef VERSION_JP
#define WG_UNPAUSED 1
/* JP reads the frame count as an array element, and the third bet
   through the index that the code before it tested to be 2. */
#define WG_FRAMES D_8010D230[4]
#define WG_BET2(n) D_8010D230[(n) + 11]
#else
#define WG_FRAMES D_8010D230[4]
#define WG_BET2(n) D_8010D230[13]
#define WG_UNPAUSED (gPadPaused == 0)
#endif

#define PANEL_DLG() \
    Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4)

#define MONEY_TAIL() \
    WIDE_ANCHOR(WIDE_RIGHT); \
    Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0xE4, 0x10, 0x40, 0x18, 0x40, 0x70, 0x380, 0x1E9); \
    GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 3); \
    i = gSave[0].unk224; \
    if (i > 999999) { \
        i = 999999; \
    } \
    Text_DrawNumber(i, 0xE8, 0x10, 6); \
    Sprite_Set(4, 0, 0x312, 0x100, 0, 0x118, 0x10, 8, 0x10, 0xF8, 0xA0, 0x380, 0x1E4); \
    GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 3); \
    WIDE_ANCHOR(WIDE_CENTER); \
    GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4)

#define COUNT_UP(f) \
    gSave[0].unk320[0].f++; \
    if ((s16)gSave[0].unk320[0].f >= 10000) { \
        gSave[0].unk320[0].f = 9999; \
    }

/* US 0x800AAFC0 */
void Wager_Run(void) {
    s32 i;
    s32 k;
    s32 arg;
    GlyphS *text;
    SaveData *sv;
    WagerOpponent *w;
    WagerOpponent *p;
    s32 *q;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Snd_LoadBgm(9);
        File_Load(gWagerPicturesFile, PS1_ADDR(0x80160000));
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(4, 1, 0x280, 0, 0x1000000, 0, 0, 0x50, 0x80, 0, 0, 0x2C0, 0x1F3);
        Sprite_Set(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Tim_LoadBackground(gTownBackgrounds[2]);
        Portrait_Load(gTownPortraits[2]);
        for (i = 0; i < 3; i++) {
            Tim_LoadEntryAt(gWagerOpponentFiles[gWagerOpponents[i].b0], 0x280 + i * 0x40, 0, 0x2C0, i + 0x1F3);
        }
        Snd_PlayBgm(0);
        gSmScene.s.unk2 = 0;
    }
    switch (gSceneState[1]) {
    case 0:
        D_8010D230[4] = 0;
        D_8010D230[6] = 0xB0;
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        gSceneState[1]++;
    case 1:
        if (D_8010D230[6] > 0) {
            if (WG_UNPAUSED) {
                D_8010D230[6] -= 0x10;
            }
        } else {
            D_8010D230[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        if (WG_UNPAUSED) {
            D_8010D230[4]++;
        }
        if (D_8010D230[4] >= 0x1E) {
            gSceneState[1]++;
        }
        break;
    case 2:
        D_8010D230[4] = 0;
        if (!(gSave[0].unkC4C & 2) && !(gSave[0].unkC4E & 4) &&
            gSave[0].unk320[0].rank[0] == 0 && gSave[0].unk320[0].rank[1] == 1) {
            D_8010D230[1] = 0xD;
            D_8010D230[4] = 1;
            gSave[0].unkC4C |= 2;
        } else if (gDragonClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] == 6) {
            D_8010D230[1] = 0xE;
            D_8010D230[4] = 1;
        } else if (!(gSave[0].unkC4C & 1)) {
            if (gSave[0].unk320[0].kind == 0) {
                D_8010D230[1] = 2;
                D_8010D230[4] = 1;
            } else if (gSave[0].unk320[0].awake == 0) {
                D_8010D230[1] = 3;
                D_8010D230[4] = 1;
            } else if (gSave[0].unk320[0].gear[0].unk0 < 100 && gSave[0].unk320[0].gear[1].unk0 < 0x4E) {
                D_8010D230[1] = 0;
            } else {
                D_8010D230[1] = 1;
                D_8010D230[4] = 1;
            }
        } else {
            if (gSave[0].unk320[0].kind == 0) {
                D_8010D230[1] = 6;
                D_8010D230[4] = 1;
            } else if (gSave[0].unk320[0].awake == 0) {
                D_8010D230[1] = 7;
                D_8010D230[4] = 1;
            } else if (gSave[0].unk320[0].gear[0].unk0 < 100 && gSave[0].unk320[0].gear[1].unk0 < 0x4E) {
                D_8010D230[1] = Rng_Range(5) + 8;
            } else {
                D_8010D230[1] = 5;
                D_8010D230[4] = 1;
            }
        }
        gSceneState[2] = 0;
        gSave[0].unkC4C |= 1;
        gSceneState[1]++;
    case 3:
        switch (gSceneState[2]) {
        case 0:
            Dlg_ResetText();
            gSceneState[2]++;
        case 1:
            text = gWagerGreetTexts[D_8010D230[1]];
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            PANEL_DLG();
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0) {
                if (D_8010D230[1] < 4) {
                    Dlg_DrawPageIcon(4);
                }
                if (gPadPressed & SM_PAD_CLOSE) {
                    if (D_8010D230[1] < 4) {
                        Snd_PlaySe(3);
                        gSceneState[2]++;
                    } else if (D_8010D230[4] == 0) {
                        gSceneState[2] = 0x64;
                    } else {
                        gSceneState[2] = 4;
                    }
                }
            }
            break;
        case 2:
            Dlg_ResetText();
            D_8010D230[1] += 4;
            gSceneState[2]++;
        case 3:
            text = gWagerGreetTexts[D_8010D230[1]];
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            PANEL_DLG();
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                if (D_8010D230[4] != 0) {
                    gSceneState[2]++;
                } else {
                    gSceneState[2] = 0x64;
                }
            }
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gSceneState[2]++;
        case 5:
            text = gWagerGreetTexts[D_8010D230[1]];
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (gFade.unk6 == 0) {
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                gSceneStep = 0x64;
            }
            break;
        default:
            text = gWagerGreetTexts[D_8010D230[1]];
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            gSceneState[1]++;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 4:
        gSprites[2].my = 8;
        gSprites[2].scaley = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        gSceneState[1]++;
    case 5:
        Menu_DrawList(gWagerMenuUv[0], 3, -1, D_8010D230[3]);
        if (WG_UNPAUSED) {
            D_8010D230[3]++;
        }
        if (D_8010D230[3] >= 10) {
            gSceneState[1]++;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        break;
    case 6:
        gSceneState[2] = 0;
        gSprites[2].scaley = 0x1000;
        gSprites[3].scaley = 0x1000;
        gSceneState[1]++;
    case 7:
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gSceneState[2] < 0) {
                gSceneState[2] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++gSceneState[2] >= 3) {
                gSceneState[2] = 0;
            }
        }
        Menu_DrawList(gWagerMenuUv[0], 3, gSceneState[2], 0x1E);
        if (gPadPressed & SM_PAD_OK) {
            if (gSceneState[2] == 0) {
                Snd_PlaySe(1);
                gSceneState[1] = 0xC;
            }
            if (gSceneState[2] == 1) {
                Snd_PlaySe(1);
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                gSceneState[1] = 8;
            }
            if (gSceneState[2] == 2) {
                Snd_PlaySe(1);
                gSceneState[1] = 0xA;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            gSceneState[1] = 8;
        }
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        break;
    case 8:
        Dlg_ResetText();
        D_8010D230[0] = 0;
        gSceneState[1]++;
    case 9:
        Dlg_DrawText(gWagerLeaveText, 8, 0xB0, -1, -1);
        switch (D_8010D230[0]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                D_8010D230[0]++;
            }
            break;
        case 1:
            if (gFade.unk6 == 0) {
                D_8010D230[0] = 2;
            }
            break;
        default:
            gSceneStep = 0x64;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 10:
        Dlg_ResetText();
        gSceneState[1]++;
    case 11:
        Dlg_DrawText(gWagerRulesText, 8, 0xB0, -1, -1);
        PANEL_DLG();
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneStep = 4;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 12:
        Dlg_ResetText();
        gSceneState[1]++;
    case 13:
        Dlg_DrawText(gWagerPickText, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1]++;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 14:
        D_8010D230[3] = 0;
        D_8010D230[4] = 0;
        D_8010D230[6] = 0;
        k = gSave[0].unk224 > 1000;
        gSceneState[3] = 0;
        for (i = 0; i < 3; i++) {
            D_8010D230[11 + i] = gWagerStakes[i][k];
        }
        gSceneState[1]++;
    case 15:
        if (D_8010D230[6] < 0xB0) {
            D_8010D230[6] += 0x10;
        } else {
            D_8010D230[6] = 0xB0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        for (i = 0; i < 3; i++) {
            Sprite_Set(4, 1, 0x280 + i * 0x40, 0, 0x1000000, i * 0x50 + 0x18 + i * 16, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            gSprites[4].b = 0x80;
            gSprites[4].g = 0x80;
            gSprites[4].r = 0x80;
            gSprites[4].scalex = Menu_OpenScale(D_8010D230[3], 0);
            SMOOTH_PLACE(2044, 0, 0);
            SMOOTH_SPRITE(&gSprites[4], i, 0);
            GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
        }
        if (WG_UNPAUSED) {
            D_8010D230[3]++;
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x18) {
            gSceneState[1]++;
        }
        break;
    case 16:
        Dlg_ResetText();
        gSceneState[1]++;
    case 17:
        if ((gPadPressed & 0x8000) && gSceneState[3] > 0) {
            Dlg_ResetText();
            Snd_PlaySe(0);
            gSceneState[3]--;
        } else if ((gPadPressed & 0x2000) && gSceneState[3] < 2) {
            Dlg_ResetText();
            Snd_PlaySe(0);
            gSceneState[3]++;
        }
        if (gSceneState[3] == 2) {
            if ((gPadRepeat & 0x4000) && WG_BET2(gSceneState[3]) > 1000) {
                WG_BET2(gSceneState[3]) -= 1000;
                Snd_PlaySe(0x13);
            } else if ((gPadRepeat & 0x1000) && D_8010D230[gSceneState[3] + 11] < 9000) {
                D_8010D230[gSceneState[3] + 11] += 1000;
                Snd_PlaySe(0x13);
            }
        }
        if (gDlgTextDone != 0) {
            if (gPadPressed & SM_PAD_OK) {
                if (D_8010D230[gSceneState[3] + 11] <= gSave[0].unk224) {
                    Snd_PlaySe(1);
                    gSceneState[1] = 0x14;
                } else {
                    Snd_PlaySe(4);
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gSceneStep = 0x12;
            }
        }
        WIDE_ANCHOR(WIDE_RIGHT);
        Text_DrawNumber(D_8010D230[gSceneState[3] + 11], 0xF0, 0xC8, 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
        Text_DrawGlyph(gPanelGlyphs[4], 0x110, 0xC8, 3);
        Text_DrawGlyph(gPanelGlyphs[7], 0xF8, 0xB8, 3);
        Text_DrawGlyph(gPanelGlyphs[8], 0x108, 0xB8, 3);
#else
        Text_DrawGlyph(gPanelGlyphs[4], 0x110, 0xC8, 3);
        Text_DrawGlyph(0x5C1, 0xF8, 0xB8, 3);
        Text_DrawGlyph(0x5C4, 0x100, 0xB8, 3);
        Text_DrawGlyph(0x5D3, 0x108, 0xB8, 3);
#endif
        WIDE_ANCHOR(WIDE_CENTER);
        i = gFrameCount & 8;
        if (i == 0) {
            if (gSceneState[3] == 2) {
                if (WG_BET2(gSceneState[3]) < 9000) {
                    WIDE_ANCHOR(WIDE_RIGHT);
                    Sprite_Set(1, 0, 0x300, 0x100, 0, 0xF0, 0xC0, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
                    GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
                    WIDE_ANCHOR(WIDE_CENTER);
                }
                if (gSceneState[3] == 2 && WG_BET2(gSceneState[3]) > 1000) {
                    WIDE_ANCHOR(WIDE_RIGHT);
                    Sprite_Set(1, 0, 0x300, 0x100, 0, 0xF0, 0xD8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                    GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
                    WIDE_ANCHOR(WIDE_CENTER);
                }
            }
        }
        i = gWagerOpponents[gSceneState[3]].b3;
        text = gWagerTauntTexts[gWagerOpponents[gSceneState[3]].b0 * 2 + i];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        for (i = 0; i < 3; i++) {
            Sprite_Set(4, 1, 0x280 + i * 0x40, 0, 0x1000000, 0x18 + i * 0x60, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            if (i == gSceneState[3]) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
                gSprites[4].b = 0x80;
                gSprites[4].g = 0x80;
                gSprites[4].r = 0x80;
            } else {
                Text_SetGlyphStyle(0, 0x40, 0x40, 0x40, 0, 0, 0x1000, 0x1000, 0);
                gSprites[4].b = 0x40;
                gSprites[4].g = 0x40;
                gSprites[4].r = 0x40;
            }
#ifdef VERSION_JP
            for (k = 0; k < 6; k++) {
                Text_DrawGlyph(gWagerOpponentNames[gWagerOpponents[i].b0][k],
                               gWagerNameOffsets[gWagerOpponents[i].b0][0] + (arg = i * 0x50 + 0x18) + i * 16 + k * 16,
                               0x28, 3);
            }
#else
            k = 0;
            p = &gWagerOpponents[i];
            for (; k < 8; k++) {
                Text_DrawGlyph(gWagerOpponentNames[p->b0][k], gWagerNameOffsets[p->b0][0] + (arg = i * 0x50 + 0x18) + i * 16 + k * 8, 0x28, 3);
            }
#endif
            GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 4);
        }
        MONEY_TAIL();
        break;
    case 18:
        D_8010D230[3] = 10;
        D_8010D230[4] = 0;
        gSceneState[1]++;
        D_8010D230[6] = 0xB0;
    case 19:
        if (D_8010D230[6] > 0) {
            D_8010D230[6] -= 0x10;
        } else {
            D_8010D230[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        for (i = 0; i < 3; i++) {
            Sprite_Set(4, 1, 0x280 + i * 0x40, 0, 0x1000000, 0x18 + i * 0x60, 0x28, 0x50, 0x80, 0, 0,
                          0x2C0, i + 0x1F3);
            WAGER_LOST_SPRITE(i).b = 0x80;
            WAGER_LOST_SPRITE(i).g = 0x80;
            gSprites[4].r = 0x80;
            gSprites[4].scalex = Menu_OpenScale(D_8010D230[3], 0);
            SMOOTH_PLACE(2044, 0, 0);
            SMOOTH_SPRITE(&gSprites[4], i, 0);
            GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
        }
        if (WG_UNPAUSED) {
            if (D_8010D230[3] > 0) {
                D_8010D230[3]--;
            }
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x1E) {
            gSceneStep = 4;
        }
        break;
    case 20:
        gSave[0].unk320[0].battleSpecies = gSave[0].unk320[0].species;
        gSave[0].unk320[0].battleForm = gModelForms[gSave[0].unk320[0].stage[1]][gSave[0].unk320[0].stage[0]];
        gSave[0].unk320[0].gear[0].unk1 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].power;
        gSave[0].unk320[0].gear[0].unk3 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].luck;
        gSave[0].unk320[0].gear[0].unk4 = Gear_Level(0, gSave[0].unk320[0].gear[0].unk0);
        gSave[0].unk320[0].gear[0].unk5 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].type;
        gSave[0].unk320[0].gear[1].unk1 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate;
        gSave[0].unk320[0].gear[1].unk3 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].charges;
        gSave[0].unk320[0].gear[1].unk4 = Gear_Level(1, gSave[0].unk320[0].gear[1].unk0);
        gSave[0].unk320[0].gear[1].unk5 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].type;
        gSave[1].unk320[0].battleSpecies = gWagerSpecies[gWagerOpponents[gSceneState[3]].b0];
        i = gSave[0].unk320[0].stage[1];
        if (i < 6) {
            i += 6;
        } else {
            i -= 6;
        }
        if (gSave[0].unk320[0].stage[0] >= 4) {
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
        q = gSceneState;
        sv[1].unk320[0].battleForm = gModelForms[i][sv[0].unk320[0].stage[0]];
        sv[1].unk320[0].type = w[q[3]].b2;
        sv[1].unk320[0].gear[0].unk0 = Wager_PickGear(0, sv[0].unk320[0].stage[0]);
        sv[1].unk320[0].gear[1].unk0 = Wager_PickGear(1, sv[0].unk320[0].stage[0]);
        sv[1].unk320[0].gear[0].unk1 = gWeaponStats[sv[1].unk320[0].gear[0].unk0].power;
        sv[1].unk320[0].gear[0].unk3 = gWeaponStats[sv[1].unk320[0].gear[0].unk0].luck;
        sv[1].unk320[0].gear[0].unk4 = Gear_Level(0, sv[1].unk320[0].gear[0].unk0);
        sv[1].unk320[0].gear[0].unk5 = gWeaponStats[sv[1].unk320[0].gear[0].unk0].type;
        sv[1].unk320[0].gear[1].unk1 = gReflectorStats[sv[1].unk320[0].gear[1].unk0].rate;
        sv[1].unk320[0].gear[1].unk3 = gReflectorStats[sv[1].unk320[0].gear[1].unk0].charges;
        sv[1].unk320[0].gear[1].unk4 = Gear_Level(1, sv[1].unk320[0].gear[1].unk0);
        sv[1].unk320[0].gear[1].unk5 = gReflectorStats[sv[1].unk320[0].gear[1].unk0].type;
        i = sv[0].unk320[0].unk3A * 100 + sv[0].unk320[0].unk3C;
        i = i * w[q[3]].b1 / 100;
        if (i > 99989) {
            sv[1].unk320[0].unk3A = 999;
            sv[1].unk320[0].unk3C = 90;
        } else {
            sv[1].unk320[0].unk3A = i / 100;
            sv[1].unk320[0].unk3C = i % 100;
        }
        i = gSave[0].unk320[0].unk46 * 100 + gSave[0].unk320[0].unk48;
        i = i * gWagerOpponents[gSceneState[3]].b1 / 100;
        if (i > 99989) {
            gSave[1].unk320[0].unk46 = 999;
            gSave[1].unk320[0].unk48 = 90;
        } else {
            gSave[1].unk320[0].unk46 = i / 100;
            gSave[1].unk320[0].unk48 = i % 100;
        }
        i = gSave[0].unk320[0].attacks;
        i = i * gWagerOpponents[gSceneState[3]].b1 / 100;
        if (i >= 99) {
            gSave[1].unk320[0].attacks = 99;
        } else {
            gSave[1].unk320[0].attacks = i;
        }
        i = gSave[0].unk320[0].unk64;
        i = i * gWagerOpponents[gSceneState[3]].b1 / 100;
        if (i >= 999) {
            gSave[1].unk320[0].unk64 = 999;
        } else {
            gSave[1].unk320[0].unk64 = i;
        }
        gSave[1].unk320[0].unk62 = 0x28;
        Dlg_ResetText();
        D_8010D230[0] = 0;
        D_8010D230[5] = 0;
        Menu_ResetChoiceBox(0);
        gSceneState[1]++;
    case 21:
        i = gWagerOpponents[gSceneState[3]].b3;
        text = gWagerChallengeTexts[gWagerOpponents[gSceneState[3]].b0 * 2 + i];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
#ifndef VERSION_JP
        PANEL_DLG();
        Dlg_DrawPageIconIfMore(4);
#endif
        if (gDlgTextDone != 0) {
            switch (D_8010D230[0]) {
            case 0:
                if (gChoiceBox.unk8 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[5]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[5] == 0) {
                            Fade_Start(0x10001, 0x20, 0x60000000, 0);
                            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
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
                gSceneState[1] = 0x10;
                break;
            case 2:
                if (gFade.unk6 == 0) {
                    gNowLoading = 1;
                    D_8010D230[0] = 3;
                }
                break;
            default:
                gBattleSetup.unk0 = 1;
                gBattleSetup.unk2 = 1;
                gBattleSetup.unk4 = 0;
                gBattleSetup.unk6 = 1;
                gBattleSetup.unk8[0] = 0;
                gBattleSetup.unk8[1] = 0;
                gBattleCtx[0] = 0x1000C;
                gBattleCtx[1] = 0x16;
                gBattleCtx[2] = 4;
                gBattleCtx[3] = gSceneState[3];
                gBattleCtx[4] = D_8010D230[gSceneState[3] + 11];
                gBattleCtx[6] = 0;
                gBattleCtx[8] = 0;
                gBattleCtx[10] = 0;
                gBattleCtx[11] = 0;
                gBattleCtx[12] = 0;
                gBattleCtx[7] = 0;
                gBattleCtx[9] = 0;
                gStoryState.w = 0x10009;
                gSceneState[1] = 0x16;
                break;
            }
            Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
        }
        i = gSceneState[3];
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(4, 1, i * 0x40 + 0x280, 0, 0x1000000, 0x18, 0x18, 0x50, 0x80, 0, 0, 0x2C0, i + 0x1F3);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 4);
        WIDE_ANCHOR(WIDE_RIGHT);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
        for (k = 0; k < 6; k++) {
            Text_DrawGlyph(gWagerOpponentNames[gWagerOpponents[i].b0][k], 0xB0 + k * 12, 0x28, 3);
        }
#else
        for (k = 0; k < 8; k++) {
            Text_DrawGlyph(gWagerOpponentNames[gWagerOpponents[i].b0][k], 0xB0 + k * 8, 0x28, 3);
        }
#endif
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        k = gWagerSpecies[gWagerOpponents[gSceneState[3]].b0];
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
#ifdef VERSION_JP
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(gSpeciesNames[k][i], 0xB0 + i * 12, 0x40, 3);
        }
        Text_DrawGlyph(gTypeNames[gWagerOpponents[gSceneState[3]].b2][0], 0xB0, 0x50, 3);
        Text_DrawGlyph(0x4AB, 0xC0, 0x50, 3);
#else
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(gSpeciesNames[k][i], 0xB0 + i * 8, 0x40, 3);
        }
        i = gWagerOpponents[gSceneState[3]].b2;
        for (k = 0; k < 4; k++) {
            Text_DrawGlyph(gTypeNames[i][k], 0xB0 + k * 8, 0x50, 3);
        }
#endif
        Text_DrawNumber(gSave[1].unk320[0].unk64, 0x100, 0x60, 3);
        Text_DrawNumber(gSave[1].unk320[0].unk46, 0x100, 0x70, 3);
        Text_DrawNumber(gSave[1].unk320[0].unk3A, 0x100, 0x80, 3);
#ifdef VERSION_JP
        for (k = 0; k < 3; k++) {
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(gWagerLabels[k][i], 0xB0 + i * 16, 0x60 + k * 0x10, 3);
            }
        }
        WIDE_ANCHOR(WIDE_LEFT);
        Text_DrawGlyph(gPanelGlyphs[7], 0x18, 0x98, 3);
        Text_DrawGlyph(gPanelGlyphs[8], 0x28, 0x98, 3);
        Text_DrawGlyph(gPanelGlyphs[4], 0x58, 0x98, 3);
#else
        for (k = 0; k < 3; k++) {
            for (i = 0; i < 7; i++) {
                Text_DrawGlyph(gWagerLabels[k][i], 0xB0 + i * 8, 0x60 + k * 0x10, 3);
            }
        }
        WIDE_ANCHOR(WIDE_LEFT);
        Text_DrawGlyph(0x5C1, 0x18, 0x98, 3);
        Text_DrawGlyph(0x5C4, 0x20, 0x98, 3);
        Text_DrawGlyph(0x5D3, 0x28, 0x98, 3);
        Text_DrawGlyph(gPanelGlyphs[4], 0x58, 0x98, 3);
#endif
        Text_DrawNumber(D_8010D230[gSceneState[3] + 11], 0x38, 0x98, 4);
        WIDE_ANCHOR(WIDE_CENTER);
        MONEY_TAIL();
        break;
    case 22:
        Dlg_ResetText();
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Dragon_ApplyGrowth(1, 0, 0, 1, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        D_8010D230[5] = gWagerOpponents[gBattleCtx[3]].b0 * 2 + Rng_Range(2);
        gSceneState[1]++;
    case 23:
        if (gFade.unk6 == 0) {
            if (gBattleCtx[6] == 0) {
                text = gWagerWinTexts[D_8010D230[5]];
            } else {
                text = gWagerLossTexts[D_8010D230[5]];
            }
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            PANEL_DLG();
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                gSceneState[1]++;
            }
        }
        k = gBattleCtx[3];
        Sprite_Set(4, 1, k * 0x40 + 0x280, 0, 0x1000000, 0x78, 0x28, 0x50, 0x80, 0, 0,
                      0x2C0, k + 0x1F3);
        gSprites[4].scalex = 0x1000;
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 24:
        D_8010D230[3] = 10;
        D_8010D230[4] = 0;
        gSceneState[1]++;
        D_8010D230[6] = 0xB0;
    case 25:
        if (D_8010D230[6] > 0) {
            if (WG_UNPAUSED) {
                D_8010D230[6] -= 0x10;
            }
        } else {
            D_8010D230[6] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[6] - 8, -0x68, D_8010D230[2], 0x38);
        k = gBattleCtx[3];
        Sprite_Set(4, 1, k * 0x40 + 0x280, 0, 0x1000000, 0x78, 0x28, 0x50, 0x80, 0, 0,
                      0x2C0, k + 0x1F3);
        gSprites[4].scalex = Menu_OpenScale(D_8010D230[3], 0);
        SMOOTH_PLACE(2044, 0, 0);
        SMOOTH_SPRITE(&gSprites[4], k, 0);
        GsSortSprite(&gSprites[4], &gOt2[gActiveBuffer], 0);
        if (WG_UNPAUSED) {
            if (D_8010D230[3] > 0) {
                D_8010D230[3]--;
            }
            D_8010D230[4]++;
        }
        if (WG_FRAMES >=0x1E) {
            gSceneState[1]++;
        }
        break;
    case 26:
        Dlg_ResetText();
        COUNT_UP(unk2C[0])
        if (gBattleCtx[6] == 0) {
            COUNT_UP(unk2C[1])
            if (gBattleCtx[9] == 1) {
                COUNT_UP(unk2C[3])
            }
            D_8010D230[5] = Rng_Range(5);
            gSave[0].unk224 += gBattleCtx[4];
            if (gSave[0].unk224 > 99999999) {
                gSave[0].unk224 = 99999999;
            }
        } else {
            gSave[0].unk224 -= gBattleCtx[4];
            COUNT_UP(unk2C[2])
            if (gBattleCtx[8] == 0) {
                D_8010D230[5] = 5;
            } else {
                gSave[0].unk320[0].kind = 0;
                D_8010D230[5] = 6;
            }
        }
        gSceneState[1]++;
    case 27:
        text = gWagerAfterTexts[D_8010D230[5]];
        PANEL_DLG();
        Dlg_DrawPageIconIfMore(4);
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                gSceneStep = 8;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    default:
        gSceneState[0] = 2;
        gSmScene.w = 0x10001;
        break;
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
    }
}
