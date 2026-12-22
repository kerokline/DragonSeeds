#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers. The region map gives their US exe
 * addresses.
 */

/* Functions in the US exe that are not named yet. */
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
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

/* The TYPE labels: four glyphs each for Fire, Aqua and Storm. On JP each
 * label is one glyph. */
typedef struct {
#ifdef VERSION_JP
    s16 v[3];
#else
    s16 v[3][4];
#endif
} TypeNames;

extern const u8 D_8009E134[];
extern const u8 gBreedPhraseStats[][9];
extern const s8 gBreedSpeciesStats[][9];
extern const u8 D_8009ED48[][5];
extern u8 gDlgEmptyLine[];
extern const TypeNames D_8009FBA8;
extern const u8 D_8009FBC0[][5];
extern const s8 D_8009FBE8[][5];
extern u8 gShopSlideStep;
extern u8 gShopMenuOpen;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern u8 D_80100BDE;
extern s32 gBreedSpecies;
extern u8 gBreedNameSum;
extern s16 gBreedPhrase;
extern u8 gBreedNameCategory;
extern u8 gDlgLineDone;
extern u8 D_801067A8[];
#ifdef VERSION_JP
extern s16 (*D_80107134[])[13];
#else
extern s16 (*D_80107134[])[19];
#endif
extern u8 D_80107150[];
extern u8 D_801072CC[];
extern u8 D_80107364[];
extern u8 D_80107DA4[];
extern u8 D_80107EB0[];
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern s16 gNameEntryText[];
extern s16 D_8010D412;
extern s16 D_8010D414;
extern u8 D_8010D416;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern u8 gNurseryBoosts[2];
extern s32 gNurseryStep;
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010DB48;
extern void *gDlgText;

/* US 0x800D1F18 */
#ifdef VERSION_JP
/* JP has a one-glyph TYPE label, six-glyph names, one page of help text
 * and no CLOSE button here. OK and BACK also open the help and leave. */
void Nursery_MakeDragon(void) {
    TypeNames t = D_8009FBA8;
    /* Nine values are written, but the array has eight. v[8] is in the
     * stack slot where this function saves $s0. */
    float v[8];
    s16 i;
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && gFade.unk6 == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            /* REFACTOR(count): ok is 0 here. Retail passes the register of ok, not $zero. */
            Fade_Start(0x10000, 0x30, 0x60000000, ok);
        }
        Snd_StopSe(5);
        gBiobankLastCell = 0;
        if ((gSave[0].unkC44 >> 12) & 1) {
            gDlgText = D_80107DA4;
        } else {
            gDlgText = D_801067A8;
        }
        gDlgLineDone = 0;
        D_8010D414 = 0;
        D_8010D412 = 1;
        gChoiceFrames = 0;
        gSave[0].unk320[17].unk0 = 1;
        for (i = 0; i < 2; i++) {
            gSave[0].unk320[17].unk24[i] = 0;
            gSave[0].unk320[17].unk28[i] = 0;
            gSave[0].unk320[17].unk2A[i] = i * 2 + 3;
        }
        gSave[0].unk320[17].unk3 = 0;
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
        if (gDlgTextDone != 0 && D_8010D414 == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        } else if (((gDlgTextDone != 0 || gDlgTextHasMore != 0) && D_8010D414 == 0) ||
                   (gDlgTextHasMore != 0 && D_8010D414 == 3)) {
            Dlg_DrawNextIcon();
        }
    }
    func_800D6FCC(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
    D_8010DB48.w = 8;
    D_8010DB48.h = 0x10;
    D_8010DB48.r = 0xFF;
    D_8010DB48.g = D_8010DB48.b = 0x30;
    for (i = 0; gNurseryBoosts[i] != 0; i++) {
        if (i >= 2) {
            break;
        }
        D_8010DB48.x = D_8009E134[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.y = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        GsSortSprite(&D_8010DB48, &gOt3[D_800972FC], 0);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    /* In cases 4 and 5 retail has the glyphs of t.v[1] and t.v[2] (0x457
     * and 0x492) as numbers. A local const array could give that, but its
     * rodata would not be at D_8009FBA8: two other tables are between it
     * and the jump tables. */
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        Text_DrawGlyph(t.v[gBreedNameSum / 2], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3 * 2;
        break;
    case 3:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3 + 1;
        break;
    case 4:
        Text_DrawGlyph(0x457, 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = 1;
        break;
    case 5:
        Text_DrawGlyph(0x492, 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = 2;
        break;
    case 6:
        Text_DrawGlyph(t.v[gBreedNameSum / 3], 0x8A, 0x1C, 0x31);
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3;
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
    D_8010DAE0.unk0 = 0x40000000;
    D_8010DAE0.unk4 = -0x1A;
    D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = 0x28;
    D_8010DAE0.unkA = 0x18;
    GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
    D_8010DAE0.unk4 = 0x16;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = len * 16 + 8;
    D_8010DAE0.unkA = 0x18;
    GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
    Breed_DrawSpecies();
    if (D_8010D414 == 1 && gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 12; len++) {
                Text_DrawGlyph(D_80107134[D_80100BDE][i][len], len * 12 + 8, i * 16 + 0xB0, 0);
            }
        }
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
            if (ok != 0 && D_8010D414 == 2) {
                if (gChoiceCursor == 0) {
                    if (((gSave[0].unkC44 >> 12) & 1) == 0) {
                        gDlgText = D_80107364;
                    } else {
                        gDlgText = D_80107EB0;
                    }
                    gDlgLineDone = 0;
                    D_8010D414 = 3;
                    D_8010D412 = 1;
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
                    gSave[0].unk320[17].unk5F = (s8)v[3];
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
                    gSave[0].unk320[17].unk60 = v[6];
                    for (i = 0; i < 2; i++) {
                        gSave[0].unk320[17].unk69[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = D_8009ED48[gBreedPhrase][i];
                        if (D_8009FBC0[gBreedSpecies & 7][i] != 0) {
                            v[i] = D_8009FBC0[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        /* REFACTOR(volatile): with a plain read, the JP
                         * compiler keeps the %hi of gBreedNameCategory from
                         * the test in a saved register. Retail loads it again
                         * in each pass. */
                        for (i = 0; i < 5; i++) {
                            v[i] = D_8009FBE8[*(volatile u8 *)&gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + D_8009FBE8[gBreedNameCategory][i];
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
                    gDlgText = D_80107150;
                    gDlgLineDone = 0;
                    D_8010D414 = 0;
                    D_8010D412 = 1;
                    gNurseryBoosts[1] = 0;
                    D_80100BDE = 1;
                    gNurseryBoosts[0] = 0;
                    gChoiceCursor = 0;
                    gChoiceFrames = 0;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                Dlg_ResetText();
            } else if (D_8010D414 == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            } else if (gSprites[7].x == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = D_80100BDE;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (D_80100BDE != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = D_80100BDE;
                        Snd_PlaySe(1);
                        gDlgText = D_801072CC;
                        gDlgLineDone = 0;
                        D_8010D414 = 2;
                        D_8010D412 = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gSprites[7].x == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            } else if (ok != 0 && D_8010D414 == 2) {
                Snd_PlaySe(4);
                gDlgText = D_80107150;
                gDlgLineDone = 0;
                D_8010D412 = 1;
                D_8010D414 = 0;
                gNurseryBoosts[1] = 0;
                D_80100BDE = 1;
                gNurseryBoosts[0] = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
            } else if (D_8010D414 == 1 && D_80100BDE == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && gDlgTextDone != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 1) {
                D_80100BDE = 3;
            } else if (D_80100BDE == 4) {
                D_80100BDE = 6;
            } else {
                D_80100BDE--;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && gDlgTextDone != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 3) {
                D_80100BDE = 1;
            } else if (D_80100BDE == 6) {
                D_80100BDE = 4;
            } else {
                D_80100BDE++;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE < 4) {
                D_80100BDE += 3;
            } else {
                D_80100BDE -= 3;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    }
}
#else
void Nursery_MakeDragon(void) {
    TypeNames t = D_8009FBA8;
    /* Nine values are written, but the array has eight. v[8] is in the
     * stack slot where this function saves $s0. */
    float v[8];
    s16 i;
    /* The length of the name, and later the glyph counter of the help
     * text. One variable for both gives the retail registers. */
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && gFade.unk6 == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            /* REFACTOR(count): ok is 0 here. Retail passes the register of ok, not $zero. */
            Fade_Start(0x10000, 0x30, 0x60000000, ok);
        }
        Snd_StopSe(5);
        gBiobankLastCell = 0;
        if ((gSave[0].unkC44 >> 12) & 1) {
            gDlgText = D_80107DA4;
        } else {
            gDlgText = D_801067A8;
        }
        gDlgLineDone = 0;
        D_8010D414 = 0;
        D_8010D412 = 1;
        gChoiceFrames = 0;
        gSave[0].unk320[17].unk0 = 1;
        for (i = 0; i < 2; i++) {
            gSave[0].unk320[17].unk24[i] = 0;
            gSave[0].unk320[17].unk28[i] = 0;
            gSave[0].unk320[17].unk2A[i] = i * 2 + 3;
        }
        gSave[0].unk320[17].unk3 = 0;
        for (i = 0; i < 5; i++) {
            gSave[0].unk320[17].unk2C[i] = 0;
        }
        gShopSlideStep = 0;
        D_8010D416 = 0;
    }
    if (gShopSlideStep < 16 && gFade.unk6 == 0 && gFade.unk0 == 0) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0 && D_8010D414 == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        } else if (((gDlgTextDone != 0 || gDlgTextHasMore != 0) && D_8010D414 == 0) ||
                   (D_8010D416 == 0 && D_8010D414 == 1) ||
                   (gDlgTextHasMore != 0 &&
                    ((D_8010D414 == 2 && gNurseryBoosts[1] != 0) || D_8010D414 == 3))) {
            Dlg_DrawNextIcon();
        }
    }
    func_800D6FCC(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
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
        D_8010DB48.x = D_8009E134[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.y = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        GsSortSprite(&D_8010DB48, &gOt3[D_800972FC], 0);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3 * 2;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3 + 1;
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = 1;
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = 2;
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        gSave[0].unk320[17].unk2 = gBreedNameSum / 3;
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
    D_8010DAE0.unk0 = 0x40000000;
    D_8010DAE0.unk4 = -0x1A;
    D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = 0x28;
    D_8010DAE0.unkA = 0x18;
    GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
    D_8010DAE0.unk4 = 0x16;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = len * 8 + 8;
    D_8010DAE0.unkA = 0x18;
    GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 0);
    Breed_DrawSpecies();
    if (D_8010D414 == 1 && gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 18; len++) {
                Text_DrawGlyph(D_80107134[D_80100BDE][D_8010D416 * 3 + i][len], len * 8 + 8,
                               i * 16 + 0xB0, 0);
            }
        }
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
            if (ok != 0 && D_8010D414 == 2) {
                if (gChoiceCursor == 0) {
                    if (((gSave[0].unkC44 >> 12) & 1) == 0) {
                        gDlgText = D_80107364;
                    } else {
                        gDlgText = D_80107EB0;
                    }
                    gDlgLineDone = 0;
                    D_8010D414 = 3;
                    D_8010D412 = 1;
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
                    gSave[0].unk320[17].unk5F = (s8)v[3];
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
                    gSave[0].unk320[17].unk60 = v[6];
                    for (i = 0; i < 2; i++) {
                        gSave[0].unk320[17].unk69[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = D_8009ED48[gBreedPhrase][i];
                        if (D_8009FBC0[gBreedSpecies & 7][i] != 0) {
                            v[i] = D_8009FBC0[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        for (i = 0; i < 5; i++) {
                            v[i] = D_8009FBE8[gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + D_8009FBE8[gBreedNameCategory][i];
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
                    gDlgText = D_80107150;
                    gDlgLineDone = 0;
                    D_8010D414 = 0;
                    D_8010D412 = 1;
                    gNurseryBoosts[1] = 0;
                    D_80100BDE = 1;
                    gNurseryBoosts[0] = 0;
                    gChoiceFrames = 0;
                    gChoiceCursor = 0;
                    D_8010D416 = 0;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
                Dlg_ResetText();
            } else if (D_8010D414 != 3 && (gSprites[7].x != 0 || D_8010D414 != 0) &&
                       D_8010D414 == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = D_80100BDE;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (D_80100BDE != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = D_80100BDE;
                        Snd_PlaySe(1);
                        gDlgText = D_801072CC;
                        gDlgLineDone = 0;
                        D_8010D414 = 2;
                        D_8010D412 = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && (gSprites[7].x != 0 || D_8010D414 != 0) &&
            D_8010D414 != 3) {
            if (ok != 0 && D_8010D414 == 2) {
                Snd_PlaySe(4);
                gDlgText = D_80107150;
                gDlgLineDone = 0;
                D_8010D412 = 1;
                D_8010D414 = 0;
                gNurseryBoosts[1] = 0;
                D_80100BDE = 1;
                gNurseryBoosts[0] = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                D_8010D416 = 0;
            } else if (D_8010D414 == 1 && D_80100BDE == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0) {
            if (gSprites[7].x == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 1 && D_8010D416 == 0) {
                Snd_PlaySe(3);
                D_8010D416 = 1;
            } else if (D_8010D414 == 3) {
                gSave[0].unkC44 |= 0x1000;
                Fade_Start(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && gDlgTextDone != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 1) {
                D_80100BDE = 3;
            } else if (D_80100BDE == 4) {
                D_80100BDE = 6;
            } else {
                D_80100BDE--;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && gDlgTextDone != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        } else if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 3) {
                D_80100BDE = 1;
            } else if (D_80100BDE == 6) {
                D_80100BDE = 4;
            } else {
                D_80100BDE++;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (gDlgTextDone != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE < 4) {
                D_80100BDE += 3;
            } else {
                D_80100BDE -= 3;
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    }
}
#endif
