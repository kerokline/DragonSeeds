#include "sm.h"

/* Functions in the US exe. */
void DrawSync(s32 arg0);
void ResetGraph(s32 arg0);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawHost(void);
void Shop_DrawMoney(void);
void Shop_DrawBackground(void);

/* US 0x800C6390 */
void JunkShop_RunStep(void) {
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gJunkPausedStep = gShopSlideStep;
        gJunkPausedFrame = gShopSlideFrame;
    } else {
        gShopSlideStep = gJunkPausedStep;
        gShopSlideFrame = gJunkPausedFrame;
    }
#endif
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0) {
            if (gSprites[7].x == 0) {
#ifdef VERSION_JP
                if (gDlgText == gJunkClosedNameText || gDlgText == gJunkGreetCashText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == gJunkGreetTimingText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 3, -1);
                } else if (gDlgText == gJunkGreetBrowseText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 2, -1);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == gJunkGreetTimingText || gDlgText == gJunkGreetCashText ||
                    gDlgText == gJunkGreetBrowseText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == gJunkClosedNameText) {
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
    DrawSync(0);
    ResetGraph(1);
}
