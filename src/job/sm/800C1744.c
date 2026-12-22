#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void Dlg_DrawNextIcon(void);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800FB42C[];
extern void *D_800FB538[];
extern s16 D_8010D298;
extern u8 gDlgLineDone;
extern s32 gDlgTextHasMore;
extern s32 gDlgTextDone;

/* US 0x800C1744 */
void WeaponShop_Leave(void) {
    if (gWeaponShopStep < 0) {
        if (gFade.unk6 != 0) {
            goto check;
        }
        gWeaponShopStep &= 0x7FFFFFFF;
        if (gSave[0].unk320[0].unk0 != 0) {
            if ((gSave[0].unk224 < 40 && gSave[0].unk320[0].unk6F[0].unk0 == 100 &&
                 gSave[0].unk320[0].unk6F[1].unk0 == 78) ||
                (gSave[0].unk224 < 10 && gSave[0].unk320[0].unk6F[0].unk0 == 100) ||
                (gSave[0].unk224 < 30 && gSave[0].unk320[0].unk6F[1].unk0 == 78)) {
                gDlgText = D_800FB42C;
            } else {
                D_8010D298 = Rng_Range((gSave[0].unkC48 >> 15) | 4);
                gDlgText = D_800FB538[D_8010D298];
                if (D_8010D298 == 4 && gSave[0].unk238 < 2) {
                    gSave[0].unk238 |= 1;
                } else {
                    gSave[0].unk238 &= 0xFE;
                }
            }
        } else {
            gDlgText = D_800FB538[0];
        }
        gDlgLineDone = 0;
    }
check:
#ifdef VERSION_JP
    if (gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if (gDlgLineDone != 0 && gSprites[7].x == 0 && gDlgTextHasMore != 0) {
#else
    if (gDlgLineDone != 0 && gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if (gSprites[7].x == 0 && gDlgTextHasMore != 0) {
#endif
                Dlg_DrawNextIcon();
            }
            if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            }
        } else if (gDlgTextDone != 0) {
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8008A778.w = 0x10001;
        }
    }
}
