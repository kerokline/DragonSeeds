#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void Dlg_ResetText(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gReceptionStep;
extern s16 D_8008A756;
extern s16 gFade[];
extern u8 gDlgLineDone;
extern u8 gShopSlideStep;
extern u8 gShopMenuOpen;
extern u8 gChoiceCursor;
extern s32 gChoiceFrames;
extern s16 D_80100BDC;
extern u16 D_80084F94;
extern u8 D_8010D388[];
extern void *D_801014E8[];
extern void *gDlgText;
extern Unk24 gSprites[];
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextDone;

/* US 0x800CBDB8 */
void Reception_Greet(void) {
    s32 ok = 0;
    u32 t;

    if (gReceptionStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gReceptionStep &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        gChoiceFrames = 0;
        t = D_80084F94 >> 15;
        D_8010D388[2] = t;
        gDlgText = D_801014E8[t];
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gSprites[7].unk4 > 0 && gSprites[6].unk14 == 0x80 &&
        D_80100BDC == 0x240) {
        gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].unk4 == 0 &&
        gSprites[6].unk14 == 0x80) {
        if (gDlgTextState[6] != 0) {
            if (!(D_80084F94 >> 15)) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            } else {
                Dlg_DrawNextIcon();
            }
        } else if (gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
    }
#ifdef VERSION_JP
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    gReceptionStep = gChoiceCursor + 0x80000001;
                    Snd_PlaySe(1);
                    gChoiceCursor = 0;
                    Dlg_ResetText();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    Snd_PlaySe(4);
                    gReceptionStep = 0x80000002;
                    Dlg_ResetText();
                }
            } else {
                Snd_PlaySe(3);
                gReceptionStep = 0x80000001;
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D388[2] == 0 && ok) {
            gReceptionStep = gChoiceCursor + 0x80000001;
            Snd_PlaySe(1);
            gChoiceCursor = 0;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x10) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D388[2] == 0 && ok) {
            Snd_PlaySe(4);
            gReceptionStep = 0x80000002;
            Dlg_ResetText();
        }
    } else if (gPadPressed & 0x80) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_8010D388[2] != 0) {
            Snd_PlaySe(3);
            gReceptionStep = 0x80000001;
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (D_8010D388[2] == 0 && ok && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
