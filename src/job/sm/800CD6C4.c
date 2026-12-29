#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawSpecies(void);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);
void Dlg_ResetText(void);
void Sprite_Init(Unk24 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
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
        if (gFade.unk6 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = gBreedPhraseText;
        gDlgLineDone = 0;
        gBreedPhraseCursor = 0;
        gBreedPhraseFlags = 0;
#ifdef VERSION_JP
        gBreedPhraseAccepted = 1;
#endif
        gChoiceCursor = 0;
        gChoiceFrames = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gDlgLineDone != 0 && gDlgTextDone != 0) {
        if (gShopFrameCount & 8) {
            gDlgNextIconSprite.w = 8;
            gDlgNextIconSprite.h = 8;
            gDlgNextIconSprite.u = 0xD8;
            for (; i < 2; i++) {
                gDlgNextIconSprite.v = i * 8 - 0x70;
                gDlgNextIconSprite.y = i * 40 - 0x38;
#ifdef VERSION_JP
                gDlgNextIconSprite.x = gBreedPhraseCursor * 64 - 0x74;
#else
                gDlgNextIconSprite.x = gBreedPhraseCursor * 60 - 0x70;
#endif
                if (!((gBreedPhraseFlags >> 9) & 1)) {
                    WIDE_ANCHOR(WIDE_LEFT);
                    GsSortSprite(&gDlgNextIconSprite, &gOt3[gActiveBuffer], 1);
                    WIDE_ANCHOR(WIDE_CENTER);
                }
            }
        }
#ifndef VERSION_JP
        if (gShopMenuOpen != 0 && !((gBreedPhraseFlags >> 9) & 1)) {
            Shop_DrawButtonHelp(3);
        }
#endif
    }
#ifdef VERSION_JP
    if (!((gBreedPhraseFlags >> 9) & 1)) {
        Text_SetGlyphStyle(0, 0xFF, 0xD7, 0, 0, 0, 0x1000, 0x1000, 0);
        WIDE_ANCHOR(WIDE_LEFT);
        for (i = 0; i < 2; i++) {
            for (x = 0; x < 12; x++) {
                Text_DrawGlyph(gBreedPhraseHelpText[i][x], x * 12 + 8, i * 16 + 0x88, 0);
            }
        }
        WIDE_ANCHOR(WIDE_CENTER);
        Sprite_Init(&spr, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
        spr.h = spr.w = 0x10;
        spr.x = -0x68;
        spr.y = 0x20;
        WIDE_ANCHOR(WIDE_LEFT);
        GsSortSprite(&spr, &gOt3[gActiveBuffer], 1);
        WIDE_ANCHOR(WIDE_CENTER);
    }
#endif
    WIDE_ANCHOR(WIDE_LEFT);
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
    gPanelBox.attribute = 0x40000000;
    for (i = 0; i < 3; i++) {
        if (gBreedPhraseCursor == i) {
            gPanelBox.r = gPanelBox.g = gPanelBox.b = gBreedPhraseFlags;
        } else {
            gPanelBox.r = gPanelBox.g = gPanelBox.b = 0;
        }
#ifdef VERSION_JP
        v = i * 64;
        gPanelBox.x = (s16)(i % 2) * 16 + v - 0x90;
        gPanelBox.y = -0x28;
        gPanelBox.w = 0x40 - (s16)(i % 2) * 32;
        gPanelBox.h = 0x10;
#else
        switch (i) {
        case 0:
            gPanelBox.x = -0x98;
            gPanelBox.y = -0x28;
            gPanelBox.w = 0x58;
            gPanelBox.h = 0x10;
            break;
        case 1:
            gPanelBox.x = -0x34;
            gPanelBox.y = -0x28;
            gPanelBox.w = 0x10;
            gPanelBox.h = 0x10;
            break;
        case 2:
            gPanelBox.x = -0x18;
            gPanelBox.y = -0x28;
            gPanelBox.w = 0x48;
            gPanelBox.h = 0x10;
            break;
        }
#endif
        SMOOTH_PULSE(6, i * 2 + (gBreedPhraseCursor == i));
        GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 0);
    }
    WIDE_ANCHOR(WIDE_CENTER);
    if (gDlgLineDone != 0 && gDlgTextDone != 0 && !((gBreedPhraseFlags >> 9) & 1)) {
        if (BP_UNPAUSED) {
            if (!((gBreedPhraseFlags >> 8) & 1)) {
                gBreedPhraseFlags += 0x10;
                if ((gBreedPhraseFlags & 0xFF) == 0xF0) {
                    gBreedPhraseFlags += 0x100;
                }
            } else {
                gBreedPhraseFlags -= 0x10;
                if (!(gBreedPhraseFlags & 0xFF)) {
                    gBreedPhraseFlags &= 0xE00;
                }
            }
        }
    } else {
        gBreedPhraseFlags &= 0xF00;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80 && gDlgTextDone != 0 &&
        ((gBreedPhraseFlags >> 9) & 1)) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    }
#ifndef VERSION_JP
    if (gDlgText == gBreedPhraseText && gDlgTextHasMore != 0) {
        Dlg_DrawNextIcon();
    }
#endif
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (!((gBreedPhraseFlags >> 9) & 1)) {
#ifdef VERSION_JP
                /* JP goes on only if the phrase is not in its list. */
                gBreedPhraseAccepted = 1;
                for (i = 0; i < 0x16D; i++) {
                    if (gBreedPhrase == gBreedRefusedPhrases[i]) {
                        Dlg_ResetText();
                        gBreedPhraseFlags = 0;
                        gBreedPhraseCursor = 0;
                        gBreedPhraseAccepted = 0;
                        break;
                    }
                }
                switch (gBreedPhraseAccepted) {
                case 0:
                    Snd_PlaySe(4);
                    gDlgText = D_80103600;
                    break;
                case 1:
                    Snd_PlaySe(1);
                    gBreedPhraseFlags |= 0x200;
                    gDlgText = gBreedPhraseAcceptText;
                    break;
                }
                gDlgLineDone = 0;
#else
                Snd_PlaySe(1);
                gDlgText = D_80103600;
                gDlgLineDone = 0;
                gBreedPhraseFlags |= 0x200;
#endif
            } else if (!((gBreedPhraseFlags >> 10) & 1) && ok) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    gBreedPhraseFlags |= 0x400;
                } else {
                    gBreedStep = 0x80000003;
                }
            }
            if ((gBreedPhraseFlags >> 10) & 1) {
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
            if (!((gBreedPhraseFlags >> 9) & 1)) {
                Snd_PlaySe(4);
                gBreedPhrase = 0;
                gBreedStep = 0x80000002;
            } else if (!((gBreedPhraseFlags >> 10) & 1) && ok) {
                Snd_PlaySe(4);
                gBreedStep = 0x80000003;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0) {
            if (!((gBreedPhraseFlags >> 9) & 1)) {
                if ((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) {
                    if (!((gBreedPhraseFlags >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase -= gBreedPhraseSteps[gBreedPhraseCursor];
                    }
                } else if (!((gBreedPhraseFlags >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= gBreedPhraseMasks[gBreedPhraseCursor];
                    gBreedPhrase |= gBreedPhraseMasks[gBreedPhraseCursor + 3];
                }
            } else if (!((gBreedPhraseFlags >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0) {
            if (!((gBreedPhraseFlags >> 9) & 1)) {
                if (((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) !=
                    gBreedPhraseLast[gBreedPhraseCursor]) {
                    if (!((gBreedPhraseFlags >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase += gBreedPhraseSteps[gBreedPhraseCursor];
                    }
                } else if (!((gBreedPhraseFlags >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= gBreedPhraseMasks[gBreedPhraseCursor];
                }
            } else if (!((gBreedPhraseFlags >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    } else if (gPadRepeat & 0x8000) {
        if (!((gBreedPhraseFlags >> 9) & 1) && gDlgTextDone != 0) {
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
        if (!((gBreedPhraseFlags >> 9) & 1) && gDlgTextDone != 0) {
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
