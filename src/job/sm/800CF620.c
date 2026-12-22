#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

s16 Shop_SlideDistance(s32 arg0, s32 arg1);
void Dlg_DrawNextIcon(void);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

extern s32 gBiobankStep;
extern void *gDlgText;
extern u8 D_80109B40[];
extern u8 D_801098E0[];
extern u8 D_8010A028[];
extern u8 D_80109F1C[];
extern u8 D_80109DA0[];
extern u8 D_80109D08[];
extern u8 D_80109C70[];
extern u8 D_80109BD8[];
extern u8 gDlgLineDone;
extern u8 D_8010D3D0;
extern u8 gShopSlideStep;
extern s16 D_80100BDC;
extern UnkD128 gDlgTextState;
extern s32 gDlgTextDone;

/* US 0x800CF620 */
void Biobank_Greet(void) {
    if (gBiobankStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gBiobankStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        if ((gSave[0].unkC44 >> 13) & 1) {
            gDlgText = D_80109B40;
            gDlgLineDone = 0;
            D_8010D3D0 = 0;
        } else {
            gDlgText = D_801098E0;
            gDlgLineDone = 0;
            D_8010D3D0 = 1;
            gSave[0].unkC44 |= 0x2000;
        }
        gShopSlideStep = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0 && gSprites[6].r == 0x80 &&
        D_80100BDC == 0x240) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80) {
        if (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            if (D_8010D3D0 == 0) {
                Snd_PlaySe(3);
                if (gSave[0].unk320[0].unk0 == 0) {
                    if (gSave[0].unk320[17].unk0 == 0) {
                        gDlgText = D_8010A028;
                    } else if (gSave[0].unk320[17].unk24[0] == 0) {
                        gDlgText = D_80109F1C;
                    } else {
                        gDlgText = D_80109DA0;
                    }
                } else if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = D_80109D08;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = D_80109C70;
                } else {
                    gDlgText = D_80109BD8;
                }
                gDlgLineDone = 0;
                D_8010D3D0 = 1;
            } else {
                Snd_PlaySe(3);
                gBiobankStep = 0x80000001;
            }
        }
    }
}
