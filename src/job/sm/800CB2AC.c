#include "sm.h"
#include "ps1_addr.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);
void ResetGraph(s32 arg0);
void DrawSync(s32 arg0);
void SetSemiTrans(void *arg0, s32 arg1);
void SetShadeTex(void *arg0, s32 arg1);
void SetPolyG4(void *arg0);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawFace(Unk24 arg0, Unk24 arg1);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800CB2AC */
void Lab_RunRoom(void) {
    s16 i;

#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gLabPausedStep = gShopSlideStep;
        gLabPausedFrame = gLabSlideFrame;
    } else {
        gShopSlideStep = gLabPausedStep;
        gLabSlideFrame = gLabPausedFrame;
    }
#endif
    if (gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if (gDlgLineDone == 1 && gSprites[7].x == 0 &&
                gSprites[6].r == 0x80) {
#ifdef VERSION_JP
                if (gDlgText == gNurseryMakeText || gDlgText == gBiobankNoDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == gReceptionGreetNameText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0xD, -1);
                } else if (gDlgText == gReceptionDragonReadyText || gDlgText == gReceptionDragonWaitText ||
                           gDlgText == gBreedIntroNoDragonWaitText || gDlgText == gBreedNamePowerfulText ||
                           gDlgText == gBreedNameEvolutionText || gDlgText == gBreedNameAbilityText ||
                           gDlgText == gBreedNameFortuneText || gDlgText == gBreedNameGoodText ||
                           gDlgText == gBreedNameTasteText || gDlgText == gBreedNameHopeText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110000);
                } else if (gDlgText == gReceptionCocoonText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 2);
                } else if (gDlgText == gBreedIntroDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110003);
                } else if (gDlgText == gReceptionDragonText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0xD);
                } else if (gDlgText == gReceptionNoDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110013);
                } else if (gDlgText == gBreedNameChampionText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11000D);
                } else if (gDlgText == gBreedIntroDragonWaitText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11002B);
                } else if (gDlgText == gNurseryMakeFirstText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, 0x11005E);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == gReceptionGreetNameText || gDlgText == gNurseryMakeText ||
                    gDlgText == gBiobankNoDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, -1);
                } else if (gDlgText == gBreedIntroNoDragonWaitText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110007);
                } else if (gDlgText == gBreedIntroDragonReadyText || gDlgText == gBreedNamePowerfulText ||
                           gDlgText == gBreedNameEvolutionText || gDlgText == gBreedNameAbilityText ||
                           gDlgText == gBreedNameFortuneText || gDlgText == gBreedNameGoodText ||
                           gDlgText == gBreedNameHopeText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110000);
                } else if (gDlgText == gReceptionDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110013);
                } else if (gDlgText == gReceptionDragonWaitText || gDlgText == gReceptionNoDragonReadyText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110026);
                } else if (gDlgText == gBreedNameTasteText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110039);
                } else if (gDlgText == gBreedIntroDragonWaitText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11005F);
                } else if (gDlgText == gNurseryMakeFirstText) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, 0x1100AB);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#endif
            } else if (gDlgLineDone == 0) {
                gDlgLineDone = 1;
                Dlg_ResetText();
            }
        }
        if (gFade.unk6 == 0 && gFade.unk0 != 0) {
            gSprites[7].x = gSprites[8].x = gSprites[9].x =
                Shop_SlideDistance(0, 0);
        }
    }
    if (gSprites[7].x == 0 && gSprites[6].r == 0x80 && gDlgLineDone != 2 &&
        (gLabRoom != 4 || gNurseryStep != 3)) {
        WIDE_ANCHOR(WIDE_RIGHT);
        SMOOTH_SLIDE(1, gSprites[7].x, 0);
        Shop_DrawFace(gSprites[8], gSprites[9]);
        SMOOTH_SLIDE_END();
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gSprites[7].x != 0xC4 && gSprites[6].r == 0x80 && gDlgLineDone != 2 &&
        (gLabRoom != 4 || gNurseryStep != 3)) {
        WIDE_ANCHOR(WIDE_RIGHT);
        SMOOTH_SLIDE(1, gSprites[7].x, 0);
        GsSortFastSprite(&gSprites[7], &gOt3[gActiveBuffer], 0);
        SMOOTH_SLIDE_END();
        WIDE_ANCHOR(WIDE_CENTER);
    }
    if (gSprites[7].x == 0 && gSprites[6].r == 0x80 && gDlgLineDone != 2 &&
        gNurseryStep != 3) {
        SetPolyG4(&gShopDlgWindow);
        SetSemiTrans(&gShopDlgWindow, 1);
        SetShadeTex(&gShopDlgWindow, 1);
        gShopDlgWindow.x0 = -0xA0 - WIDE_COLUMNS;
        gShopDlgWindow.y0 = 0x34;
        gShopDlgWindow.x1 = 0xA0 + WIDE_COLUMNS;
        gShopDlgWindow.y1 = 0x34;
        gShopDlgWindow.x2 = -0xA0 - WIDE_COLUMNS;
        gShopDlgWindow.y2 = 0x78;
        gShopDlgWindow.x3 = 0xA0 + WIDE_COLUMNS;
        gShopDlgWindow.y3 = 0x78;
        gShopDlgWindow.r0 = 0;
        gShopDlgWindow.g0 = 0x32;
        gShopDlgWindow.b0 = 0x96;
        gShopDlgWindow.r1 = 0;
        gShopDlgWindow.g1 = 0x32;
        gShopDlgWindow.b1 = 0x96;
        gShopDlgWindow.r2 = 0;
        gShopDlgWindow.g2 = 0;
        gShopDlgWindow.b2 = 0;
        gShopDlgWindow.r3 = 0;
        gShopDlgWindow.g3 = 0;
        gShopDlgWindow.b3 = 0;
        GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 0);
    }
    gLabRoomFuncs[PS1_INDEX(gLabRoom)]();
    for (i = 0; i < 2; i++) {
        gSprites[6].tpage = i * 2 + 7;
        gSprites[6].w = 0x100 - i * 192;
        gSprites[6].h = 0xF0;
        gSprites[6].x = i * 256 - 0xA0;
        gSprites[6].y = -0x78;
        SMOOTH_PULSE(7, i);
        GsSortFastSprite(&gSprites[6], &gOt3[gActiveBuffer], 1);
    }
    DrawSync(0);
    ResetGraph(1);
}
