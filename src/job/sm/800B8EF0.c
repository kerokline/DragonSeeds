#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_LoadBgm(s32 arg0);
void File_Load(void *arg0, void *arg1);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);
void Snd_PlayBgm(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Lzss_Decode(void *arg0, void *arg1, void *stop);
void Tim_LoadAt(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void DrawSync(s32 arg0);
void Snd_PlaySe(s32 arg0);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
s32 Rng_Range(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
void Menu_ResetChoiceBox(s32 arg0);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
s32 rsin(s32 arg0);
void printf();
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
/* Functions in this overlay. */
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);
s32 Menu_OpenScale(s32 arg0, s32 arg1);
void Training_DrawProgramPicture(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

#define S gSceneState
#define W D_8010D230
#define TAIL() GsSortPoly((Unk24 *)&gDlgWindow, &gOt0[gActiveBuffer], 4)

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
    if (D_8010D230[1] == 5) { \
        c = 0; \
    } \
    if (D_8010D230[1] == 7) { \
        c = 15; \
    }
#else
#define TR_LAST_COLOR(c) c = D_8010D230[1] == 7 ? 0x26 : -1
#define TR_UNPAUSED (gPadPaused == 0)
#define TR_COUNT D_8010D230[3]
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
    void *tx;
    s32 q;
    s32 ta;
    s32 j;
    s32 k;
    s32 col;
    u16 buf[4][TR_ROW];
    s32 digits[8];

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        Snd_LoadBgm(8);
        File_Load(gTrainingPicturesFile, PS1_ADDR(0x80160000));
        for (it = 0; it < 15; it++) {
            W[it] = 0;
        }
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(6, 1, 0x240, it * 0x24 + 0x100, 0x1000000, 0x90, it * 32 + 0x10, 0x80,
                      0x20, 0, it * 32, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Tim_LoadBackground(gTownBackgrounds[6]);
        Portrait_Load(gTownPortraits[6]);
        Snd_PlayBgm(0);
        gSmScene.s.unk2 = 0;
    }
    switch (S[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        File_Load(gTrainingProgramPicturesFile, PS1_ADDR(0x80160000));
        for (i = 0; i < 1; i++) {
            rp = PS1_ADDR(0x80160000);
            it = rp[i + 1];
            Lzss_Decode(it + (u8 *)rp, PS1_ADDR(0x80120000), 0);
            Tim_LoadAt(PS1_ADDR(0x80120000), gTrainingTimRects[i].x, gTrainingTimRects[i].y, gTrainingTimRects[i].w,
                          gTrainingTimRects[i].h);
            DrawSync(0);
        }
        S[1]++;
    case 1:
        if (gFade.unk6 == 0) {
            S[1]++;
        }
        break;
    case 2:
        W[4] = 0;
        if (gSave[0].unk320[0].kind == 0) {
            W[1] = 1;
            W[4] = 1;
            if (!(gSave[0].unkC50 & 1)) {
                gSceneState[2] = 0;
            } else {
                gSceneState[2] = 2;
            }
        } else if (gSave[0].unk320[0].awake == 0) {
            W[1] = 2;
            W[4] = 1;
            if (gSave[0].unkC50 & 1) {
                gSceneState[2] = 2;
            } else {
                gSceneState[2] = 0;
            }
        } else if (gSave[0].unk320[0].gear[0].unk0 >= 100 || gSave[0].unk320[0].gear[1].unk0 >= 78) {
            W[1] = 0;
            W[4] = 1;
            if (gSave[0].unkC50 & 1) {
                gSceneState[2] = 2;
            } else {
                gSceneState[2] = 0;
            }
        } else if ((gSave[0].unkC50 & 1) == 0) {
            W[1] = 3;
            W[4] = 0;
            gSceneState[2] = 0;
        } else if (gSave[0].unk320[0].rank[1] == 0 && (gSave[0].unk320[0].greetBits & 0x10)) {
            gSceneState[2] = 4;
            W[1] = gSave[0].unk320[0].rank[0] + 12;
        } else {
            W[1] = Rng_Range(8) + 4;
            W[4] = 0;
            gSceneState[2] = 2;
        }
        gSave[0].unk320[0].greetBits &= 0xEF;
        gSave[0].unkC50 |= 1;
        S[1]++;
    case 3:
        switch (S[2]) {
        case 0:
            Dlg_ResetText();
            S[2]++;
        case 1:
            Dlg_DrawText(gTrainingFirstText, 8, 0xB0, -1, -1);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            TAIL();
            break;
        case 2:
            Dlg_ResetText();
            S[2]++;
        case 3:
            ta = gTrainingMapPos[W[1]].x;
            col = gTrainingMapPos[W[1]].y;
            tx = gTrainingGreetTexts[W[1]];
            Dlg_DrawText(tx, 8, 0xB0, ta, col);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone) {
                if (W[4] == 0) {
                    Dlg_DrawPageIcon(4);
                }
                if (gPadPressed & SM_PAD_CLOSE) {
                    if (W[4] == 0) {
                        Snd_PlaySe(3);
                        gSceneStep = 4;
                    } else {
                        gSceneState[2] = 6;
                    }
                }
            }
            TAIL();
            break;
        case 4:
            Dlg_ResetText();
            S[2]++;
        case 5:
            ta = gTrainingMapPos[D_8010D230[1]].x;
            col = gTrainingMapPos[D_8010D230[1]].y;
            tx = gTrainingGreetTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, ta, col);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    gSceneStep = 4;
                }
            }
            TAIL();
            break;
        case 6:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 7:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            tx = gTrainingGreetTexts[D_8010D230[1]];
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
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Dlg_ResetText();
        gSprites[2].my = 8;
        gSprites[2].mx = 0;
        gSprites[2].scaley = 0;
        gSprites[3].mx = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        S[1]++;
    case 5:
        Dlg_DrawText(gTrainingMenuText, 8, 0xB0, -1, -1);
        if (gDlgTextDone) {
            SMOOTH_PLACE(2040, 0, W[3]);
            for (it = 0; it < 3; it++) {
                gSprites[2].scaley = gSprites[3].scaley = Menu_OpenScale(W[3], it);
                gSprites[2].u = gTrainingMenuUv[it][0];
                gSprites[2].v = gTrainingMenuUv[it][2];
                WIDE_ANCHOR(WIDE_LEFT);
                gSprites[2].x = -0x8C;
                gSprites[2].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[2], it * 2, 0);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
                gSprites[3].cy = 0x1E6;
                gSprites[3].x = -0x90;
                gSprites[3].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[3], it * 2 + 1, 0);
                GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
                WIDE_ANCHOR(WIDE_CENTER);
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
        D_8010D230[1] = 0;
        gSprites[2].mx = 0;
        gSprites[2].my = 0;
        gSprites[2].scaley = 0x1000;
        gSprites[3].mx = 0;
        gSprites[3].my = 0;
        gSprites[3].scaley = 0x1000;
        S[1]++;
    case 7:
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        Dlg_DrawText(gTrainingMenuText, 8, 0xB0, -1, -1);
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
            gSprites[2].u = gTrainingMenuUv[it][0];
            gSprites[2].v = gTrainingMenuUv[it][2];
            WIDE_ANCHOR(WIDE_LEFT);
            gSprites[2].x = -0x8C;
            gSprites[2].y = it * 0x18 - 0x5C;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            if (D_8010D230[1] == it) {
                gSprites[3].cy = 0x1E7;
            } else {
                gSprites[3].cy = 0x1E6;
            }
            gSprites[3].x = -0x90;
            gSprites[3].y = it * 0x18 - 0x60;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            switch (D_8010D230[1]) {
            case 0:
                gSceneStep = 12;
                break;
            case 1:
                gSceneStep = 8;
                break;
            case 2:
            default:
                gSceneStep = 10;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneStep = 8;
        }
        TAIL();
        break;
    case 8:
        Dlg_ResetText();
        S[2] = 0;
        S[1]++;
    case 9:
        Dlg_DrawText(gTrainingLeaveText, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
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
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 2:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            break;
        default:
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            gSceneStep = 100;
            break;
        }
        TAIL();
        break;
    case 10:
        Dlg_ResetText();
        S[1]++;
    case 11:
        Dlg_DrawText(gTrainingRulesText, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone) {
            Dlg_DrawPageIcon(4);
            Snd_PlaySe(3);
            if (gPadPressed & SM_PAD_CLOSE) {
                gSceneStep = 4;
            }
        }
        TAIL();
        break;
    case 12:
        Dlg_ResetText();
        W[1] = 0;
        W[5] = 0;
        it = gSave[0].unk320[0].stage[0];
        if (gTrainingFees[it] <= gSave[0].unk224) {
            W[1] = it;
        } else {
            W[1] = 6;
        }
        Menu_ResetChoiceBox(0);
        S[2] = 0;
        S[1]++;
    case 13:
        tx = gTrainingFeeTexts[D_8010D230[1]];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone) {
            switch (S[2]) {
            case 0:
                S[2] = 1;
            case 1:
                if (W[1] < 6) {
                    if (gChoiceBox.unk8 != 0) {
                        if (gPadPressed & 0x5000) {
                            Snd_PlaySe(0);
                            W[5]++;
                        } else if (gPadPressed & SM_PAD_OK) {
                            Snd_PlaySe(1);
                            if (W[5] == 0) {
                                S[2]++;
                                it = gSave[0].unk320[0].stage[0];
                                gSave[0].unk224 -= gTrainingFees[it];
                            } else {
                                gSceneStep = 4;
                            }
                        } else if (gPadPressed & SM_PAD_BACK) {
                            Snd_PlaySe(4);
                            gSceneStep = 4;
                        }
                    }
                    W[5] &= 1;
                    Menu_DrawChoiceBox(W[5], 0, 2);
                } else {
                    if (gPadPressed & (SM_PAD_OK | SM_PAD_BACK)) {
                        Snd_PlaySe(4);
                        gSceneStep = 4;
                    }
                }
                break;
            case 2:
                Fade_Start(0x10001, 0x20, 0x60000000, 0);
                S[2]++;
            case 3:
                if (gFade.unk6 == 0) {
                    S[2]++;
                }
                Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
                break;
            default:
                S[1]++;
                break;
            }
        }
        TAIL();
        break;
    case 14:
        Sprite_Set(2, 0, 0x2C0, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E9);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        gSprites[2].my = 8;
        gSprites[2].mx = 0;
        gSprites[2].scaley = 0;
        gSprites[3].mx = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        Tim_LoadBackground(9);
        S[2] = 0;
        S[1]++;
    case 15:
        switch (S[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            S[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            break;
        case 2:
            Dlg_ResetText();
            S[2]++;
        case 3:
#ifdef VERSION_JP
            tx = gTrainingProgramRulesTexts[gSceneState[3]];
            TR_TEXT2(gSceneState[3], 0x10);
#else
            col = -1;
            tx = gTrainingProgramRulesTexts[S[3]];
            Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone) {
                S[2]++;
            }
            break;
        case 4:
            D_8010D230[3] = 0;
            S[2]++;
        case 5:
            SMOOTH_PLACE(2040, 0, W[3]);
            for (it = 0; it < 3; it++) {
                gSprites[2].scaley = gSprites[3].scaley = Menu_OpenScale(W[3], it);
                gSprites[2].u = gTrainingProgramMenuUv[it][0];
                gSprites[2].v = gTrainingProgramMenuUv[it][2];
                WIDE_ANCHOR(WIDE_LEFT);
                gSprites[2].x = -0x8C;
                gSprites[2].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[2], it * 2, 0);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
                gSprites[3].cy = 0x1E6;
                gSprites[3].x = -0x90;
                gSprites[3].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[3], it * 2 + 1, 0);
                GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
                WIDE_ANCHOR(WIDE_CENTER);
            }
            if (TR_UNPAUSED) {
                W[3]++;
            }
            if (TR_COUNT >= 10) {
                S[1]++;
            }
#ifdef VERSION_JP
            tx = gTrainingProgramRulesTexts[gSceneState[3]];
            TR_TEXT2(gSceneState[3], 0x10);
#else
            col = -1;
            tx = gTrainingProgramRulesTexts[gSceneState[3]];
            Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
#ifndef VERSION_JP
            Dlg_DrawPageIconIfMore(4);
#endif
            break;
        default:
            S[1] = 0x10;
            break;
        }
        TAIL();
        break;
    case 16:
        gSprites[2].scaley = 0x1000;
        gSprites[3].scaley = 0x1000;
        gSprites[2].mx = 0;
        gSprites[2].my = 0;
        gSprites[3].mx = 0;
        gSprites[3].my = 0;
        W[4] = 0;
        W[1] = S[3];
        S[1]++;
    case 17:
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x8A, 0x38, 0x10, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        if (gPadRepeat & 0x1000) {
            Dlg_ResetText();
            Snd_PlaySe(0);
            W[1]--;
            if (W[1] < 0) {
                W[1] = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Dlg_ResetText();
            Snd_PlaySe(0);
            W[1]++;
            if (W[1] >= 3) {
                W[1] = 0;
            }
        }
        for (it = 0; it < 3; it++) {
            gSprites[2].u = gTrainingProgramMenuUv[it][0];
            gSprites[2].v = gTrainingProgramMenuUv[it][2];
            WIDE_ANCHOR(WIDE_LEFT);
            gSprites[2].x = -0x8C;
            gSprites[2].y = it * 0x18 - 0x5C;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            if (D_8010D230[1] == it) {
                gSprites[3].cy = 0x1E7;
            } else {
                gSprites[3].cy = 0x1E6;
            }
            gSprites[3].x = -0x90;
            gSprites[3].y = it * 0x18 - 0x60;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
#ifdef VERSION_JP
        tx = gTrainingProgramRulesTexts[D_8010D230[1]];
        TR_TEXT2(D_8010D230[1], 0x10);
#else
        col = -1;
        tx = gTrainingProgramRulesTexts[W[1]];
        Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
#ifndef VERSION_JP
        Dlg_DrawPageIconIfMore(4);
#endif
        if (gDlgTextDone) {
#ifndef VERSION_JP
            WIDE_ANCHOR(WIDE_LEFT);
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x9A, 0x38, 0x10, 0xB8, 0xB0, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
            WIDE_ANCHOR(WIDE_CENTER);
#endif
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                switch (W[1]) {
                case 0:
                    S[1] = 0x12;
                    S[3] = 0;
                    for (i = 1; i < 5; i++) {
                        rp = PS1_ADDR(0x80160000);
                        it = rp[i + 1];
                        Lzss_Decode(it + (u8 *)rp, PS1_ADDR(0x80120000), 0);
                        Tim_LoadAt(PS1_ADDR(0x80120000), gTrainingTimRects[i].x, gTrainingTimRects[i].y,
                                      gTrainingTimRects[i].w, gTrainingTimRects[i].h);
                        DrawSync(0);
                    }
                    break;
                case 1:
                    S[1] = 0x12;
                    S[3] = 1;
                    for (i = 5; i < 9; i++) {
                        rp = PS1_ADDR(0x80160000);
                        it = rp[i + 1];
                        Lzss_Decode(it + (u8 *)rp, PS1_ADDR(0x80120000), 0);
                        Tim_LoadAt(PS1_ADDR(0x80120000), gTrainingTimRects[i].x, gTrainingTimRects[i].y,
                                      gTrainingTimRects[i].w, gTrainingTimRects[i].h);
                        DrawSync(0);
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
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Dlg_ResetText();
        gSprites[2].my = 8;
        gSprites[2].mx = 0;
        gSprites[2].scaley = 0;
        gSprites[3].mx = 0;
        gSprites[3].my = 0xC;
        gSprites[3].scaley = 0;
        D_8010D230[3] = 0;
        S[1]++;
    case 19:
        tx = gTrainingProgramTexts[gSceneState[3]];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone) {
            SMOOTH_PLACE(2040, 0, W[3]);
            for (it = 0; it < 3; it++) {
                gSprites[2].scaley = gSprites[3].scaley = Menu_OpenScale(W[3], it);
                gSprites[2].u = gTrainingStartMenuUv[it][0];
                gSprites[2].v = gTrainingStartMenuUv[it][2];
                WIDE_ANCHOR(WIDE_LEFT);
                gSprites[2].x = -0x8C;
                gSprites[2].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[2], it * 2, 0);
                GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
                gSprites[3].cy = 0x1E6;
                gSprites[3].x = -0x90;
                gSprites[3].y = it * 0x18 - 0x54;
                SMOOTH_SPRITE(&gSprites[3], it * 2 + 1, 0);
                GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
                WIDE_ANCHOR(WIDE_CENTER);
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
        it = (rsin(D_8010D230[4]) * 200) >> 12;
        Training_DrawProgramPicture(gSceneState[3], 200 - it, 0);
        TAIL();
        break;
    case 20:
        D_8010D230[1] = 0;
        gSprites[2].mx = 0;
        gSprites[2].my = 0;
        gSprites[2].scaley = 0x1000;
        gSprites[3].mx = 0;
        gSprites[3].my = 0;
        gSprites[3].scaley = 0x1000;
        S[1]++;
    case 21:
#ifndef VERSION_JP
        WIDE_ANCHOR(WIDE_LEFT);
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 2);
        WIDE_ANCHOR(WIDE_CENTER);
#endif
        tx = gTrainingProgramTexts[gSceneState[3]];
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
            gSprites[2].u = gTrainingStartMenuUv[it][0];
            gSprites[2].v = gTrainingStartMenuUv[it][2];
            WIDE_ANCHOR(WIDE_LEFT);
            gSprites[2].x = -0x8C;
            gSprites[2].y = it * 0x18 - 0x5C;
            GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
            if (D_8010D230[1] == it) {
                gSprites[3].cy = 0x1E7;
            } else {
                gSprites[3].cy = 0x1E6;
            }
            gSprites[3].x = -0x90;
            gSprites[3].y = it * 0x18 - 0x60;
            GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            switch (D_8010D230[1]) {
            case 0:
                gSceneStep = 0x1A;
                break;
            case 1:
                gSceneStep = 0x16;
                break;
            case 2:
            default:
                gSceneStep = 0x18;
                break;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneStep = 0x16;
        }
        Training_DrawProgramPicture(gSceneState[3], 0, 0);
        TAIL();
        break;
    case 22:
        Dlg_ResetText();
        S[2] = 0;
        D_8010D230[4] = 0x400;
        S[1]++;
    case 23:
        tx = gTrainingProgramTexts[S[3] + 3];
        Dlg_DrawText(tx, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        if (S[2] == 0) {
            if (gDlgTextDone) {
                Dlg_DrawPageIcon(4);
                if (D_8010D230[4] > 0) {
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
        it = (rsin(D_8010D230[4]) * 200) >> 12;
        Training_DrawProgramPicture(gSceneState[3], 200 - it, 0);
        TAIL();
        break;
    case 24:
        Dlg_ResetText();
        S[1]++;
    case 25:
#ifdef VERSION_JP
        tx = gTrainingProgramTexts[gSceneState[3] + 6];
        TR_TEXT2(gSceneState[3], 0);
#else
        col = -1;
        tx = gTrainingProgramTexts[S[3] + 6];
        Dlg_DrawText(tx, 8, 0xB0, col, col);
#endif
        Dlg_DrawPageIconIfMore(4);
        if (gDlgTextDone) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                S[1] = 0x12;
            }
        }
        Training_DrawProgramPicture(gSceneState[3], 0, 0);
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
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            }
            S[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            break;
        default:
            S[1]++;
            break;
        }
        Training_DrawProgramPicture(gSceneState[3], 0, 0);
        break;
    case 28:
        S[1]++;
    case 29:
        switch (gSceneState[3]) {
        case 0:
            gSmScene.w = 0x10010;
            break;
        case 1:
            gSmScene.w = 0x10011;
            break;
        case 2:
            gSave[0].unk320[0].battleSpecies = gSave[0].unk320[0].species;
            gSave[0].unk320[0].battleForm = gModelForms[gSave[0].unk320[0].stage[1]][gSave[0].unk320[0].stage[0]];
            gSave[0].unk320[0].gear[0].unk1 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].power;
            gSave[0].unk320[0].gear[0].unk3 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].luck;
            cls = 0;
            for (j = 1; j < 3; j++) {
                if (gSave[0].unk320[0].gear[0].unk0 >= gWeaponGroupStarts[j]) {
                    cls++;
                }
            }
            printf(gGearWeaponLevelFormat, cls);
            j = gSave[0].unk320[0].gear[1].unk0;
            gSave[0].unk320[0].gear[0].unk4 = cls;
            gSave[0].unk320[0].gear[0].unk5 = gWeaponStats[gSave[0].unk320[0].gear[0].unk0].type;
            gSave[0].unk320[0].gear[1].unk1 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate;
            do { /* REFACTOR(layout) */
                gSave[0].unk320[0].gear[1].unk3 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].charges;
                cls = 0;
            } while (0);
            for (k = 1; k < 3; k++) {
                if (j >= gReflectorGroupStarts[k]) {
                    cls++;
                }
            }
            printf(gGearReflectorLevelFormat, cls);
            gSave[0].unk320[0].gear[1].unk4 = cls;
            gSave[0].unk320[0].gear[1].unk5 = gReflectorStats[gSave[0].unk320[0].gear[1].unk0].type;
            gSave[1].unk320[0] = gSave[0].unk320[0];
            gBattleSetup.unk0 = 1;
            gBattleSetup.unk2 = 1;
            gBattleSetup.unk6 = 3;
            gBattleSetup.unk4 = 0;
            gBattleSetup.unk8[0] = 0;
            gBattleSetup.unk8[1] = 0;
            gBattleCtx[0] = 0x1000F;
            gBattleCtx[1] = 30;
            gBattleCtx[2] = 4;
            gBattleCtx[3] = 3;
            gNowLoading = 1;
            gBattleCtx[5] = 0;
            gBattleCtx[6] = 0;
            gBattleCtx[8] = 0;
            gBattleCtx[7] = 0;
            gBattleCtx[9] = 0;
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            gStoryState.w = 0x10009;
            gSceneStep = 30;
            gBattleCtx[4] = gTournamentPrizes[0][1];
            break;
        }
        break;
    case 30:
        if (gSave[0].unk320[0].kind == 1 && gDragonClassTable[gSave[0].unk320[0].stage[1] % 3][gSave[0].unk320[0].stage[0]] != 6) {
            printf(gTrainingGrowDebugText);
            Dragon_ApplyGrowth(1, 0, 0, 1, gBattleCtx[10], gBattleCtx[11], gBattleCtx[12]);
        } else {
            printf(gTrainingNoGrowDebugText);
            gBattleCtx[10] = 0;
            gBattleCtx[11] = 0;
            gBattleCtx[12] = 0;
            Dragon_ApplyGrowth(1, 0, 0, 1, 0, 0, 0);
        }
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Tim_LoadBackground(5);
        S[2] = 0;
        S[1]++;
    case 31:
        switch (S[2]) {
        case 0:
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            S[2]++;
        case 1:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            break;
        case 2:
            Dlg_ResetText();
            S[2]++;
        case 3:
            Dlg_DrawText(gTrainingResultWaitText, 8, 0xB0, -1, -1);
            if (gDlgTextDone) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            break;
        case 4:
            Dlg_ResetText();
            W[10] = ((gSave[0].unk320[0].unk56 * 100 + gSave[0].unk320[0].unk58) * gBattleCtx[11]) / 100;
            q = (gSave[0].unk320[0].unk52 * 100 + gSave[0].unk320[0].unk54) * gBattleCtx[10] * 15 / 10;
            W[12] = q / 100;
            W[11] = ((gSave[0].unk320[0].unk5A * 100 + gSave[0].unk320[0].unk5C) * gBattleCtx[12]) / 100;
            S[2]++;
        case 5:
            for (i = 0; i < 4; i++) {
                for (it = 0; it < TR_ROW; it++) {
                    buf[i][it] = gTrainingResultText[i][it];
                }
            }
            {
                s32 *pi = &it;
                s32 *w = W;
                s32 *pd = digits;
                s32 x;
                it = w[10];
                Num_SplitDigits(pi, pd);
                i = digits[6];
                x = TR_BLANK;
                if (i != 0) {
                    x = i + TR_DIGIT;
                }
                buf[0][TR_NUM] = x;
                buf[0][TR_NUM + 1] = (u16)digits[7] + TR_DIGIT;
                it = w[11];
                Num_SplitDigits(pi, pd);
                i = digits[6];
                x = TR_BLANK;
                if (i != 0) {
                    x = i + TR_DIGIT;
                }
                buf[1][TR_NUM] = x;
                buf[1][TR_NUM + 1] = (u16)digits[7] + TR_DIGIT;
                it = w[12];
                Num_SplitDigits(pi, pd);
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
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    S[2]++;
                }
            }
            break;
        case 6:
            Dlg_ResetText();
            D_8010D230[1] = Rng_Range(8);
            S[2]++;
        case 7:
            TR_LAST_COLOR(col);
            tx = gTrainingCommentTexts[D_8010D230[1]];
            Dlg_DrawText(tx, 8, 0xB0, -1, col);
            Dlg_DrawPageIconIfMore(4);
            if (gDlgTextDone) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    S[2]++;
                }
            }
            break;
        case 8:
            Fade_Start(0x10001, 0x20, 0x50000000, 0);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            S[2]++;
        case 9:
            if (gFade.unk6 == 0) {
                S[2]++;
            }
            TR_LAST_COLOR(col);
            tx = gTrainingCommentTexts[D_8010D230[1]];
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
        gSmScene.w = 0x10001;
        break;
    }
done:
    Dlg_AnimateFace(0);
    Portrait_Draw(-8, -0x68, D_8010D230[2], 0x38);
    for (it = 0; it < 2; it++) {
        GsSortSprite(&gSprites[it + 8], &gOt3[gActiveBuffer], 1);
    }
}
