#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Snd_StopSe(s32 arg0);

void Dlg_ResetText(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawStats(void);
void Breed_DrawTanks(s32 arg0);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gBreedStep;
extern s16 D_8008A756;
extern s16 gFade[];
extern void *gDlgText;
extern u8 D_80103698[];
extern void *D_80104040[];
extern u8 gDlgLineDone;
extern s32 D_8010D394;
extern u8 gShopSlideStep;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern s16 gBreedPhrase;
extern u8 D_8010DAA0;
extern s16 D_8010DAFC;
extern Unk24 D_8010DAF8;
extern Unk24 gSprites[];
extern s32 gDlgTextState[];
extern s32 gPadPaused;
extern s32 gDlgTextDone;
extern u8 D_8009225C;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800CE514 */
void Breed_PhraseConfirm(void) {
    s32 ok = 0;
    s32 n;

    if (gBreedStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80103698;
        gDlgLineDone = 0;
        D_8010D394 = 0;
        gShopSlideStep = 0;
        Snd_StopSe(8);
        gChoiceFrames = 0;
    }
    if (gFade[3] != 0) {
        return;
    }
    if (gFade[0] == 0) {
        if (gDlgLineDone != 0 && gSprites[7].unk4 == 0 &&
            gSprites[6].unk14 == 0x80) {
            if (gDlgTextState[6] != 0) {
                if (D_8010D394 == 1) {
                    ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
                } else {
                    Dlg_DrawNextIcon();
                }
            } else if (gDlgTextState[7] != 0) {
                Dlg_DrawNextIcon();
            }
        }
#ifdef VERSION_JP
        if (gSprites[6].unk14 < 0x80) {
            gSprites[6].unk15 = gSprites[6].unk16 = gSprites[6].unk14 += 8;
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
        } else if (gSprites[6].unk14 == 0x80) {
#else
        if ((s8)gSprites[6].unk14 >= 0) {
            if (gPadPaused == 0) {
                gSprites[6].unk14 += 8;
            }
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
            gSprites[6].unk15 = gSprites[6].unk16 = gSprites[6].unk14;
        } else if (gSprites[6].unk14 == 0x80) {
#endif
            if (gShopSlideStep < 16) {
                gShopSlideStep++;
            }
            if (gSprites[7].unk4 > 0) {
                gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                    Shop_SlideDistance(0, gShopSlideStep);
            }
            if (D_8010DAF8.unk4 < -0x90) {
                D_8010DAA0++;
                n = D_8010DAA0;
                D_8010DAF8.unk4 = -n * n + n * 28 - 0x154;
            }
            Breed_DrawStats();
        }
        Breed_DrawTanks(0);
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (gDlgTextDone == 0 || D_8009225C != 0x80) {
        return;
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D394 != 0) {
            if (ok) {
                if (gChoiceCursor == 0) {
                    gBreedStep = 0x80000006;
                } else {
                    gBreedStep = 0x80000002;
                    gBreedPhrase = 0;
                }
                Snd_PlaySe(1);
                gChoiceCursor = 0;
            }
        } else {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            Dlg_ResetText();
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D394 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            Dlg_ResetText();
        } else if (ok && D_8010D394 == 1) {
            Snd_PlaySe(4);
            gBreedStep = 0x80000002;
            gBreedPhrase = 0;
            gChoiceCursor = 0;
        }
#else
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D394 != 0 && ok) {
            if (gChoiceCursor == 0) {
                gBreedStep = 0x80000006;
            } else {
                gBreedStep = 0x80000002;
                gBreedPhrase = 0;
            }
            Snd_PlaySe(1);
            gChoiceCursor = 0;
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D394 != 0 && ok && D_8010D394 == 1) {
            Snd_PlaySe(4);
            gBreedStep = 0x80000002;
            gBreedPhrase = 0;
            gChoiceCursor = 0;
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (D_8010D394 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_80104040[Rng_Range(4)];
            gDlgLineDone = 0;
            D_8010D394 = 1;
            Dlg_ResetText();
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (ok && D_8010D394 != 0) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
