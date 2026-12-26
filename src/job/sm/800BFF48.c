#include "sm.h"
#include "ps1_addr.h"

/* Functions in the US exe. */
void DrawSync(s32 arg0);
void ResetGraph(s32 arg0);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawHost(void);
void Shop_DrawMoney(void);
void Shop_DrawBackground(void);

/* US 0x800BFF48 */
void WeaponShop_RunStep(void) {
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gWeaponPausedStep = gShopSlideStep;
        gWeaponPausedFrame = gShopSlideFrame;
    } else {
        gShopSlideStep = gWeaponPausedStep;
        gShopSlideFrame = gWeaponPausedFrame;
    }
#endif
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0) {
            if (gSprites[7].x == 0) {
#ifdef VERSION_JP
                if (gDlgText == gWeaponGreetOftenText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 2, -1);
                } else if (gDlgText == gWeaponGreetFinestText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 4, -1);
                } else if (gDlgText == gWeaponGreetBrowseText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0xD, -1);
                } else if (gDlgText == gWeaponLeaveCareText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0);
                } else if (gDlgText == gWeaponTitleAutographText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x38);
                } else if (gDlgText == gWeaponLeavePairText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 5, 0xD);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == gWeaponGreetBrowseText || gDlgText == gWeaponGreetFinestText ||
                    gDlgText == gWeaponGreetOftenText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, -1);
                } else if (gDlgText == gWeaponTitleAutographText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x85);
                } else if (gDlgText == gWeaponLeavePairText) {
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
    gWeaponShopSteps[PS1_INDEX(gWeaponShopStep)]();
    Shop_DrawMoney();
    Shop_DrawBackground();
    DrawSync(0);
    ResetGraph(1);
}
