#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Snd_StopSe(s32 arg0);
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Breed_DrawSpecies(void);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800CD150 */
#ifdef VERSION_JP
/* The JP body draws a box while the text runs and has no page index in the
 * text table. The OK and BACK buttons do the work of the US close button. */
void Breed_PickSpecies(void) {
    s16 i = 0;
    s16 j;
    Unk24 box;

    if (gBreedStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        Snd_StopSe(5);
        gDlgText = gBreedPickSpeciesText;
        gDlgLineDone = 0;
        D_8010D38E = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && (gDlgTextDone != 0 || gDlgText != gBreedPickSpeciesText)) {
        if (gShopFrameCount & 8) {
            gDlgNextIconSprite.w = 8;
            gDlgNextIconSprite.h = 8;
            gDlgNextIconSprite.u = 0xD8;
            gDlgNextIconSprite.x = -0x34;
            WIDE_ANCHOR(WIDE_LEFT);
            for (; i < 2; i++) {
                gDlgNextIconSprite.v = i * 8 - 0x70;
                gDlgNextIconSprite.y = i * 48 - 0x68;
                GsSortSprite(&gDlgNextIconSprite, &gOt3[gActiveBuffer], 1);
            }
            WIDE_ANCHOR(WIDE_CENTER);
        }
    }
    if (gDlgText == gBreedPickSpeciesText) {
        if (D_8010D38E == 47 || (gDlgTextDone != 0 && D_8010D38E != 0)) {
            Sprite_Init(&box, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            box.w = 16;
            box.h = 16;
            box.x = -80;
            box.y = 88;
            WIDE_ANCHOR(WIDE_LEFT);
            GsSortSprite(&box, &gOt2[gActiveBuffer], 1);
            WIDE_ANCHOR(WIDE_CENTER);
        } else if (D_8010D38E < 47) {
            D_8010D38E++;
        }
    }
    if (gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        WIDE_ANCHOR(WIDE_LEFT);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(gBreedSpeciesTexts[gBreedSpecies & 7][i][j], (s16)(j * 12 + 8),
                              (s16)(i * 16 + 0xB0), 0);
            }
        }
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gPadPressed & SM_PAD_OK) {
        if ((gDlgTextHasMore != 0 || gDlgTextDone != 0) && gShopMenuOpen != 0) {
            if (gDlgText == gBreedPickSpeciesText) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            } else {
                Snd_PlaySe(1);
                gBreedStep = 0x80000003;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(4);
            gBreedSpecies = 0;
            gBreedStep = 0x80000001;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgText == gBreedPickSpeciesText) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if ((s16)gSave[0].unk220 == 0) {
                if (!(gBreedSpecies & 7)) {
                    gBreedSpecies |= 5;
                } else {
                    gBreedSpecies--;
                }
            } else {
                if (!(gBreedSpecies & 7)) {
                    gBreedSpecies |= 7;
                } else {
                    gBreedSpecies--;
                }
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgText == gBreedPickSpeciesText) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if ((s16)gSave[0].unk220 == 0) {
                if ((gBreedSpecies & 7) == 5) {
                    gBreedSpecies &= 0xFF8;
                } else {
                    gBreedSpecies++;
                }
            } else {
                if ((gBreedSpecies & 7) == 7) {
                    gBreedSpecies &= 0xFF8;
                } else {
                    gBreedSpecies++;
                }
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        }
    }
}
#else
void Breed_PickSpecies(void) {
    s16 i = 0;
    s16 j;

    if (gBreedStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        Snd_StopSe(5);
        gDlgText = gBreedPickSpeciesText;
        gDlgLineDone = 0;
        D_8010D38E = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0 || gDlgLineDone == 0) {
        return;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && (gDlgTextDone != 0 || gDlgText != gBreedPickSpeciesText)) {
        if (gShopFrameCount & 8) {
            gDlgNextIconSprite.w = 8;
            gDlgNextIconSprite.h = 8;
            gDlgNextIconSprite.u = 0xD8;
            gDlgNextIconSprite.x = -0x34;
            WIDE_ANCHOR(WIDE_LEFT);
            for (; i < 2; i++) {
                gDlgNextIconSprite.v = i * 8 - 0x70;
                gDlgNextIconSprite.y = i * 48 - 0x68;
                GsSortSprite(&gDlgNextIconSprite, &gOt3[gActiveBuffer], 1);
            }
            WIDE_ANCHOR(WIDE_CENTER);
        }
        if (gShopMenuOpen != 0) {
            Shop_DrawButtonHelp(D_8010D38E * 2 | 1);
        }
    }
    if (gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        WIDE_ANCHOR(WIDE_LEFT);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 18; j++) {
                Text_DrawGlyph(gBreedSpeciesTexts[gBreedSpecies & 7][D_8010D38E * 3 + i][j],
                              (s16)(j * 8 + 8), (s16)(i * 16 + 0xB0), 0);
            }
        }
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if ((D_8010D38E == 0 && gDlgText != gBreedPickSpeciesText) ||
        (gDlgTextDone != 0 && gDlgText == gBreedPickSpeciesText && gDlgLineDone == 1)) {
        Dlg_DrawNextIcon();
    }
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D38E != 0) {
            Snd_PlaySe(1);
            gBreedStep = 0x80000003;
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D38E != 0) {
            Snd_PlaySe(4);
            gBreedSpecies = 0;
            gBreedStep = 0x80000001;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (gDlgText == gBreedPickSpeciesText) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            } else if (D_8010D38E == 0) {
                Snd_PlaySe(3);
                D_8010D38E = 1;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgText == gBreedPickSpeciesText) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if ((s16)gSave[0].unk220 == 0) {
                if (!(gBreedSpecies & 7)) {
                    gBreedSpecies |= 5;
                } else {
                    gBreedSpecies--;
                }
            } else {
                if (!(gBreedSpecies & 7)) {
                    gBreedSpecies |= 7;
                } else {
                    gBreedSpecies--;
                }
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D38E = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgText == gBreedPickSpeciesText) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if ((s16)gSave[0].unk220 == 0) {
                if ((gBreedSpecies & 7) == 5) {
                    gBreedSpecies &= 0xFF8;
                } else {
                    gBreedSpecies++;
                }
            } else {
                if ((gBreedSpecies & 7) == 7) {
                    gBreedSpecies &= 0xFF8;
                } else {
                    gBreedSpecies++;
                }
            }
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            D_8010D38E = 0;
        }
    }
}
#endif
