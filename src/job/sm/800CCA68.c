#include "sm.h"

/* Functions in the US exe. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800CCA68 */
void Breed_Intro(void) {
    if (gBreedStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        switch ((gSave[0].unkC44 >> 14) & 1) {
        case 0:
            gDlgText = gBreedIntroFirstText;
            gSave[0].unkC44 |= 0x4000;
            break;
        case 1:
            if (gSave[0].unk320[0].unk0 == 0) {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = gBreedIntroNoDragonText;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = gBreedIntroNoDragonWaitText;
                } else {
                    gDlgText = gBreedIntroNoDragonReadyText;
                }
            } else {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = gBreedIntroDragonText;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = gBreedIntroDragonWaitText;
                } else {
                    gDlgText = gBreedIntroDragonReadyText;
                }
            }
            break;
        }
        gDlgLineDone = 0;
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
        if ((gDlgTextDone != 0 && gSave[0].unk320[17].unk0 == 0) || gDlgTextHasMore != 0) {
            Dlg_DrawNextIcon();
        }
    }
    if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gSprites[7].x == 0) {
        if (gSave[0].unk320[17].unk0 != 0) {
#ifdef VERSION_JP
            Snd_PlaySe(3);
#endif
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            gShopMenuCursor = 0;
        } else {
            Snd_PlaySe(3);
            gBreedStep = 0x80000001;
        }
    }
}
