#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

s16 Shop_SlideDistance(s32 arg0, s32 arg1);
void Dlg_DrawNextIcon(void);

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
            gDlgText = gBiobankText;
            gDlgLineDone = 0;
            gBiobankGreetDone = 0;
        } else {
            gDlgText = gBiobankFirstText;
            gDlgLineDone = 0;
            gBiobankGreetDone = 1;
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
        gNameEntryX == 0x240) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80) {
        if (gDlgTextDone != 0 || gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
            if (gBiobankGreetDone == 0) {
                Snd_PlaySe(3);
                if (gSave[0].unk320[0].unk0 == 0) {
                    if (gSave[0].unk320[17].unk0 == 0) {
                        gDlgText = gBiobankNoDragonText;
                    } else if (gSave[0].unk320[17].unk24[0] == 0) {
                        gDlgText = gBiobankNoDragonWaitText;
                    } else {
                        gDlgText = gBiobankNoDragonReadyText;
                    }
                } else if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = gBiobankDragonText;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = gBiobankDragonWaitText;
                } else {
                    gDlgText = gBiobankDragonReadyText;
                }
                gDlgLineDone = 0;
                gBiobankGreetDone = 1;
            } else {
                Snd_PlaySe(3);
                gBiobankStep = 0x80000001;
            }
        }
    }
}
