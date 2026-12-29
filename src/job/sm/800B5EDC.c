#include "sm.h"
#include "smooth.h"
#include "random_dragons.h"

/* Functions in the US exe. */
void File_Load(char *name, void *dst);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);
void Card_ResetProbe(void);
s32 Card_Probe(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void AddPrim(void *arg0, void *arg1);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Mem_Clear(void *arg0, s32 arg1);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
void Menu_ResetChoiceBox(s32 arg0);
void Dragon_ClearRecord(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
void Forest_PickWildDragons(s32 arg0, s32 arg1);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32 arg0, s32 arg1, s32 arg2);
void Model_InitCoords(void);
void Model_LinkObjects(s32 arg0, s32 arg1, s32 arg2);
void Model_SetAnim(s32 arg0, s32 arg1);
void Model_Draw(s32 arg0, s32 arg1);
/* Functions in this overlay. */
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);
void Menu_DrawList(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void Forest_DrawWildStatus(s32 arg0, s32 arg1);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

typedef struct {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Unk931F8Pad;

#ifdef VERSION_JP
#define FR_UNPAUSED 1
#define FR_NAME_LEN 6
#else
#define FR_UNPAUSED (gPadPaused == 0)
#define FR_NAME_LEN 10
#endif

/* US 0x800B5EDC */
void Forest_Run(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 x;
    s32 y;
    s32 sp;
    s32 idx;
    s32 row;
    s32 c;
    s32 form;
    void *text;
    s32 arg;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        File_Load(gForestPicturesFile, PS1_ADDR(0x80160000));
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(6, 1, 0x240, 0x31C, 0x1000000, 0x90, 0x1F0, 0x80, 0x20, 0, 0x1E0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Tim_LoadBackground(gTownBackgrounds[4]);
        Portrait_Load(gTownPortraits[4]);
        gSceneState[1] = 0;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        RULE_DO(RULE_RANDOM_DRAGONS, RandomDragons_Roll(gForestWildIds););
        gNowLoading = 0;
        gSmScene.s.unk2 = 0;
    }
    switch (gSceneState[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8010D230[4] = 0;
        D_8010D230[0] = 0xB0;
        Card_ResetProbe();
        gSceneState[1]++;
    case 1:
        D_8010D230[10] = Card_Probe(1);
        if (gFade.unk6 != 0) {
            break;
        }
        if (D_8010D230[0] > 0) {
            if (FR_UNPAUSED) {
                D_8010D230[0] -= 0x10;
            }
        } else {
            D_8010D230[0] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[0] - 8, -0x68, D_8010D230[2], 0x40);
        D_8010D230[4]++;
        if (D_8010D230[4] < 0x1E) {
            break;
        }
        if (D_8010D230[10] == 0) {
            break;
        }
#ifndef VERSION_JP
        if (D_8010D230[0] != 0) {
            break;
        }
#endif
        gSceneState[1]++;
        D_8010D228 = 0;
        if (gSave[0].unk320[0].kind == 0 || gSave[0].unk320[0].awake == 0) {
            D_8010D228 = 1;
        }
        j = 0;
        for (i = 1; i < 0x11; i++) {
            if (gSave[0].unk320[i].kind == 0) {
                j = 1;
                break;
            }
        }
        if (RULE(RULE_RANDOM_DRAGONS, 1, D_8010D230[10] == 1) && j != 0 &&
            ((gSave[0].unkC4E & 8) || (gSave[0].unk320[0].awake != 0 && gSave[0].unk320[0].stage[0] == 3))) {
        } else {
            D_8010D228 |= 2;
        }
        break;
    case 2:
        Dlg_ResetText();
        if (!(gSave[0].unkC4A & 1)) {
            gSave[0].unkC4A |= 1;
            D_8010D230[1] = 3;
        } else if (!((D_8010D228 >> 1) & 1)) {
            D_8010D230[1] = 4;
        } else {
            D_8010D230[1] = Rng_Range(3);
        }
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 3:
        text = gForestGreetTexts[D_8010D230[1]];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1]++;
        }
        break;
    case 4:
        gSprites[2].my = 8;
        gSprites[2].scaley = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gSceneState[1]++;
    case 5:
        if (gFade.unk6 == 0) {
            Menu_DrawList(gForestMenuLists[D_8010D228][0], gForestMenuCounts[D_8010D228], -1, D_8010D230[3]);
            if (FR_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 10) {
                gSceneState[1]++;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        break;
    case 6:
        gSprites[2].scaley = 0x1000;
        gSprites[3].scaley = 0x1000;
        gSceneState[1]++;
    case 7:
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gSceneState[2] < 0) {
                gSceneState[2] = gForestMenuCounts[D_8010D228] - 1;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            gSceneState[2]++;
            if (gSceneState[2] >= gForestMenuCounts[D_8010D228]) {
                gSceneState[2] = 0;
            }
        }
        Menu_DrawList(gForestMenuLists[D_8010D228][0], gForestMenuCounts[D_8010D228], gSceneState[2], D_8010D230[3]);
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSceneState[1] = gForestMenuActions[D_8010D228][gSceneState[2]];
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneState[1] = 8;
        }
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        break;
    case 8:
        Dlg_ResetText();
        gSceneState[3] = 0;
        gSceneState[1]++;
    case 9:
        text = gForestLeaveText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        switch (gSceneState[3]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[3]++;
            }
            break;
        case 1:
            if (gFade.unk6 == 0) {
                gSceneState[3] = 2;
            }
            break;
        default:
            gSceneState[1] = 0x64;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 10:
        Dlg_ResetText();
        gSprites[2].my = 8;
        gSprites[2].scaley = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        gSceneState[1]++;
    case 11:
        text = gForestTopicText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            Menu_DrawList(gForestTopicMenuUv[0], 4, -1, D_8010D230[3]);
            if (FR_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 10) {
                gSceneState[1]++;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 12:
        gSprites[2].scaley = 0x1000;
        gSprites[3].scaley = 0x1000;
        gSceneState[1]++;
    case 13:
        text = gForestTopicText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gSceneState[3] < 0) {
                gSceneState[3] = 3;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++gSceneState[3] >= 4) {
                gSceneState[3] = 0;
            }
        }
        Menu_DrawList(gForestTopicMenuUv[0], 4, gSceneState[3], 0x1E);
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSceneState[1]++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneState[1] = 4;
        }
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        break;
    case 14:
        Dlg_ResetText();
        D_8010D230[1] = Rng_Range(5);
        gSceneState[1]++;
    case 15:
        text = gForestTopicTexts[gSceneState[3]];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgTextDone != 0) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                gSceneState[1] = 10;
            }
        }
        break;
    case 16:
        Dlg_ResetText();
        D_8010D230[5] = 0;
        Menu_ResetChoiceBox(0);
        gSceneState[1]++;
    case 17:
        text = gForestReleaseText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgTextDone != 0) {
            if (gChoiceBox.unk8 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[5]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[5] == 0) {
                        gSceneState[1] = 0x12;
                    } else {
                        gSceneState[1] = 0x14;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSceneState[1] = 0x14;
                }
            }
            D_8010D230[5] &= 1;
            Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
        }
        break;
    case 18:
        Dlg_ResetText();
        gBiobankLastCell = 0;
        gSceneState[1]++;
    case 19:
        text = gForestReleasedText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1] = 4;
            Dragon_ClearRecord(0);
            D_8010D228 |= 1;
            if (!(gSave[0].unkC4E & 8)) {
                D_8010D228 |= 2;
            }
        }
        break;
    case 20:
        Dlg_ResetText();
        gSceneState[1]++;
    case 21:
        text = gForestReleaseCancelText;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1] = 4;
        }
        break;
    case 22:
        Forest_PickWildDragons(1, D_8010D230[10]);
        gForestWildCursor[0] = 0;
        D_8010D230[0] = 0;
        gSceneState[3] = 0;
        gSceneState[1]++;
    case 23:
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        switch (gSceneState[3]) {
        case 0:
            Dlg_ResetText();
            gSceneState[3]++;
        case 1:
            text = gForestWildIntroText;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gSceneState[3]++;
                }
            }
            break;
        case 2:
            Dlg_ResetText();
            D_8010D230[0] = 0;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 3:
            if (gFade.unk6 == 0) {
                text = gForestWildPickText;
                Dlg_DrawText(text, 8, 0xB0, -1, -1);
                if (gDlgTextDone != 0) {
                    if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        gSceneState[3]++;
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        gSceneState[1] = 4;
                    } else {
                        if (gPadPressed & 0x1000) {
                            Snd_PlaySe(0);
                            if (gForestWildCursor[0] > 0) {
                                gForestWildCursor[0]--;
                            } else {
                                gForestWildCursor[0] = 2;
                            }
                        }
                        if (gPadPressed & 0x4000) {
                            Snd_PlaySe(0);
                            if (gForestWildCursor[0] >= 2) {
                                gForestWildCursor[0] = 0;
                            } else {
                                gForestWildCursor[0]++;
                            }
                        }
                    }
                }
            }
            x = 0x10;
            y = 0x38;
            /* REFACTOR(weight): the form names are read through a byte offset
             * (c = row * 24) set before the inner loop, not as
             * gSpeciesNames[row][i]. The address is the same, but loop.c then
             * has no row-multiply movables in the inner loop, so it keeps
             * the hoists of retail. Same form in sub-state 5. */
            WIDE_ANCHOR(WIDE_LEFT);
            for (n = 0; n < 3; n++) {
                c = gWildDragonForms[gForestWildIds[n]].species;
                if (c >= 10) {
                    c -= 10;
                }
                c *= 3;
#ifdef VERSION_JP
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(gSpeciesNames[c][i], x + i * 16, y + n * 0x10, 3);
                }
#else
                c *= 24;
                for (i = 0; i < 10; i++) {
                    Text_DrawGlyph(*(s16 *)((u8 *)gSpeciesNames + c + i * 2), x + i * 8, y + n * 0x10, 3);
                }
#endif
                Text_DrawGlyph(0x5A7, x + 0x50, y + n * 0x10, 3);
                c = gWildDragonForms[gForestWildIds[n]].type;
#ifdef VERSION_JP
                Text_DrawGlyph(gTypeNames[c][0], x + 0x58, y + n * 0x10, 3);
                Text_DrawGlyph(0x4AB, x + 0x68, y + n * 0x10, 3);
#else
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(gTypeNames[c][j], x + 0x58 + j * 8, y + n * 0x10, 3);
                }
#endif
            }
            Box_Set(1, 0x50000000, -0xA0, -0x78, 0x78, 0x10, 0x96, 0x32, 0);
            n = (gFrameCount << 3) & 0xFF;
            if (n & 0x80) {
                c = n = 0x11F - n;
            } else {
                c = n = n + 0x20;
            }
            gBoxes[1].x = x - 0xA0;
            gBoxes[1].b = c;
            gBoxes[1].g = c;
            gBoxes[1].r = c;
            gBoxes[1].y = y - 0x78 + gForestWildCursor[0] * 16;
            SMOOTH_PULSE(0, gForestWildCursor[0]);
            GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
            Box_Set(1, 0x60000000, x - 0xA4, y - 0x7C, 0x80, 0x38, 0x96, 0x32, 0);
            GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
            WIDE_ANCHOR(WIDE_CENTER);
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 5:
            arg = -1;
            if (gFade.unk6 == 0) {
                gSceneState[3]++;
            }
            Dlg_DrawText(gForestWildPickText, 8, 0xB0, arg, arg);
            x = 0x10;
            y = 0x38;
            WIDE_ANCHOR(WIDE_LEFT);
            for (n = 0; n < 3; n++) {
                c = gWildDragonForms[gForestWildIds[n]].species;
                if (c >= 10) {
                    c -= 10;
                }
                c *= 3;
#ifdef VERSION_JP
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(gSpeciesNames[c][i], x + i * 16, y + n * 0x10, 3);
                }
#else
                c *= 24;
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(*(s16 *)((u8 *)gSpeciesNames + c + i * 2), x + i * 8, y + n * 0x10, 3);
                }
#endif
                Text_DrawGlyph(0x5A7, x + 0x50, y + n * 0x10, 3);
                c = gWildDragonForms[gForestWildIds[n]].type;
#ifdef VERSION_JP
                Text_DrawGlyph(gTypeNames[c][0], x + 0x58, y + n * 0x10, 3);
                Text_DrawGlyph(0x4AB, x + 0x68, y + n * 0x10, 3);
#else
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(gTypeNames[c][j], x + 0x58 + j * 8, y + n * 0x10, 3);
                }
#endif
            }
            WIDE_ANCHOR(WIDE_CENTER);
            break;
        case 6:
            D_8010D230[3] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].weight;
            D_8010D230[4] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].hp;
            D_8010D230[5] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].special;
            D_8010D230[6] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].attacks;
            D_8010D230[7] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].muscle;
            D_8010D230[8] = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].speed;
            Gfx_InitView();
            Model_LoadDragon(0, gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].species,
                          gModelForms[gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].path]
                                    [gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].stage]);
            Model_LoadGearFiles();
            Model_UnpackGear(0, gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].weapon,
                          gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].reflector);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gModelRots[0].vx = -0x20;
            gModelRots[0].vy = 0x850;
            gModelRots[0].vz = 0x800;
            gModelCoords[0].coord.t[0] = -0xA0;
            gModelCoords[0].coord.t[1] = 0x200;
            gModelCoords[0].coord.t[2] = 0x1400;
            form = gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].species;
            if (form == 8 || form == 0x12) {
                n = gModelForms[gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].path]
                              [gWildDragonForms[gForestWildIds[gForestWildCursor[0]]].stage];
                if (n != 0) {
                    if (n < 3) {
                        gModelCoords[0].coord.t[1] = 0x300;
                    } else if (n < 0xB) {
                        if (n > 8) {
                            gModelCoords[0].coord.t[1] = 0x300;
                        }
                    }
                }
            }
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[0] = 0xB0;
            gSceneState[3]++;
            break;
        case 7:
            if (gFade.unk6 == 0) {
                gSceneState[3]++;
            }
            Forest_DrawWildStatus(0xA0, 0x18);
            Model_Draw(0, 0);
            break;
        case 8:
            Dlg_ResetText();
            gTpagePackets[0].len = 1;
            gTpagePackets[0].code = 0xE1000000;
            gTpagePackets[1].len = 1;
            gTpagePackets[1].code = 0xE1000000;
            D_8010D230[1] = 0;
            Menu_ResetChoiceBox(0);
            gSceneState[3]++;
        case 9:
            text = gForestWildConfirmText;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (gDlgTextDone != 0) {
                if (gChoiceBox.unk8 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[1]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[1] == 0) {
                            D_8010D230[11] = 0;
                            gSceneState[3]++;
                        } else {
                            D_8010D230[11] = 1;
                            gSceneState[3] = 0xE;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        D_8010D230[11] = 1;
                        gSceneState[3] = 0xE;
                    }
                }
                D_8010D230[1] &= 1;
                Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            }
            Forest_DrawWildStatus(0xA0, 0x18);
            Model_Draw(0, 0);
            break;
        case 10:
            Dlg_ResetText();
            D_8010D230[0] = 0xB0;
            gSceneState[3]++;
        case 11:
            if (D_8010D230[0] > 0) {
                D_8010D230[0] -= 0x10;
                Forest_DrawWildStatus(0x150 - D_8010D230[0], 0x18);
            } else {
                D_8010D230[0] = 0;
                text = gForestWildCaughtText;
                Dlg_DrawText(text, 8, 0xB0, -1, -1);
                Dlg_DrawPageIconIfMore(4);
                if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                    j = 0;
                    for (i = 1; i < 0x11; i++) {
                        if (gSave[0].unk320[i].kind == 0) {
                            j = i;
                            break;
                        }
                    }
                    Mem_Clear(&gSave[0].unk320[j], sizeof(DragonRec));
                    n = gForestWildCursor[0];
                    gSave[0].unk320[j].kind = 2;
                    for (i = 0; i < FR_NAME_LEN; i++) {
                        gSave[0].unk320[j].name[i] = gRosterNames[gForestWildIds[n]][i];
                    }
                    gSave[0].unk320[j].species = gWildDragonForms[gForestWildIds[n]].species;
                    gSave[0].unk320[j].type = gWildDragonForms[gForestWildIds[n]].type;
                    gSave[0].unk320[j].stage[0] = gWildDragonForms[gForestWildIds[n]].stage;
                    gSave[0].unk320[j].stage[1] = gWildDragonForms[gForestWildIds[n]].path;
                    gSave[0].unk320[j].gear[0].unk0 = gWildDragonForms[gForestWildIds[n]].weapon;
                    gSave[0].unk320[j].gear[1].unk0 = gWildDragonForms[gForestWildIds[n]].reflector;
#ifdef VERSION_JP
                    gSave[0].unk320[j].rank[0] = RULE(RULE_CAUGHT_DRAGON, 3, 5);
                    RULE_DO(RULE_CAUGHT_DRAGON, gSave[0].unk320[j].rank[1] = 5;);
#else
                    gSave[0].unk320[j].rank[0] = 3;
                    gSave[0].unk320[j].rank[1] = 5;
#endif
                    gSave[0].unk320[j].awake = 1;
                    gSave[0].unk320[j].unk36 = D_8010D230[3];
                    gSave[0].unk320[j].unk38 = gWildDragonStats[gForestWildIds[gForestWildCursor[0]]].weightFrac;
                    gSave[0].unk320[j].unk3A = D_8010D230[4];
                    gSave[0].unk320[j].unk46 = D_8010D230[5];
                    gSave[0].unk320[j].attacks = D_8010D230[6];
                    gSave[0].unk320[j].unk42 = D_8010D230[7];
                    gSave[0].unk320[j].unk3E = D_8010D230[8];
                    j = 0;
                    for (i = 1; i < 0x11; i++) {
                        if (gSave[0].unk320[i].kind == 0) {
                            j = 1;
                            break;
                        }
                    }
                    if (j == 0) {
                        D_8010D228 |= 2;
                    }
                    gSceneState[3]++;
                }
            }
            Model_Draw(0, 0);
            break;
        case 12:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 13:
            if (gFade.unk6 == 0) {
                gSceneState[3] = 0x64;
            }
            text = gForestWildCaughtText;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (D_8010D230[11] != 0) {
                Forest_DrawWildStatus(0xA0, 0x18);
            }
            Model_Draw(0, 0);
            break;
        case 14:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 15:
            if (gFade.unk6 == 0) {
                gSceneState[3] = 2;
            }
            if (D_8010D230[11] != 0) {
                Forest_DrawWildStatus(0xA0, 0x18);
            }
            Model_Draw(0, 0);
            break;
        default:
            D_8010D230[0] = 0;
            gSceneState[1] = 4;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[0] - 8, -0x68, D_8010D230[2], 0x40);
        GsSortPoly(&gDlgWindow, &gOt0[gActiveBuffer], 4);
        AddPrim(gOt0[gActiveBuffer].org + 4, &gTpagePackets[gActiveBuffer]);
        break;
    default:
        Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
        gSmScene.w = 0x10001;
        break;
    }
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[i + 8], &gOt3[gActiveBuffer], 1);
    }
}
