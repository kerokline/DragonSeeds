#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gBreedStep;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern void *gDlgText;
extern u8 D_80101C8C[];
extern u8 D_80102494[];
extern u8 D_801023FC[];
extern u8 D_801022F0[];
extern u8 D_80102258[];
extern u8 D_801020DC[];
extern u8 D_80101FD0[];
extern u8 gDlgLineDone;
extern u8 gShopSlideStep;
extern u8 gShopMenuCursor;
extern s16 D_80100BDC;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;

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
            gDlgText = D_80101C8C;
            gSave[0].unkC44 |= 0x4000;
            break;
        case 1:
            if (gSave[0].unk320[0].unk0 == 0) {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = D_80102494;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = D_801023FC;
                } else {
                    gDlgText = D_801022F0;
                }
            } else {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = D_80102258;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = D_801020DC;
                } else {
                    gDlgText = D_80101FD0;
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
        D_80100BDC == 0x240) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80) {
        if ((gDlgTextState[6] != 0 && gSave[0].unk320[17].unk0 == 0) || gDlgTextState[7] != 0) {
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
