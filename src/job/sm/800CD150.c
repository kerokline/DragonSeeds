#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Snd_StopSe(s32 arg0);
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void Breed_DrawSpecies(void);
void Dlg_DrawNextIcon(void);
void Shop_DrawButtonHelp(s32 arg0);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern s32 gBreedStep;
extern s16 D_8008A756;
extern s16 gFade[];
extern void *gDlgText;
extern u8 D_80102B6C[];
extern u8 gDlgEmptyLine[];
extern u8 gDlgLineDone;
extern u8 D_8010D38E;
extern s32 gDlgTextDone;
extern s32 gShopFrameCount;
extern Unk24 D_8010DB20;
extern s16 D_800972FC;
extern u8 gOt3[][20];
extern u8 gShopMenuOpen;
#ifdef VERSION_JP
extern s16 (*D_80103464[])[13];
/* gDlgTextState[6] is gDlgTextDone and gDlgTextState[7] is gDlgTextHasMore. */
extern s32 gDlgTextState[9];
extern u8 gOt2[][20];
#else
extern s16 (*D_80103464[])[19];
#endif
extern s32 gBreedSpecies;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_80084570;

/* US 0x800CD150 */
#ifdef VERSION_JP
/* The JP body draws a box while the text runs and has no page index in the
 * text table. The OK and BACK buttons do the work of the US close button. */
void Breed_PickSpecies(void) {
    s16 i = 0;
    s16 j;
    Unk24 box;

    if (gBreedStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        Snd_StopSe(5);
        gDlgText = D_80102B6C;
        gDlgLineDone = 0;
        D_8010D38E = 0;
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && (gDlgTextDone != 0 || gDlgText != D_80102B6C)) {
        if (gShopFrameCount & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            D_8010DB20.unk4 = -0x34;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 48 - 0x68;
                func_80035610(&D_8010DB20, gOt3[D_800972FC], 1);
            }
        }
    }
    if (gDlgText == D_80102B6C) {
        if (D_8010D38E == 47 || (gDlgTextDone != 0 && D_8010D38E != 0)) {
            func_800D6FCC(&box, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            box.unk8 = 16;
            box.unkA = 16;
            box.unk4 = -80;
            box.unk6 = 88;
            func_80035610(&box, gOt2[D_800972FC], 1);
        } else if (D_8010D38E < 47) {
            D_8010D38E++;
        }
    }
    if (gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_80103464[gBreedSpecies & 7][i][j], (s16)(j * 12 + 8),
                              (s16)(i * 16 + 0xB0), 0);
            }
        }
    }
    if (gPadPressed & SM_PAD_OK) {
        if ((gDlgTextState[7] != 0 || gDlgTextState[6] != 0) && gShopMenuOpen != 0) {
            if (gDlgText == D_80102B6C) {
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
        if (gDlgText == D_80102B6C) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if (D_80084570 == 0) {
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
        if (gDlgText == D_80102B6C) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if (D_80084570 == 0) {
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
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        Snd_StopSe(5);
        gDlgText = D_80102B6C;
        gDlgLineDone = 0;
        D_8010D38E = 0;
    }
    if (gFade[3] != 0 || gFade[0] != 0 || gDlgLineDone == 0) {
        return;
    }
    Breed_DrawSpecies();
    if (gDlgLineDone != 0 && (gDlgTextDone != 0 || gDlgText != D_80102B6C)) {
        if (gShopFrameCount & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            D_8010DB20.unk4 = -0x34;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 48 - 0x68;
                func_80035610(&D_8010DB20, gOt3[D_800972FC], 1);
            }
        }
        if (gShopMenuOpen != 0) {
            Shop_DrawButtonHelp(D_8010D38E * 2 | 1);
        }
    }
    if (gDlgText == gDlgEmptyLine) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 18; j++) {
                Text_DrawGlyph(D_80103464[gBreedSpecies & 7][D_8010D38E * 3 + i][j],
                              (s16)(j * 8 + 8), (s16)(i * 16 + 0xB0), 0);
            }
        }
    }
    if ((D_8010D38E == 0 && gDlgText != D_80102B6C) ||
        (gDlgTextDone != 0 && gDlgText == D_80102B6C && gDlgLineDone == 1)) {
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
            if (gDlgText == D_80102B6C) {
                Snd_PlaySe(3);
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            } else if (D_8010D38E == 0) {
                Snd_PlaySe(3);
                D_8010D38E = 1;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgText == D_80102B6C) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if (D_80084570 == 0) {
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
        if (gDlgText == D_80102B6C) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
        } else {
            Snd_PlaySe(0);
            if (D_80084570 == 0) {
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
