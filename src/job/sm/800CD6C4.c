#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);

u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawSpecies(void);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);
void Dlg_ResetText(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);

/* JP words have up to 5 glyphs. JP has no pause test. */
#ifdef VERSION_JP
#define BP_WORD_1 5
#define BP_WORD_2 5
#define BP_UNPAUSED 1
#else
#define BP_WORD_1 12
#define BP_WORD_2 10
#define BP_UNPAUSED (gPadPaused == 0)
#endif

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

extern s32 gPadPaused;
extern s16 gFade[];
extern s16 D_8008A756;
extern u8 gOt3[][20];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 gSprites[];
extern s16 D_800972FC;
extern s16 gBreedWordsFirst[][BP_WORD_1];
extern s16 gBreedWordLink[];
extern s16 gBreedWordsSecond[][BP_WORD_2];
extern u8 gShopMenuOpen;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern u8 gBreedPhraseCursor;
extern s32 gBreedSpecies;
extern s16 gBreedPhrase;
extern s16 D_80100BE8;
extern u8 gDlgLineDone;
extern u8 D_80103484[];
extern u8 D_80103600[];
extern u16 D_8010ADF4[];
extern u16 D_8010ADFC[];
extern s16 D_8010AE08[];
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern s32 gBreedStep;
extern UnkDAE0 D_8010DAE0;
extern void *gDlgText;
extern Unk24 D_8010DB20;
extern s32 gShopFrameCount;
#ifdef VERSION_JP
extern s16 D_8009C924_jp[]; /* 0x16D phrases that JP refuses */
extern s16 D_800F9EE0_jp[][13];
extern u8 D_800F6094_jp[];
extern u8 D_800F9F62_jp; /* 0: the phrase is in that list */
#endif

/* US 0x800CD6C4, JP 0x800CAE80 */
void Breed_PhraseSelect(void) {
    s16 i = 0;
    s32 ok = 0;
    s16 x;
    s16 k;
    u8 t;
#ifdef VERSION_JP
    Unk24 spr;
    s32 v;
#endif

    if (gBreedStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80103484;
        gDlgLineDone = 0;
        gBreedPhraseCursor = 0;
        D_80100BE8 = 0;
#ifdef VERSION_JP
        D_800F9F62_jp = 1;
#endif
        gChoiceCursor = 0;
        gChoiceFrames = 0;
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (gDlgLineDone != 0 && gDlgTextDone != 0) {
        if (gShopFrameCount & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 40 - 0x38;
#ifdef VERSION_JP
                D_8010DB20.unk4 = gBreedPhraseCursor * 64 - 0x74;
#else
                D_8010DB20.unk4 = gBreedPhraseCursor * 60 - 0x70;
#endif
                if (!((D_80100BE8 >> 9) & 1)) {
                    func_80035610(&D_8010DB20, gOt3[D_800972FC], 1);
                }
            }
        }
#ifndef VERSION_JP
        if (gShopMenuOpen != 0 && !((D_80100BE8 >> 9) & 1)) {
            Shop_DrawButtonHelp(3);
        }
#endif
    }
#ifdef VERSION_JP
    if (!((D_80100BE8 >> 9) & 1)) {
        Text_SetGlyphStyle(0, 0xFF, 0xD7, 0, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 2; i++) {
            for (x = 0; x < 12; x++) {
                Text_DrawGlyph(D_800F9EE0_jp[i][x], x * 12 + 8, i * 16 + 0x88, 0);
            }
        }
        func_800D6FCC(&spr, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
        spr.unkA = spr.unk8 = 0x10;
        spr.unk4 = -0x68;
        spr.unk6 = 0x20;
        func_80035610(&spr, gOt3[D_800972FC], 1);
    }
#endif
    x = 0;
    k = (gBreedPhrase >> 8) & 0xF;
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; gBreedWordsFirst[k][i] != 0; i++) {
#ifdef VERSION_JP
        if (k == 15) {
            Text_DrawGlyph(gBreedWordsFirst[k][i], x + 0x10, 0x50, 0);
            x += 0x10;
        } else if (k == 0 || k == 4 || k == 6 || k == 9 || k == 10 || k == 11 || k == 12) {
            Text_DrawGlyph(gBreedWordsFirst[k][i], 0x28, 0x50, 0);
        } else {
            Text_DrawGlyph(gBreedWordsFirst[k][i], x + 0x18, 0x50, 0);
            x += 0x20;
        }
#else
        Text_DrawGlyph(gBreedWordsFirst[k][i], x + 8, 0x50, 0);
        x += 8;
#endif
    }
#ifdef VERSION_JP
    k = (gBreedPhrase >> 4) & 0xF;
#endif
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    Text_DrawGlyph(gBreedWordLink[k], 0x68, 0x50, 0);
#else
    for (i = 0; i < 2; i++) {
        Text_DrawGlyph(gBreedWordLink[i], i * 8 + 0x6C, 0x50, 0);
    }
#endif
    x = 0;
    k = gBreedPhrase & 0xF;
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; gBreedWordsSecond[k][i] != 0; i++) {
#ifdef VERSION_JP
        if (k == 8 || k == 9) {
            Text_DrawGlyph(gBreedWordsSecond[k][i], 0xA8, 0x50, 0);
        } else if (k == 0 || k == 2 || k == 3 || k == 5 || k == 7 || k == 10 || k == 12) {
            Text_DrawGlyph(gBreedWordsSecond[k][i], x + 0x98, 0x50, 0);
            x += 0x20;
        } else {
            Text_DrawGlyph(gBreedWordsSecond[k][i], x + 0x94, 0x50, 0);
            x += 0x14;
        }
#else
        Text_DrawGlyph(gBreedWordsSecond[k][i], x + 0x88, 0x50, 0);
        x += 8;
#endif
    }
    D_8010DAE0.unk0 = 0x40000000;
    for (i = 0; i < 3; i++) {
        if (gBreedPhraseCursor == i) {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = D_80100BE8;
        } else {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
        }
#ifdef VERSION_JP
        v = i * 64;
        D_8010DAE0.unk4 = (s16)(i % 2) * 16 + v - 0x90;
        D_8010DAE0.unk6 = -0x28;
        D_8010DAE0.unk8 = 0x40 - (s16)(i % 2) * 32;
        D_8010DAE0.unkA = 0x10;
#else
        switch (i) {
        case 0:
            D_8010DAE0.unk4 = -0x98;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x58;
            D_8010DAE0.unkA = 0x10;
            break;
        case 1:
            D_8010DAE0.unk4 = -0x34;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x10;
            D_8010DAE0.unkA = 0x10;
            break;
        case 2:
            D_8010DAE0.unk4 = -0x18;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x48;
            D_8010DAE0.unkA = 0x10;
            break;
        }
#endif
        func_80035360(&D_8010DAE0, gOt3[D_800972FC], 0);
    }
    if (gDlgLineDone != 0 && gDlgTextDone != 0 && !((D_80100BE8 >> 9) & 1)) {
        if (BP_UNPAUSED) {
            if (!((D_80100BE8 >> 8) & 1)) {
                D_80100BE8 += 0x10;
                if ((D_80100BE8 & 0xFF) == 0xF0) {
                    D_80100BE8 += 0x100;
                }
            } else {
                D_80100BE8 -= 0x10;
                if (!(D_80100BE8 & 0xFF)) {
                    D_80100BE8 &= 0xE00;
                }
            }
        }
    } else {
        D_80100BE8 &= 0xF00;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && gSprites[7].unk4 == 0 &&
        gSprites[6].unk14 == 0x80 && gDlgTextDone != 0 &&
        ((D_80100BE8 >> 9) & 1)) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    }
#ifndef VERSION_JP
    if (gDlgText == D_80103484 && gDlgTextHasMore != 0) {
        Dlg_DrawNextIcon();
    }
#endif
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
#ifdef VERSION_JP
                /* JP goes on only if the phrase is not in its list. */
                D_800F9F62_jp = 1;
                for (i = 0; i < 0x16D; i++) {
                    if (gBreedPhrase == D_8009C924_jp[i]) {
                        Dlg_ResetText();
                        D_80100BE8 = 0;
                        gBreedPhraseCursor = 0;
                        D_800F9F62_jp = 0;
                        break;
                    }
                }
                switch (D_800F9F62_jp) {
                case 0:
                    Snd_PlaySe(4);
                    gDlgText = D_80103600;
                    break;
                case 1:
                    Snd_PlaySe(1);
                    D_80100BE8 |= 0x200;
                    gDlgText = D_800F6094_jp;
                    break;
                }
                gDlgLineDone = 0;
#else
                Snd_PlaySe(1);
                gDlgText = D_80103600;
                gDlgLineDone = 0;
                D_80100BE8 |= 0x200;
#endif
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    D_80100BE8 |= 0x400;
                } else {
                    gBreedStep = 0x80000003;
                }
            }
            if ((D_80100BE8 >> 10) & 1) {
                /* Retail keeps this loop, but nothing reads its result. */
                t = gBreedSpecies & 7;
                while (t >= 2) {
                    t -= 2;
                }
                gBreedStep = 0x80000004;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                Snd_PlaySe(4);
                gBreedPhrase = 0;
                gBreedStep = 0x80000002;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(4);
                gBreedStep = 0x80000003;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if ((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) {
                    if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase -= D_8010ADF4[gBreedPhraseCursor];
                    }
                } else if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= D_8010ADFC[gBreedPhraseCursor];
                    gBreedPhrase |= D_8010ADFC[gBreedPhraseCursor + 3];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if (((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) !=
                    D_8010AE08[gBreedPhraseCursor]) {
                    if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase += D_8010ADF4[gBreedPhraseCursor];
                    }
                } else if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= D_8010ADFC[gBreedPhraseCursor];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadRepeat & 0x8000) {
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            if (gBreedPhraseCursor != 0) {
#ifdef VERSION_JP
                gBreedPhraseCursor--;
#else
                gBreedPhraseCursor = 0;
#endif
            } else {
                gBreedPhraseCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x2000) {
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            if (gBreedPhraseCursor < 2) {
#ifdef VERSION_JP
                gBreedPhraseCursor++;
#else
                gBreedPhraseCursor = 2;
#endif
            } else if (gBreedPhraseCursor == 2) {
                gBreedPhraseCursor = 0;
            }
        }
    }
}
