#include "sm.h"
#include "rules.h"
#include "smooth.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

void NameEntry_Reset(void);
u8 NameEntry_Update(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawStats(void);
void Breed_DrawTanks(s32 arg0);
void Dlg_DrawNextIcon(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 Shop_SlidePos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* JP compares 6 numbers where US compares 10. */
#ifdef VERSION_JP
#define CODE_LEN 6
#else
#define CODE_LEN 10
#endif

/* The name that the check of the eight lists compares. With the rule "shared-names", it is the row of
 * the lists that has the effect of the typed name. The typed name itself does not change. */
#ifdef PSX
#define CHECKED_NAME gNameEntryText
#else
#include "shared_names_find.h"
#define CHECKED_NAME checked

static const GlyphS *CheckedName(const NameLists *tbl) {
    const GlyphS *lists[SHARED_LISTS];
    s32 i;

    for (i = 0; i < SHARED_LISTS; i++) {
        lists[i] = tbl->v[i][0];
    }
    return SharedNames_Find(gNameEntryText, lists, BREED_NAME_LEN, CODE_LEN);
}
#endif

/* US 0x800CE924 */
void Breed_NameDragon(void) {
#ifdef VERSION_JP
    s16 n = 0;
    SpeciesOffsets off = gBreedSpeciesIdOffsets;
    NameLists tbl = gBreedNameLists;
    Unk24 spr;
#else
    SpeciesOffsets off = gBreedSpeciesIdOffsets;
    NameLists tbl = gBreedNameLists;
    Unk24 spr;
    s16 n = 0;
#endif
    s32 ok = 0;
    s16 i;
    s16 j;
    u8 r;

    if (gBreedStep < 0 && gFade.unk6 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = gBreedNameAskText;
        gDlgLineDone = 0;
        gBreedNamePhase = 0;
        NameEntry_Reset();
        gBreedNameDone = 0;
        gBreedNameCategory = 0;
        gSave[0].unk320[17].species = off.v[gBreedSpecies & 7] + (gBreedSpecies & 7);
        Sprite_Init(&gBreedNamePanel, 0, 0x19, 0, 0xC8, 0x3A0, 0x1E2);
        gBreedNamePanel.w = 0x70;
        gBreedNamePanel.h = 0x20;
        gBreedNamePanel.x = -0x14C;
        gBreedNamePanel.y = 8;
        gChoiceFrames = 0;
        gShopSlideStep = 0;
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0) {
            if (gBreedNamePhase == 3) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            } else {
                goto check;
            }
        } else if (gDlgTextHasMore != 0) {
        check:
#ifdef VERSION_JP
            if (gBreedNamePhase == 2) {
#else
            if (gBreedNamePhase == 2 || (gDlgTextHasMore != 0 && gBreedNamePhase == 4)) {
#endif
                Dlg_DrawNextIcon();
            }
        }
    }
    if (gBreedNamePhase == 0 || (gBreedNamePhase == 2 && gNameEntryX != 0x240)) {
        gShopSlideStep = 0;
    } else if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gBreedNamePhase == 1) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlidePos(1, 1, gShopSlideStep, 0);
    } else if (gBreedNamePhase == 2) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlidePos(0, 1, gShopSlideStep, 0);
    }
    Breed_DrawStats();
    if (gBreedNameDone != 0) {
#ifdef VERSION_JP
        for (i = 0; i < 5; i++) {
            Sprite_Init(&spr, 0, 0x1C, 0xE0, 0x80, 0x380, 0x1E4);
            spr.h = 0x10;
            spr.w = 0x10;
            spr.x = i * 14 - 0x6C;
#else
        for (i = 0; i < 10; i++) {
            Sprite_Init(&spr, 0, 0x1C, 0xE0, 0x80, 0x380, 0x1E4);
            spr.w = 7;
            spr.h = 0x10;
            spr.x = i * 8 - 0x7B;
#endif
            spr.y = 0x12;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&spr, &gOt2[gActiveBuffer], 0);
            WIDE_ANCHOR(WIDE_CENTER);
        }
    }
    if (gSprites[7].x == 0x100) {
        if (gBreedNameDone == 0) {
            if (gNameEntryX == 0x240) {
                gLabSlideFrame = 0;
            }
        } else if (gBreedNamePanel.x == -0x88 && gNameEntryX == 0x140) {
            gLabSlideFrame = 0;
        }
        if (gSprites[6].r == 0x80 && gLabSlideFrame < 16) {
            gLabSlideFrame++;
        }
        if (gBreedNamePanel.x < -0x88) {
            gBreedNamePanel.x = Shop_SlidePos(0, 0, gLabSlideFrame, -0x88);
        }
        gNameEntryX = Shop_SlidePos(gBreedNameDone, 1, gLabSlideFrame, 0x140);
    }
    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_SLIDE(11, gBreedNamePanel.x, 0);
    GsSortSprite(&gBreedNamePanel, &gOt3[gActiveBuffer], 0);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
    if (gNameEntryX == 0x140) {
        r = NameEntry_Update(1, 0xA0, 0x18, gBreedNamePanel.x + 0xAE, 0x88);
        gBreedNameDone = r;
        if (r != 0) {
            gBreedNameFirstLetterText[NAME_LETTER_ROW][NAME_LETTER_COL] = 0;
            for (i = 0; i < CODE_LEN; i++) {
                gSave[0].unk320[17].name[i] = gNameEntryText[i];
                if (gNameEntryText[i] != 0) {
                    gBreedNameLastLetterText[NAME_LETTER_ROW][NAME_LETTER_COL] = gNameEntryText[i];
                }
                if (gBreedNameFirstLetterText[NAME_LETTER_ROW][NAME_LETTER_COL] == 0) {
                    gBreedNameFirstLetterText[NAME_LETTER_ROW][NAME_LETTER_COL] = gNameEntryText[i];
                }
            }
        }
    } else {
        NameEntry_Update(0, gNameEntryX - 0xA0, 0x18, gBreedNamePanel.x + 0xAE, 0x88);
        if (gBreedNameDone != 0 && gBreedNamePhase == 1) {
#ifndef PSX
            const GlyphS *checked = RULE(RULE_SHARED_NAMES, CheckedName(&tbl), gNameEntryText);
#endif
            gBreedNameCategory = 0;
            for (j = 0; j < 8; j++) {
                for (i = 0; tbl.v[j][i][0] != 0; i++) {
                    if (CHECKED_NAME[0] != tbl.v[j][i][0]) {
                        continue;
                    }
                    for (n = 1; n < CODE_LEN; n++) {
                        if (CHECKED_NAME[n] != tbl.v[j][i][n]) {
                            goto next;
                        }
                    }
                    switch (j) {
                    case 0:
                        gDlgText = gBreedNameComments1[Rng_Range(7)];
                        break;
                    case 1:
                        gDlgText = gBreedNameComments2[Rng_Range(5)];
                        break;
                    case 2:
                        gDlgText = gBreedNameComments3[Rng_Range(5)];
                        break;
                    case 3:
                        if (i < 9) {
                            gDlgText = gBreedNameComments4[Rng_Range(3)];
                        } else {
                            gDlgText = gBreedNameComments4[3];
                        }
                        break;
                    case 4:
                        gDlgText = gBreedNameComments5[Rng_Range(5)];
                        break;
                    case 5:
                        if (i < 10) {
                            gDlgText = gBreedNameComments6[Rng_Range(2)];
                        } else {
                            gDlgText = gBreedNameComments6[Rng_Range(5) + 2];
                        }
                        break;
                    case 6:
                        gDlgText = gBreedNameComments7[Rng_Range(5)];
                        break;
                    case 7:
                        gDlgText = gBreedNameComments8[Rng_Range(6)];
                        break;
                    }
                    gBreedNamePhase = 2;
                    gBreedNameCategory = j + 1;
                    goto found;
                next:;
                }
            }
        found:
            if (gBreedNamePhase == 1) {
                gDlgText = gBreedNameOtherComments[Rng_Range(5)];
            }
            gDlgLineDone = 0;
            gBreedNamePhase = 2;
            if (gNameEntryX == 0x240 && gSprites[7].x == 0xC4) {
                gShopSlideStep = 0;
            }
        }
    }
    Breed_DrawTanks(0);
    if (gFade.unk6 != 0) {
        return;
    }
    if (gFade.unk0 != 0) {
        gLabRoom = 0x80000004;
        gNurseryStep = 0x80000004;
        return;
    }
#ifdef VERSION_JP
    /* JP has no close-button branch. OK and back both take the steps that
     * US gives to the close button. */
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gBreedNamePhase == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBreedNamePhase = 1;
            } else if (gBreedNamePhase == 2) {
                Snd_PlaySe(3);
                gDlgText = gBreedNameConfirmText;
                gDlgLineDone = 0;
                gBreedNamePhase = 3;
            } else if (ok && gBreedNamePhase == 3) {
                if (gChoiceCursor == 0) {
                    gDlgText = gBreedNameSentText;
                    gDlgLineDone = 0;
                    gBreedNamePhase = 4;
                    for (i = 0; i < 6; i++) {
                        gSave[0].unk320[17].name[i] = gNameEntryText[i];
                        n += gNameEntryText[i];
                    }
                    gBreedNameSum = n % 6;
                } else {
                    NameEntry_Reset();
                    gBreedNameDone = 0;
                    gShopSlideStep = 0;
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                    gBreedNamePhase = 1;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                Dlg_ResetText();
            } else if (gBreedNamePhase == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gBreedNamePhase == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBreedNamePhase = 1;
            } else if (gBreedNamePhase == 2) {
                Snd_PlaySe(3);
                gDlgText = gBreedNameConfirmText;
                gDlgLineDone = 0;
                gBreedNamePhase = 3;
            } else if (ok && gBreedNamePhase == 3) {
                NameEntry_Reset();
                gBreedNameDone = 0;
                Snd_PlaySe(4);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBreedNamePhase = 1;
                gShopSlideStep = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            } else if (gBreedNamePhase == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBreedNamePhase != 0 &&
            gBreedNamePhase != 2 && ok && gBreedNamePhase == 3) {
            if (gChoiceCursor == 0) {
                gDlgText = gBreedNameSentText;
                gDlgLineDone = 0;
                gBreedNamePhase = 4;
                for (i = 0; i < 6; i++) {
                    gSave[0].unk320[17].name[i] = gNameEntryText[i];
                    n += gNameEntryText[i];
                }
                gBreedNameSum = n % 6;
            } else {
                NameEntry_Reset();
                gBreedNameDone = 0;
                gShopSlideStep = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBreedNamePhase = 1;
            }
            Snd_PlaySe(1);
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x10) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gBreedNamePhase != 0 &&
            gBreedNamePhase != 2 && ok && gBreedNamePhase == 3) {
            NameEntry_Reset();
            gBreedNameDone = 0;
            Snd_PlaySe(4);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gBreedNamePhase = 1;
            gShopSlideStep = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
        }
    } else if (gPadPressed & 0x80) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gBreedNamePhase == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBreedNamePhase = 1;
            } else if (gBreedNamePhase == 2) {
                Snd_PlaySe(3);
                gDlgText = gBreedNameConfirmText;
                gDlgLineDone = 0;
                gBreedNamePhase = 3;
            } else if (gBreedNamePhase == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (ok && gDlgTextDone != 0 && gBreedNamePhase == 3) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
