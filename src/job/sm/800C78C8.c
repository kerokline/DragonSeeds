#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void Dlg_DrawNextIcon(void);

extern s32 gJunkShopStep;
extern u8 D_800FCEA4;
extern void *gDlgText;
extern u8 D_800FEAA8[];
extern void *D_80100358[];
extern u8 gDlgLineDone;
extern u8 D_8010D35C;
extern s32 gDlgTextHasMore;
extern s32 gDlgTextDone;

/* US 0x800C78C8 */
void JunkShop_Leave(void) {
    s32 t = gJunkShopStep;

    if (t < 0) {
        if (gFade.unk6 != 0) {
            goto check;
        }
        gJunkShopStep = t & 0x7FFFFFFF;
        if ((t & 0xF0) == 0) {
            if (D_800FCEA4 == 0) {
                gDlgText = D_800FEAA8;
            } else {
                gDlgText = D_80100358[Rng_Range(5)];
            }
            gDlgLineDone = 0;
            D_8010D35C = 0;
        } else {
            D_8010D35C = 1;
        }
        if (gSave[0].unk238 & 1) {
            gSave[0].unk238 &= 0xFE;
        }
    }
check:
#ifndef VERSION_JP
    if (gDlgLineDone != 0) {
#endif
        switch (D_8010D35C) {
        case 0:
            if (gFade.unk6 != 0) {
                break;
            }
            if (gFade.unk0 == 0) {
#ifdef VERSION_JP
                if (gDlgLineDone != 0 && gSprites[7].x == 0 && gDlgTextHasMore != 0) {
#else
                if (gSprites[7].x == 0 && gDlgTextHasMore != 0) {
#endif
                    Dlg_DrawNextIcon();
                }
                if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                    Fade_Start(0x10001, 0x20, 0x50000000, 0);
                    Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                }
            } else if (gDlgTextDone != 0) {
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                D_8008A778.w = 0x10001;
            }
            break;
        case 1:
            if (gFade.unk6 != 0) {
                break;
            }
            if (gFade.unk0 == 0) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            } else {
                Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
                D_8008A778.w = 0x10001;
            }
            break;
        }
#ifndef VERSION_JP
    }
#endif
}
