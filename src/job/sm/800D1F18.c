#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers. The region map gives their US exe
 * addresses.
 */

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopSe(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

void Dlg_ResetText(void);
u8 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Breed_DrawStats(void);
void Breed_DrawSpecies(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* The entries of `v` in Nursery_MakeDragon. A host needs all nine. */
#ifdef PSX
#define STAT_SLOTS 8
#else
#define STAT_SLOTS 9
#endif

/* US 0x800D1F18 */
#ifdef VERSION_JP
/* JP has a one-glyph TYPE label, six-glyph names, one page of help text
 * and no CLOSE button here. OK and BACK also open the help and leave. */
void Nursery_MakeDragon(void) {
    NurseryTypeNames t = gNurseryTypeNames;
    /* Nine values are written, but the retail array has eight. v[8] is in
     * the stack slot where this function saves $s0. */
    float v[STAT_SLOTS];
    s16 i;
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && gFade.unk6 == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        Snd_StopSe(5);
        gBiobankLastCell = 0;
        if ((gSave[0].unkC44 >> 12) & 1) {
            gDlgText = gNurseryMakeText;
        } else {
            gDlgText = gNurseryMakeFirstText;
        }
        gDlgLineDone = 0;
        gNurseryMakePhase = 0;
        gNurseryMakeTalk = 1;
        gChoiceFrames = 0;
        gSave[0].unk320[17].kind = 1;
        for (i = 0; i < 2; i++) {
            gSave[0].unk320[17].age[i] = 0;
            gSave[0].unk320[17].stage[i] = 0;
            gSave[0].unk320[17].rank[i] = i * 2 + 3;
        }
        gSave[0].unk320[17].awake = 0;
        for (i = 0; i < 5; i++) {
            gSave[0].unk320[17].unk2C[i] = 0;
        }
        gShopSlideStep = 0;
    }
    if (gShopSlideStep < 16 && gFade.unk6 == 0 && gFade.unk0 == 0) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0 && gNurseryMakePhase == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        } else if (((gDlgTextDone != 0 || gDlgTextHasMore != 0) && gNurseryMakePhase == 0) ||
                   (gDlgTextHasMore != 0 && gNurseryMakePhase == 3)) {
            Dlg_DrawNextIcon();
        }
    }
    Sprite_Init(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
    D_8010DB48.w = 8;
    D_8010DB48.h = 0x10;
    D_8010DB48.r = 0xFF;
    D_8010DB48.g = D_8010DB48.b = 0x30;
    for (i = 0; gNurseryBoosts[i] != 0; i++) {
        if (i >= 2) {
            break;
        }
        D_8010DB48.x = gNurseryBoostMarkX[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.y = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
        WIDE_ANCHOR(WIDE_CENTER);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    /* In cases 4 and 5 retail has the glyphs of t.v[1] and t.v[2] (0x457
     * and 0x492) as numbers. A local const array could give that, but its
     * rodata would not be at gNurseryTypeNames: two other tables are between it
     * and the jump tables. */
    WIDE_ANCHOR(WIDE_LEFT);
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        Text_DrawGlyph(t.v[gBreedNameSum / 2], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = gBreedNameSum / 3 * 2;
        break;
    case 3:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = gBreedNameSum / 3 + 1;
        break;
    case 4:
        Text_DrawGlyph(0x457, 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = 1;
        break;
    case 5:
        Text_DrawGlyph(0x492, 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = 2;
        break;
    case 6:
        Text_DrawGlyph(t.v[gBreedNameSum / 3], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].type = gBreedNameSum / 3;
        break;
    }
    Text_DrawGlyph(0x4AB, 0x98, 0x1C, 0x31);
    /* REFACTOR(count): len is used again as the inner glyph counter. */
    len = 0;
    for (i = 0; i < 6; i++) {
        Text_DrawGlyph(gNameEntryText[i], i * 16 + 0xBA, 0x1C, 0x31);
        if (gNameEntryText[i] != 0) {
            len = i + 1;
        }
    }
    gPanelBox.attribute = 0x40000000;
    gPanelBox.x = -0x1A;
    gPanelBox.r = gPanelBox.g = gPanelBox.b = 0;
    gPanelBox.y = -0x60;
    gPanelBox.w = 0x28;
    gPanelBox.h = 0x18;
    GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
    gPanelBox.x = 0x16;
    gPanelBox.y = -0x60;
    gPanelBox.w = len * 16 + 8;
    gPanelBox.h = 0x18;
    GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
    WIDE_ANCHOR(WIDE_CENTER);
    Breed_DrawSpecies();
    if (gNurseryMakePhase == 1 && gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        WIDE_ANCHOR(WIDE_LEFT);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 12; len++) {
                Text_DrawGlyph(gNurseryBoostTexts[gNurseryBoostCursor][i][len], len * 12 + 8, i * 16 + 0xB0, 0);
            }
        }
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gFade.unk6 != 0) {
        return;
    }
    if (gFade.unk0 != 0) {
        gLabRoom = 0x80000001;
        gReceptionStep = 0x80000002;
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (ok != 0 && gNurseryMakePhase == 2) {
                if (gChoiceCursor == 0) {
                    if (((gSave[0].unkC44 >> 12) & 1) == 0) {
                        gDlgText = gNurseryMakeFirstEndText;
                    } else {
                        gDlgText = gNurseryMakeEndText;
                    }
                    gDlgLineDone = 0;
                    gNurseryMakePhase = 3;
                    gNurseryMakeTalk = 1;
                    for (i = 0; i < 9; i++) {
                        v[i] = gBreedPhraseStats[gBreedPhrase][i] +
                               gBreedSpeciesStats[gBreedSpecies & 7][i];
                        if (i == 0) {
                            v[0] = v[0] / 10;
                        }
                        if (i == gNurseryBoosts[0] - 1 || i == gNurseryBoosts[1] - 1) {
                            v[i] = v[i] * 1.2;
                        } else {
                            v[i] = v[i] * 1.1;
                        }
                    }
                    gSave[0].unk320[17].wisdom = (s8)v[3];
                    switch (gBreedPhrase) {
                    case 0x20:
                    case 0x23:
                    case 0x24:
                    case 0x25:
                    case 0x2A:
                    case 0x2B:
                        gSave[0].unk320[17].unk67 = 1;
                        gSave[0].unk320[17].unk68 = 0;
                        break;
                    default:
                        gSave[0].unk320[17].unk67 = 0;
                        gSave[0].unk320[17].unk68 = 0;
                        break;
                    }
                    gSave[0].unk320[17].unk36 = v[0];
                    gSave[0].unk320[17].unk3A = v[1];
                    gSave[0].unk320[17].unk42 = v[2];
                    gSave[0].unk320[17].unk3E = v[4];
                    gSave[0].unk320[17].unk46 = v[5];
                    for (i = 0; i < 6; i++) {
                        v[i] = v[i] - (s16)v[i];
                    }
                    gSave[0].unk320[17].unk38 = v[0] * 100;
                    gSave[0].unk320[17].unk3C = v[1] * 100;
                    gSave[0].unk320[17].unk44 = v[2] * 100;
                    gSave[0].unk320[17].unk40 = v[4] * 100;
                    gSave[0].unk320[17].unk48 = v[5] * 100;
                    gSave[0].unk320[17].attacks = v[6];
                    for (i = 0; i < 2; i++) {
                        gSave[0].unk320[17].stageDays[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = gBreedPhraseRates[gBreedPhrase][i];
                        if (gBreedSpeciesRates[gBreedSpecies & 7][i] != 0) {
                            v[i] = gBreedSpeciesRates[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        /* REFACTOR(volatile): with a plain read, the JP
                         * compiler keeps the %hi of gBreedNameCategory from
                         * the test in a saved register. Retail loads it again
                         * in each pass. */
                        for (i = 0; i < 5; i++) {
                            v[i] = gBreedCategoryRates[*(volatile u8 *)&gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + gBreedCategoryRates[gBreedNameCategory][i];
                        }
                    }
                    gSave[0].unk320[17].unk4A = v[0] / 100;
                    gSave[0].unk320[17].unk4E = v[1] / 100;
                    gSave[0].unk320[17].unk56 = v[2] / 100;
                    gSave[0].unk320[17].unk52 = v[3] / 100;
                    gSave[0].unk320[17].unk5A = v[4] / 100;
                    for (i = 0; i < 6; i++) {
                        if (v[i] >= 100) {
                            v[i] = v[i] - 100;
                        }
                    }
                    gSave[0].unk320[17].unk4C = v[0];
                    gSave[0].unk320[17].unk50 = v[1];
                    gSave[0].unk320[17].unk58 = v[2];
                    gSave[0].unk320[17].unk54 = v[3];
                    gSave[0].unk320[17].unk5C = v[4];
                    if (gNurseryBoosts[0] % 3 == 0) {
                        gSave[0].unk320[17].unk66 = gNurseryBoosts[0] / 3 - 1;
                    } else if (gNurseryBoosts[1] % 3 == 0) {
                        gSave[0].unk320[17].unk66 = gNurseryBoosts[1] / 3 - 1;
                    } else {
                        gSave[0].unk320[17].unk66 = 2;
                    }
                } else {
                    gDlgText = gNurseryMakeAgainText;
                    gDlgLineDone = 0;
                    gNurseryMakePhase = 0;
                    gNurseryMakeTalk = 1;
                    gNurseryBoosts[1] = 0;
                    gNurseryBoostCursor = 1;
                    gNurseryBoosts[0] = 0;
                    gChoiceCursor = 0;
                    gChoiceFrames = 0;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                Dlg_ResetText();
            } else if (gNurseryMakePhase == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            } else if (gSprites[7].x == 0 && gNurseryMakePhase == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gNurseryMakePhase = 1;
                gNurseryMakeTalk = 0;
                gNurseryBoostCursor = 1;
            } else if (gNurseryMakePhase == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = gNurseryBoostCursor;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (gNurseryBoostCursor != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = gNurseryBoostCursor;
                        Snd_PlaySe(1);
                        gDlgText = gNurseryMakeConfirmText;
                        gDlgLineDone = 0;
                        gNurseryMakePhase = 2;
                        gNurseryMakeTalk = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gSprites[7].x == 0 && gNurseryMakePhase == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gNurseryMakePhase = 1;
                gNurseryMakeTalk = 0;
                gNurseryBoostCursor = 1;
            } else if (gNurseryMakePhase == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            } else if (ok != 0 && gNurseryMakePhase == 2) {
                Snd_PlaySe(4);
                gDlgText = gNurseryMakeAgainText;
                gDlgLineDone = 0;
                gNurseryMakeTalk = 1;
                gNurseryMakePhase = 0;
                gNurseryBoosts[1] = 0;
                gNurseryBoostCursor = 1;
                gNurseryBoosts[0] = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            } else if (gNurseryMakePhase == 1 && gNurseryBoostCursor == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && gDlgTextDone != 0 && gNurseryMakePhase == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor == 1) {
                gNurseryBoostCursor = 3;
            } else if (gNurseryBoostCursor == 4) {
                gNurseryBoostCursor = 6;
            } else {
                gNurseryBoostCursor--;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && gDlgTextDone != 0 && gNurseryMakePhase == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor == 3) {
                gNurseryBoostCursor = 1;
            } else if (gNurseryBoostCursor == 6) {
                gNurseryBoostCursor = 4;
            } else {
                gNurseryBoostCursor++;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor < 4) {
                gNurseryBoostCursor += 3;
            } else {
                gNurseryBoostCursor -= 3;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
        }
    }
}
#else
void Nursery_MakeDragon(void) {
    NurseryTypeNames t = gNurseryTypeNames;
    /* Nine values are written, but the retail array has eight. v[8] is in
     * the stack slot where this function saves $s0. */
    float v[STAT_SLOTS];
    s16 i;
    /* The length of the name, and later the glyph counter of the help
     * text. One variable for both gives the retail registers. */
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && gFade.unk6 == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        Snd_StopSe(5);
        gBiobankLastCell = 0;
        if ((gSave[0].unkC44 >> 12) & 1) {
            gDlgText = gNurseryMakeText;
        } else {
            gDlgText = gNurseryMakeFirstText;
        }
        gDlgLineDone = 0;
        gNurseryMakePhase = 0;
        gNurseryMakeTalk = 1;
        gChoiceFrames = 0;
        gSave[0].unk320[17].kind = 1;
        for (i = 0; i < 2; i++) {
            gSave[0].unk320[17].age[i] = 0;
            gSave[0].unk320[17].stage[i] = 0;
            gSave[0].unk320[17].rank[i] = i * 2 + 3;
        }
        gSave[0].unk320[17].awake = 0;
        for (i = 0; i < 5; i++) {
            gSave[0].unk320[17].unk2C[i] = 0;
        }
        gShopSlideStep = 0;
        gNurseryBoostPage = 0;
    }
    if (gShopSlideStep < 16 && gFade.unk6 == 0 && gFade.unk0 == 0) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0 && gNurseryMakePhase == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        } else if (((gDlgTextDone != 0 || gDlgTextHasMore != 0) && gNurseryMakePhase == 0) ||
                   (gNurseryBoostPage == 0 && gNurseryMakePhase == 1) ||
                   (gDlgTextHasMore != 0 &&
                    ((gNurseryMakePhase == 2 && gNurseryBoosts[1] != 0) || gNurseryMakePhase == 3))) {
            Dlg_DrawNextIcon();
        }
    }
    Sprite_Init(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
    D_8010DB48.w = 8;
    D_8010DB48.h = 0x10;
    D_8010DB48.r = 0xFF;
    D_8010DB48.g = D_8010DB48.b = 0x30;
    /* When both boosts are set, the test reads gNurseryBoosts[2], the byte
     * after the array, before the bound test stops the loop. */
    for (i = 0; gNurseryBoosts[i] != 0; i++) {
        if (i >= 2) {
            break;
        }
        D_8010DB48.x = gNurseryBoostMarkX[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.y = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
        WIDE_ANCHOR(WIDE_CENTER);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    WIDE_ANCHOR(WIDE_LEFT);
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = gBreedNameSum / 3 * 2;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = gBreedNameSum / 3 + 1;
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = 1;
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = 2;
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].type = gBreedNameSum / 3;
        break;
    }
    /* REFACTOR(count): len is used again as the inner glyph counter. */
    len = 0;
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(gNameEntryText[i], i * 8 + 0xBA, 0x1C, 0x31);
        if (gNameEntryText[i] != 0) {
            len = i + 1;
        }
    }
    gPanelBox.attribute = 0x40000000;
    gPanelBox.x = -0x1A;
    gPanelBox.r = gPanelBox.g = gPanelBox.b = 0;
    gPanelBox.y = -0x60;
    gPanelBox.w = 0x28;
    gPanelBox.h = 0x18;
    GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
    gPanelBox.x = 0x16;
    gPanelBox.y = -0x60;
    gPanelBox.w = len * 8 + 8;
    gPanelBox.h = 0x18;
    GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
    WIDE_ANCHOR(WIDE_CENTER);
    Breed_DrawSpecies();
    if (gNurseryMakePhase == 1 && gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        WIDE_ANCHOR(WIDE_LEFT);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 18; len++) {
                Text_DrawGlyph(gNurseryBoostTexts[gNurseryBoostCursor][gNurseryBoostPage * 3 + i][len], len * 8 + 8,
                               i * 16 + 0xB0, 0);
            }
        }
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gFade.unk6 != 0) {
        return;
    }
    if (gFade.unk0 != 0) {
        gLabRoom = 0x80000001;
        gReceptionStep = 0x80000002;
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (ok != 0 && gNurseryMakePhase == 2) {
                if (gChoiceCursor == 0) {
                    if (((gSave[0].unkC44 >> 12) & 1) == 0) {
                        gDlgText = gNurseryMakeFirstEndText;
                    } else {
                        gDlgText = gNurseryMakeEndText;
                    }
                    gDlgLineDone = 0;
                    gNurseryMakePhase = 3;
                    gNurseryMakeTalk = 1;
                    for (i = 0; i < 9; i++) {
                        v[i] = gBreedPhraseStats[gBreedPhrase][i] +
                               gBreedSpeciesStats[gBreedSpecies & 7][i];
                        if (i == 0) {
                            v[0] = v[0] / 10;
                        }
                        if (i == gNurseryBoosts[0] - 1 || i == gNurseryBoosts[1] - 1) {
                            v[i] = v[i] * 1.2;
                        } else {
                            v[i] = v[i] * 1.1;
                        }
                    }
                    gSave[0].unk320[17].wisdom = (s8)v[3];
                    switch (gBreedPhrase) {
                    case 0x20:
                    case 0x23:
                    case 0x24:
                    case 0x25:
                    case 0x2A:
                    case 0x2B:
                        gSave[0].unk320[17].unk67 = 1;
                        gSave[0].unk320[17].unk68 = 0;
                        break;
                    default:
                        gSave[0].unk320[17].unk67 = 0;
                        gSave[0].unk320[17].unk68 = 0;
                        break;
                    }
                    gSave[0].unk320[17].unk36 = v[0];
                    gSave[0].unk320[17].unk3A = v[1];
                    gSave[0].unk320[17].unk42 = v[2];
                    gSave[0].unk320[17].unk3E = v[4];
                    gSave[0].unk320[17].unk46 = v[5];
                    for (i = 0; i < 6; i++) {
                        v[i] = v[i] - (s16)v[i];
                    }
                    gSave[0].unk320[17].unk38 = v[0] * 100;
                    gSave[0].unk320[17].unk3C = v[1] * 100;
                    gSave[0].unk320[17].unk44 = v[2] * 100;
                    gSave[0].unk320[17].unk40 = v[4] * 100;
                    gSave[0].unk320[17].unk48 = v[5] * 100;
                    gSave[0].unk320[17].attacks = v[6];
                    for (i = 0; i < 2; i++) {
                        gSave[0].unk320[17].stageDays[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = gBreedPhraseRates[gBreedPhrase][i];
                        if (gBreedSpeciesRates[gBreedSpecies & 7][i] != 0) {
                            v[i] = gBreedSpeciesRates[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        for (i = 0; i < 5; i++) {
                            v[i] = gBreedCategoryRates[gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + gBreedCategoryRates[gBreedNameCategory][i];
                        }
                    }
                    gSave[0].unk320[17].unk4A = v[0] / 100;
                    gSave[0].unk320[17].unk4E = v[1] / 100;
                    gSave[0].unk320[17].unk56 = v[2] / 100;
                    gSave[0].unk320[17].unk52 = v[3] / 100;
                    gSave[0].unk320[17].unk5A = v[4] / 100;
                    for (i = 0; i < 6; i++) {
                        if (v[i] >= 100) {
                            v[i] = v[i] - 100;
                        }
                    }
                    gSave[0].unk320[17].unk4C = v[0];
                    gSave[0].unk320[17].unk50 = v[1];
                    gSave[0].unk320[17].unk58 = v[2];
                    gSave[0].unk320[17].unk54 = v[3];
                    gSave[0].unk320[17].unk5C = v[4];
                    if (gNurseryBoosts[0] % 3 == 0) {
                        gSave[0].unk320[17].unk66 = gNurseryBoosts[0] / 3 - 1;
                    } else if (gNurseryBoosts[1] % 3 == 0) {
                        gSave[0].unk320[17].unk66 = gNurseryBoosts[1] / 3 - 1;
                    } else {
                        gSave[0].unk320[17].unk66 = 2;
                    }
                } else {
                    gDlgText = gNurseryMakeAgainText;
                    gDlgLineDone = 0;
                    gNurseryMakePhase = 0;
                    gNurseryMakeTalk = 1;
                    gNurseryBoosts[1] = 0;
                    gNurseryBoostCursor = 1;
                    gNurseryBoosts[0] = 0;
                    gChoiceFrames = 0;
                    gChoiceCursor = 0;
                    gNurseryBoostPage = 0;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                Dlg_ResetText();
            } else if (gNurseryMakePhase != 3 && (gSprites[7].x != 0 || gNurseryMakePhase != 0) &&
                       gNurseryMakePhase == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = gNurseryBoostCursor;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (gNurseryBoostCursor != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = gNurseryBoostCursor;
                        Snd_PlaySe(1);
                        gDlgText = gNurseryMakeConfirmText;
                        gDlgLineDone = 0;
                        gNurseryMakePhase = 2;
                        gNurseryMakeTalk = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && (gSprites[7].x != 0 || gNurseryMakePhase != 0) &&
            gNurseryMakePhase != 3) {
            if (ok != 0 && gNurseryMakePhase == 2) {
                Snd_PlaySe(4);
                gDlgText = gNurseryMakeAgainText;
                gDlgLineDone = 0;
                gNurseryMakeTalk = 1;
                gNurseryMakePhase = 0;
                gNurseryBoosts[1] = 0;
                gNurseryBoostCursor = 1;
                gNurseryBoosts[0] = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                gNurseryBoostPage = 0;
            } else if (gNurseryMakePhase == 1 && gNurseryBoostCursor == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0) {
            if (gSprites[7].x == 0 && gNurseryMakePhase == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gNurseryMakePhase = 1;
                gNurseryMakeTalk = 0;
                gNurseryBoostCursor = 1;
            } else if (gNurseryMakePhase == 1 && gNurseryBoostPage == 0) {
                Snd_PlaySe(3);
                gNurseryBoostPage = 1;
            } else if (gNurseryMakePhase == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && gDlgTextDone != 0 && gNurseryMakePhase == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor == 1) {
                gNurseryBoostCursor = 3;
            } else if (gNurseryBoostCursor == 4) {
                gNurseryBoostCursor = 6;
            } else {
                gNurseryBoostCursor--;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostPage = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && gDlgTextDone != 0 && gNurseryMakePhase == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor == 3) {
                gNurseryBoostCursor = 1;
            } else if (gNurseryBoostCursor == 6) {
                gNurseryBoostCursor = 4;
            } else {
                gNurseryBoostCursor++;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostPage = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (gDlgTextDone != 0 && gNurseryMakePhase == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostCursor = 1;
        } else if (gNurseryMakePhase == 1) {
            Snd_PlaySe(0);
            if (gNurseryBoostCursor < 4) {
                gNurseryBoostCursor += 3;
            } else {
                gNurseryBoostCursor -= 3;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gNurseryMakePhase = 1;
            gNurseryMakeTalk = 0;
            gNurseryBoostPage = 0;
        }
    }
}
#endif
