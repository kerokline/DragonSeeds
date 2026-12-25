#include "sm.h"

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

/* US 0x800CE924 */
void Breed_NameDragon(void) {
#ifdef VERSION_JP
    s16 n = 0;
    SpeciesOffsets off = gBreedSpeciesIdOffsets;
    NameLists tbl = D_8009FB58;
    Unk24 spr;
#else
    SpeciesOffsets off = gBreedSpeciesIdOffsets;
    NameLists tbl = D_8009FB58;
    Unk24 spr;
    s16 n = 0;
#endif
    s32 ok = 0;
    s16 i;
    s16 j;
    u8 r;

    if (gBreedStep < 0 && gFade.unk6 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80104050;
        gDlgLineDone = 0;
        D_8010D3CC = 0;
        NameEntry_Reset();
        D_8010D398 = 0;
        gBreedNameCategory = 0;
        gSave[0].unk320[17].unk1 = off.v[gBreedSpecies & 7] + (gBreedSpecies & 7);
        Sprite_Init(&D_8010D3A8, 0, 0x19, 0, 0xC8, 0x3A0, 0x1E2);
        D_8010D3A8.w = 0x70;
        D_8010D3A8.h = 0x20;
        D_8010D3A8.x = -0x14C;
        D_8010D3A8.y = 8;
        gChoiceFrames = 0;
        gShopSlideStep = 0;
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0) {
            if (D_8010D3CC == 3) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            } else {
                goto check;
            }
        } else if (gDlgTextHasMore != 0) {
        check:
#ifdef VERSION_JP
            if (D_8010D3CC == 2) {
#else
            if (D_8010D3CC == 2 || (gDlgTextHasMore != 0 && D_8010D3CC == 4)) {
#endif
                Dlg_DrawNextIcon();
            }
        }
    }
    if (D_8010D3CC == 0 || (D_8010D3CC == 2 && gNameEntryX != 0x240)) {
        gShopSlideStep = 0;
    } else if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (D_8010D3CC == 1) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlidePos(1, 1, gShopSlideStep, 0);
    } else if (D_8010D3CC == 2) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlidePos(0, 1, gShopSlideStep, 0);
    }
    Breed_DrawStats();
    if (D_8010D398 != 0) {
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
            GsSortSprite(&spr, &gOt2[gActiveBuffer], 0);
        }
    }
    if (gSprites[7].x == 0x100) {
        if (D_8010D398 == 0) {
            if (gNameEntryX == 0x240) {
                gLabSlideFrame = 0;
            }
        } else if (D_8010D3A8.x == -0x88 && gNameEntryX == 0x140) {
            gLabSlideFrame = 0;
        }
        if (gSprites[6].r == 0x80 && gLabSlideFrame < 16) {
            gLabSlideFrame++;
        }
        if (D_8010D3A8.x < -0x88) {
            D_8010D3A8.x = Shop_SlidePos(0, 0, gLabSlideFrame, -0x88);
        }
        gNameEntryX = Shop_SlidePos(D_8010D398, 1, gLabSlideFrame, 0x140);
    }
    GsSortSprite(&D_8010D3A8, &gOt3[gActiveBuffer], 0);
    if (gNameEntryX == 0x140) {
        r = NameEntry_Update(1, 0xA0, 0x18, D_8010D3A8.x + 0xAE, 0x88);
        D_8010D398 = r;
        if (r != 0) {
            D_80106378[NAME_LETTER_ROW][NAME_LETTER_COL] = 0;
            for (i = 0; i < CODE_LEN; i++) {
                gSave[0].unk320[17].unk4[i] = gNameEntryText[i];
                if (gNameEntryText[i] != 0) {
                    D_80106410[NAME_LETTER_ROW][NAME_LETTER_COL] = gNameEntryText[i];
                }
                if (D_80106378[NAME_LETTER_ROW][NAME_LETTER_COL] == 0) {
                    D_80106378[NAME_LETTER_ROW][NAME_LETTER_COL] = gNameEntryText[i];
                }
            }
        }
    } else {
        NameEntry_Update(0, gNameEntryX - 0xA0, 0x18, D_8010D3A8.x + 0xAE, 0x88);
        if (D_8010D398 != 0 && D_8010D3CC == 1) {
            gBreedNameCategory = 0;
            for (j = 0; j < 8; j++) {
                for (i = 0; tbl.v[j][i][0] != 0; i++) {
                    if (gNameEntryText[0] != tbl.v[j][i][0]) {
                        continue;
                    }
                    for (n = 1; n < CODE_LEN; n++) {
                        if (gNameEntryText[n] != tbl.v[j][i][n]) {
                            goto next;
                        }
                    }
                    switch (j) {
                    case 0:
                        gDlgText = D_80106540[Rng_Range(7)];
                        break;
                    case 1:
                        gDlgText = D_8010655C[Rng_Range(5)];
                        break;
                    case 2:
                        gDlgText = D_80106570[Rng_Range(5)];
                        break;
                    case 3:
                        if (i < 9) {
                            gDlgText = D_80106584[Rng_Range(3)];
                        } else {
                            gDlgText = D_80106584[3];
                        }
                        break;
                    case 4:
                        gDlgText = D_80106594[Rng_Range(5)];
                        break;
                    case 5:
                        if (i < 10) {
                            gDlgText = D_801065A8[Rng_Range(2)];
                        } else {
                            gDlgText = D_801065A8[Rng_Range(5) + 2];
                        }
                        break;
                    case 6:
                        gDlgText = D_801065C4[Rng_Range(5)];
                        break;
                    case 7:
                        gDlgText = D_801065D8[Rng_Range(6)];
                        break;
                    }
                    D_8010D3CC = 2;
                    gBreedNameCategory = j + 1;
                    goto found;
                next:;
                }
            }
        found:
            if (D_8010D3CC == 1) {
                gDlgText = D_801065F0[Rng_Range(5)];
            }
            gDlgLineDone = 0;
            D_8010D3CC = 2;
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
            if (D_8010D3CC == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (ok && D_8010D3CC == 3) {
                if (gChoiceCursor == 0) {
                    gDlgText = D_8010669C;
                    gDlgLineDone = 0;
                    D_8010D3CC = 4;
                    for (i = 0; i < 6; i++) {
                        gSave[0].unk320[17].unk4[i] = gNameEntryText[i];
                        n += gNameEntryText[i];
                    }
                    gBreedNameSum = n % 6;
                } else {
                    NameEntry_Reset();
                    D_8010D398 = 0;
                    gShopSlideStep = 0;
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                    D_8010D3CC = 1;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                Dlg_ResetText();
            } else if (D_8010D3CC == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D3CC == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (ok && D_8010D3CC == 3) {
                NameEntry_Reset();
                D_8010D398 = 0;
                Snd_PlaySe(4);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
                gShopSlideStep = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            } else if (D_8010D3CC == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3CC != 0 &&
            D_8010D3CC != 2 && ok && D_8010D3CC == 3) {
            if (gChoiceCursor == 0) {
                gDlgText = D_8010669C;
                gDlgLineDone = 0;
                D_8010D3CC = 4;
                for (i = 0; i < 6; i++) {
                    gSave[0].unk320[17].unk4[i] = gNameEntryText[i];
                    n += gNameEntryText[i];
                }
                gBreedNameSum = n % 6;
            } else {
                NameEntry_Reset();
                D_8010D398 = 0;
                gShopSlideStep = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            }
            Snd_PlaySe(1);
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x10) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D3CC != 0 &&
            D_8010D3CC != 2 && ok && D_8010D3CC == 3) {
            NameEntry_Reset();
            D_8010D398 = 0;
            Snd_PlaySe(4);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D3CC = 1;
            gShopSlideStep = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
        }
    } else if (gPadPressed & 0x80) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D3CC == 0) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (D_8010D3CC == 4) {
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (ok && gDlgTextDone != 0 && D_8010D3CC == 3) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
