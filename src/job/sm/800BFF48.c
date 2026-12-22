#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80046C6C(s32 arg0);
void func_800468F0(s32 arg0);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawHost(void);
void Shop_DrawMoney(void);
void Shop_DrawBackground(void);

extern s32 gPadPaused;
extern u8 gShopSlideStep;
extern u8 D_8010D290;
extern u8 D_8010D291;
extern u8 D_8010D322;
extern s16 gFade[];
extern u8 gDlgLineDone;
extern s16 D_80092270;
extern u8 *gDlgText;
extern u8 D_800F8E4C[];
extern u8 D_800F92C4[];
extern u8 D_800F95C0[];
extern u8 D_800F9A84[];
extern u8 D_800FB214[];
extern s32 gWeaponShopStep;
extern void (*gWeaponShopSteps[])(void);
#ifdef VERSION_JP
/* JP-only text objects (JP addresses). */
extern u8 D_800EFE70_jp[];
extern u8 D_800EFD00_jp[];
extern u8 D_800EFA90_jp[];
extern u8 D_800F0CA0_jp[];
extern u8 D_800F0088_jp[];
extern u8 D_800F0D08_jp[];
#endif

/* US 0x800BFF48 */
void WeaponShop_RunStep(void) {
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        D_8010D290 = gShopSlideStep;
        D_8010D291 = D_8010D322;
    } else {
        gShopSlideStep = D_8010D290;
        D_8010D322 = D_8010D291;
    }
#endif
    if (gFade[3] == 0 && gFade[0] == 0) {
        if (gDlgLineDone != 0) {
            if (D_80092270 == 0) {
#ifdef VERSION_JP
                if (gDlgText == D_800EFE70_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 2, -1);
                } else if (gDlgText == D_800EFD00_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 4, -1);
                } else if (gDlgText == D_800EFA90_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0xD, -1);
                } else if (gDlgText == D_800F0CA0_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0);
                } else if (gDlgText == D_800F0088_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x38);
                } else if (gDlgText == D_800F0D08_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 5, 0xD);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == D_800F8E4C || gDlgText == D_800F92C4 ||
                    gDlgText == D_800F95C0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, -1);
                } else if (gDlgText == D_800F9A84) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x85);
                } else if (gDlgText == D_800FB214) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, 0x13);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#endif
            }
            if (gDlgLineDone != 0) {
                goto end;
            }
        }
        gDlgLineDone = 1;
        Dlg_ResetText();
    }
end:
    Shop_DrawHost();
    gWeaponShopSteps[gWeaponShopStep]();
    Shop_DrawMoney();
    Shop_DrawBackground();
    func_80046C6C(0);
    func_800468F0(1);
}
