#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void File_Load(char *, void *);
void Menu_MoveListCursor(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
void Snd_PlaySe(s32 arg0);
void Menu_ResetChoiceBox(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dlg_ResetText(void);
void Text_DrawLines(s16 *arg0, s16 arg1, s16 arg2);

/* RS_SELL is the state of the sell dialog. JP has no confirm dialog
 * for the swap and no "cannot swap" dialog, so it has two states less. */
#ifdef VERSION_JP
#define RS_SELL 3
#else
#define RS_SELL 5
#endif

/* US 0x800A4D80 */
void ReflectorStorage_Run(void) {
    u8 buf[100];
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 lim;
    s32 w;

    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        File_Load(gReflectorStoragePicturesFile, PS1_ADDR(0x80160000));
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        Sprite_Set(1, 1, 0x240, 0x100, 0x1000000, 0xC8, 0x30, 0x68, 0x68, 0, 0x80, 0x2C0, 0x1F4);
        D_8010D230[2] = 1;
        gSceneState[3] = 0;
        gSmScene.s.unk2 = 0;
    }
    if (gSceneState[3] == 0) {
        if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (++D_8010D230[4] >= 3) {
                D_8010D230[4] = 0;
            }
            D_8010D230[2] = 1;
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (--D_8010D230[4] < 0) {
                D_8010D230[4] = 2;
            }
            D_8010D230[2] = 1;
        }
    }
    D_8010D230[0] = D_8010D230[D_8010D230[4] * 2 + 8];
    D_8010D230[1] = D_8010D230[D_8010D230[4] * 2 + 9];
    D_8010D230[3] = 0;
    for (i = gReflectorGroupStarts[D_8010D230[4]]; i < gReflectorGroupStarts[D_8010D230[4]] + gReflectorGroupSizes[D_8010D230[4]]; i++) {
        if (gSave[0].unk29D[i] != 0) {
            buf[D_8010D230[3]] = i;
            D_8010D230[3]++;
        }
    }
    switch (gSceneState[3]) {
    case 0:
        if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSmScene.w = 0x10002;
            break;
        }
        if (D_8010D230[3] != 0) {
            s32 t;

            Menu_MoveListCursor(8, gPadRepeat, D_8010D230[3], &D_8010D230[0], &D_8010D230[1]);
            t = D_8010D230[0] + D_8010D230[1];
            if (D_8010D230[6] != t) {
                D_8010D230[2] = 1;
                D_8010D230[6] = t;
            }
            D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
            D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
            if (gPadPressed & SM_PAD_OK) {
                if (D_8010D230[2] == 0) {
                    Snd_PlaySe(1);
                    gSceneState[3]++;
                    break;
                }
            } else if (D_8010D230[2] == 0) {
                break;
            }
            Tim_LoadEntryAt(buf[D_8010D230[0] + D_8010D230[1]] >> 1, 0x240, 0x180, 0x2C0, 0x1F4);
            D_8010D230[2] = 0;
        }
        break;
    case 1:
        if (gPadPressed & 0x5000) {
            Snd_PlaySe(0);
            D_8010D230[7]++;
        }
        D_8010D230[7] &= 1;
        Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0x80, 0x68, 0x40, 0x18, 0x80, 0x70, 0x380, 0x1E9);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0x80, 0x89, 0x40, 0x18, 0xC0, 0x70, 0x380, 0x1E9);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        Sprite_Set(4, 0, 0x380, 0x138, 0, 0x78, 0x48, 0x50, 0x18, 0x60, 0x38, 0x390, 0x1E5);
        for (i = 0; i < 2; i++) {
            if (i == D_8010D230[7]) {
                gSprites[4].cy = 0x1E5;
            } else {
                gSprites[4].cy = 0x1E6;
            }
            gSprites[4].y = i * 0x20 - 0x10;
            GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        }
        if (gPadPressed & SM_PAD_OK) {
            if (D_8010D230[7] == 0) {
                gSceneState[3] = 2;
            } else {
                Snd_PlaySe(1);
                Dlg_ResetText();
                Menu_ResetChoiceBox(0);
                D_8010D230[5] = 1;
                gSceneState[3] = RS_SELL;
                i = buf[D_8010D230[0] + D_8010D230[1]];
                D_8010D230[14] = gReflectorStats[i].price / 4;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneState[3] = 0;
        }
        break;
    case 2:
#ifdef VERSION_JP
        /* JP swaps at once, with no confirm dialog. One copy of the refusal
         * for each failed test, as in src/job/sm/800A32D4.c. */
        if (gSave[0].unk320[0].kind == 0) {
            Snd_PlaySe(4);
            gSceneState[3] = 100;
            break;
        }
        if (gSave[0].unk320[0].awake == 0) {
            Snd_PlaySe(4);
            gSceneState[3] = 100;
            break;
        }
        if (gSave[0].unk320[0].stage[0] < 3) {
            i = buf[D_8010D230[0] + D_8010D230[1]];
            if (gSave[0].unk320[0].stage[0] < 2) {
                if (i >= gReflectorGroupStarts[1]) {
                    Snd_PlaySe(4);
                    gSceneState[3] = 100;
                    break;
                }
            } else {
                if (i >= gReflectorGroupStarts[2]) {
                    Snd_PlaySe(4);
                    gSceneState[3] = 100;
                    break;
                }
            }
        }
        Snd_PlaySe(10);
#else
        if (gSave[0].unk320[0].kind != 0 && gSave[0].unk320[0].awake != 0) {
            s32 c;

            if (gSave[0].unk320[0].stage[0] >= 3) {
                goto ok;
            }
            i = buf[D_8010D230[0] + D_8010D230[1]];
            if (gSave[0].unk320[0].stage[0] < 2) {
                c = i < gReflectorGroupStarts[1];
            } else {
                c = i < gReflectorGroupStarts[2];
            }
            if (c != 0) {
                goto ok;
            }
        }
        Snd_PlaySe(4);
        gSceneState[3] = 4;
        break;
    ok:
        Snd_PlaySe(10);
        gSceneState[3] = 3;
        break;
    case 3:
        Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0x70, 0x6C, 0x60, 0x10, 0x48, 0xE0, 0x380, 0x1E9);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x60, 0x18, 0, 0x38, 0x390, 0x1E5);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        if (gPadPressed & 0xF0F0)
#endif
        {
            s32 m;
            s32 c;

            m = D_8010D230[3];
            if (gSave[0].unk320[0].gear[1].unk0 < 78) {
                i = gSave[0].unk320[0].gear[1].unk0;
                if (gSave[0].unk29D[i] == 0) {
                    c = 0;
                    for (j = 0; j < 2; j++) {
                        if (i >= gReflectorGroupStarts[j + 1]) {
                            c++;
                        }
                    }
                    if (D_8010D230[4] == c) {
                        m++;
                    }
                }
                gSave[0].unk29D[i]++;
            }
            i = buf[D_8010D230[0] + D_8010D230[1]];
            gSave[0].unk320[0].gear[1].unk0 = i;
            if (--gSave[0].unk29D[i] < 2) {
                m--;
            }
            if (m < D_8010D230[3] && m > 0) {
                c = D_8010D230[3] - 1;
                if (D_8010D230[0] + D_8010D230[1] >= c) {
                    if (D_8010D230[1] > 0) {
                        D_8010D230[1]--;
                    } else {
                        D_8010D230[0]--;
                    }
                } else if (D_8010D230[1] + 7 >= c) {
                    if (D_8010D230[1] > 0) {
                        D_8010D230[1]--;
                    }
                }
            }
            D_8010D230[2] = 1;
            D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
            D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
            gSceneState[3] = 100;
        }
        break;
#ifndef VERSION_JP
    case 4:
        Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0x74, 0x6C, 0x58, 0x10, 0xA8, 0xE0, 0x380, 0x1E9);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        Sprite_Set(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x60, 0x18, 0, 0x38, 0x390, 0x1E5);
        GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 2);
        if (gPadPressed & 0xF0F0) {
            gSceneState[3] = 100;
        }
        break;
#endif
    case RS_SELL:
        if (gPadPressed & 0x5000) {
            Snd_PlaySe(0);
            D_8010D230[5]++;
        } else {
            if (gChoiceBox.unk8 != 0) {
                if (gPadPressed & SM_PAD_OK) {
                    if (D_8010D230[5] == 0) {
                        Snd_PlaySe(9);
                        i = buf[D_8010D230[0] + D_8010D230[1]];
                        if (--gSave[0].unk29D[i] == 0) {
                            s32 c;

                            c = D_8010D230[3] - 1;
                            if (c > 0) {
                                if (D_8010D230[0] + D_8010D230[1] >= c) {
                                    if (D_8010D230[1] > 0) {
                                        D_8010D230[1]--;
                                    } else {
                                        D_8010D230[0]--;
                                    }
                                } else if (D_8010D230[1] + 7 >= c) {
                                    if (D_8010D230[1] > 0) {
                                        D_8010D230[1]--;
                                    }
                                }
                            }
                        }
                        D_8010D230[2] = 1;
                        D_8010D230[D_8010D230[4] * 2 + 8] = D_8010D230[0];
                        D_8010D230[D_8010D230[4] * 2 + 9] = D_8010D230[1];
                        gSave[0].unk224 += D_8010D230[14];
                        if (gSave[0].unk224 > 99999999) {
                            gSave[0].unk224 = 99999999;
                        }
                        gSceneState[3] = 100;
                    } else {
                        Snd_PlaySe(1);
                        gSceneState[3] = 1;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSceneState[3] = 1;
                }
            }
            D_8010D230[5] &= 1;
        }
        Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
        WIDE_ANCHOR(WIDE_LEFT);
#ifdef VERSION_JP
        Text_DrawNumber(D_8010D230[14], 0x48, 0xB0, 4);
#else
        Text_DrawNumber(D_8010D230[14], 0x18, 0xD0, 4);
#endif
        Text_DrawLines(gStorageSellText, 8, 0xB0);
        WIDE_ANCHOR(WIDE_CENTER);
        break;
    default:
        gSceneState[3] = 0;
        break;
    }
    if (D_8010D230[3] != 0) {
        n = 8;
        WIDE_ANCHOR(WIDE_LEFT);
        if (D_8010D230[3] - D_8010D230[1] < 9) {
            n = D_8010D230[3] - D_8010D230[1];
        }
        for (j = D_8010D230[1]; j < D_8010D230[1] + n; j++) {
            if (buf[j] & 1) {
                Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            }
            k = buf[j];
#ifdef VERSION_JP
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(gReflectorNames[k][i], i * 12 + 0x18, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
            }
#else
            for (i = 0; i < 12; i++) {
                Text_DrawGlyph(gReflectorNames[k][i], i * 8 + 0x18, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
            }
#endif
            Text_DrawNumber(gSave[0].unk29D[k], 0x90, j * 16 + 0x28 - D_8010D230[1] * 16, 3);
        }
        WIDE_ANCHOR(WIDE_RIGHT);
        GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        WIDE_ANCHOR(WIDE_LEFT);
        Box_Set(1, 0x50000000, -0x88, -0x50, 0x90, 0x10, 0x96, 0x32, 0);
        i = 1;
        if (gSceneState[3] == 0) {
            j = (gFrameCount * 8) & 0xFF;
            if (j & 0x80) {
                k = 0x11F - j;
            } else {
                k = j + 0x20;
            }
        } else {
            k = 0x80;
        }
        gBoxes[i].y = D_8010D230[0] * 16 - 0x50;
        gBoxes[i].r = k;
        gBoxes[i].g = k;
        gBoxes[i].b = k;
        SMOOTH_PULSE(3, D_8010D230[0]);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
        if (gSceneState[3] != RS_SELL) {
            if (gSave[0].unk320[0].gear[1].unk0 < 78) {
                lim = gSave[0].unk320[0].gear[1].unk0;
            } else {
                lim = 78;
            }
            w = buf[D_8010D230[0] + D_8010D230[1]];
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(gGearLabels[3][i + 1], i * 16 + 0x10, 0xB0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(gGearLabels[3][i + 1], i * 8 + 8, 0xB0, 3);
            }
#endif
            Text_DrawNumber(gReflectorStats[w].charges, 0x50, 0xB0, 3);
            k = gReflectorStats[w].charges - gReflectorStats[lim].charges;
            if (k < 0) {
                k = -k;
                Text_DrawGlyph(0x4DA, 0x80, 0xB0, 3);
            } else {
                Text_DrawGlyph(0x4D7, 0x80, 0xB0, 3);
            }
            Text_DrawNumber(k, 0x90, 0xB0, 2);
#ifdef VERSION_JP
            Text_DrawGlyph(gStatusUnitsRest[0], 0x68, 0xB0, 3);
#else
            Text_DrawGlyph(0x54, 0x68, 0xB0, 3);
#endif
            Text_DrawGlyph(gStorageGlyphs[0], 0x70, 0xB0, 3);
            Text_DrawGlyph(gStorageGlyphs[1], 0xA0, 0xB0, 3);
#ifdef VERSION_JP
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(gGearLabels[4][i + 1], i * 16 + 0x10, 0xC0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(gGearLabels[4][i + 1], i * 8 + 8, 0xC0, 3);
            }
#endif
            Text_DrawNumber(gReflectorStats[w].rate, 0x50, 0xC0, 3);
            k = gReflectorStats[w].rate - gReflectorStats[lim].rate;
            if (k < 0) {
                k = -k;
                Text_DrawGlyph(0x4DA, 0x80, 0xC0, 3);
            } else {
                Text_DrawGlyph(0x4D7, 0x80, 0xC0, 3);
            }
            Text_DrawNumber(k, 0x90, 0xC0, 3);
            Text_DrawGlyph(gGearUnits[4], 0x68, 0xC0, 3);
            Text_DrawGlyph(gStorageGlyphs[0], 0x70, 0xC0, 3);
            Text_DrawGlyph(gStorageGlyphs[1], 0xA8, 0xC0, 3);
#ifdef VERSION_JP
            for (i = 0; i < 2; i++) {
                Text_DrawGlyph(gGearLabels[5][i + 1], i * 16 + 0x10, 0xD0, 3);
            }
#else
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(gGearLabels[5][i + 1], i * 8 + 8, 0xD0, 3);
            }
#endif
            k = gReflectorStats[w].weight;
            if (k < 0) {
                k = -k;
                Text_DrawGlyph(0x4DA, 0x40, 0xD0, 3);
            }
            Text_DrawNumber(k, 0x48, 0xD0, 2);
            Text_DrawNumber((s16)(gReflectorStats[w].weightFrac / 10), 0x60, 0xD0, 1);
            k = (gReflectorStats[w].weight * 100 + gReflectorStats[w].weightFrac) - (gReflectorStats[lim].weight * 100 + gReflectorStats[lim].weightFrac);
            if (k < 0) {
                k = -k;
                Text_DrawGlyph(0x4DA, 0x80, 0xD0, 3);
            } else {
                Text_DrawGlyph(0x4D7, 0x80, 0xD0, 3);
            }
            Text_DrawNumber(k / 100, 0x90, 0xD0, 2);
            Text_DrawNumber(k % 100 / 10, 0xA8, 0xD0, 1);
            Text_DrawGlyph(gPanelGlyphs[1], 0x68, 0xD0, 3);
            Text_DrawGlyph(gStorageGlyphs[0], 0x70, 0xD0, 3);
            Text_DrawGlyph(gStorageGlyphs[1], 0xB0, 0xD0, 3);
            Text_DrawGlyph(0x5A8, 0x58, 0xD0, 3);
            Text_DrawGlyph(0x5A8, 0xA0, 0xD0, 3);
            WIDE_ANCHOR(WIDE_RIGHT);
#ifdef VERSION_JP
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(gStorageGlyphs[i + 2], i * 16 + 0xC0, 0xD0, 3);
            }
            Text_DrawNumber(gReflectorStats[w].price / 4, 0xF8, 0xD0, 4);
            Text_DrawGlyph(gPanelGlyphs[4], 0x118, 0xD0, 3);
#else
            for (i = 0; i < 5; i++) {
                Text_DrawGlyph(gStorageGlyphs[i + 2], i * 8 + 0xB8, 0xD0, 3);
            }
            Text_DrawNumber(gReflectorStats[w].price / 4, 0xF0, 0xD0, 4);
            Text_DrawGlyph(gPanelGlyphs[4], 0x110, 0xD0, 3);
#endif
        }
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    Sprite_Set(4, 0, 0x2C0, 0x100, 0, 0xE4, 0x10, 0x40, 0x18, 0x40, 0x70, 0x380, 0x1E9);
    GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 3);
    i = gSave[0].unk224;
    if (i > 999999) {
        i = 999999;
    }
    Text_DrawNumber(i, 0xE8, 0x10, 6);
    Sprite_Set(4, 0, 0x312, 0x100, 0, 0x118, 0x10, 8, 0x10, 0xF8, 0xA0, 0x380, 0x1E4);
    GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 3);
    WIDE_ANCHOR(WIDE_LEFT);
    Sprite_Set(3, 0, 0x300, 0x100, 0, 0x38, 0x18, 0x48, 0x10, 0x90, 0x80, 0x380, 0x1E4);
    GsSortSprite(&gSprites[3], &gOt0[gActiveBuffer], 4);
    Sprite_Set(3, 0, 0x300, 0x100, 0, 0x78, 0x18, 0x10, 0x10, gStorageGroupUv[D_8010D230[4]][0],
                  gStorageGroupUv[D_8010D230[4]][1], 0x380, 0x1E4);
    GsSortSprite(&gSprites[3], &gOt0[gActiveBuffer], 4);
    Sprite_Set(4, 0, 0x380, 0x138, 0, 0x38, 0x18, 0x50, 0x10, 0xB0, 0x38, 0x390, 0x1E5);
    GsSortSprite(&gSprites[4], &gOt0[gActiveBuffer], 4);
    i = gFrameCount & 8;
    if (i == 0) {
        Sprite_Set(3, 0, 0x300, 0x100, 0, 0x28, 0x1C, 8, 8, 0xD8, 0x80, 0x380, 0x1E4);
        GsSortSprite(&gSprites[3], &gOt0[gActiveBuffer], 4);
        Sprite_Set(3, 0, 0x300, 0x100, 0, 0x90, 0x1C, 8, 8, 0xD8, 0x88, 0x380, 0x1E4);
        GsSortSprite(&gSprites[3], &gOt0[gActiveBuffer], 4);
    }
    WIDE_ANCHOR(WIDE_CENTER);
    Box_Set(0, 0x60000000, -0xA0 - WIDE_COLUMNS, 0x34, 0x140 + WIDE_COLUMNS * 2, 0x44, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[0], &gOt0[gActiveBuffer], 4);
    WIDE_ANCHOR(WIDE_RIGHT);
    Box_Set(2, 0x60000000, 0x28, -0x48, 0x68, 0x68, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[2], &gOt0[gActiveBuffer], 4);
    WIDE_ANCHOR(WIDE_LEFT);
    Box_Set(3, 0x60000000, -0x90, -0x58, 0xA0, 0x88, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[3], &gOt0[gActiveBuffer], 4);
    WIDE_ANCHOR(WIDE_RIGHT);
    Box_Set(3, 0x60000000, 0x45, -0x67, 0x3E, 0xE, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[3], &gOt0[gActiveBuffer], 4);
    WIDE_ANCHOR(WIDE_CENTER);
    for (i = 0; i < 2; i++) {
        GsSortSprite(&gSprites[8 + i], &gOt3[gActiveBuffer], 1);
    }
}
