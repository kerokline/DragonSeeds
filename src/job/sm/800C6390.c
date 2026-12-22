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
extern u8 D_8010D350;
extern u8 D_8010D351;
extern u8 D_8010D322;
extern s16 gFade[];
extern u8 gDlgLineDone;
extern s16 D_80092270;
extern u8 *gDlgText;
extern u8 D_800FD8E8[];
extern u8 D_800FDBBC[];
extern u8 D_800FDC54[];
extern u8 D_800FD628[];
extern s32 gJunkShopStep;
extern void (*gJunkShopSteps[])(void);
#ifdef VERSION_JP
/* JP-only text objects (JP addresses). */
extern u8 D_800F2714_jp[];
extern u8 D_800F2A4C_jp[];
extern u8 D_800F28AC_jp[];
extern u8 D_800F2AB4_jp[];
#endif

/* US 0x800C6390 */
void JunkShop_RunStep(void) {
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        D_8010D350 = gShopSlideStep;
        D_8010D351 = D_8010D322;
    } else {
        gShopSlideStep = D_8010D350;
        D_8010D322 = D_8010D351;
    }
#endif
    if (gFade[3] == 0 && gFade[0] == 0) {
        if (gDlgLineDone != 0) {
            if (D_80092270 == 0) {
#ifdef VERSION_JP
                if (gDlgText == D_800F2714_jp || gDlgText == D_800F2A4C_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == D_800F28AC_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 3, -1);
                } else if (gDlgText == D_800F2AB4_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 2, -1);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == D_800FD8E8 || gDlgText == D_800FDBBC ||
                    gDlgText == D_800FDC54) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == D_800FD628) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, -1);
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
    gJunkShopSteps[gJunkShopStep & 0xF]();
    Shop_DrawMoney();
    Shop_DrawBackground();
    func_80046C6C(0);
    func_800468F0(1);
}
