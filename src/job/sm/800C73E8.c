#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void JunkShop_DrawItems(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800C73E8 */
void JunkShop_BuyItem(void) {
    s32 ok = 0;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        switch (gJunkItemsLeft) {
        case 1:
        case 3:
            gJunkItemCursor = 0;
            break;
        case 2:
            gJunkItemCursor = 1;
            break;
        }
        gDlgLineDone = 0;
        gShopSlideFrame = 0;
        gShopSlideStep = 0;
        gJunkItemAsk = 0;
        gJunkItemSlideDone = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        gDlgText = gJunkItemTexts[gJunkDayItems[gJunkItemCursor]];
        gSprites[7].x = 0;
    }
    if (gSprites[7].x < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(1, gShopSlideStep);
    } else if (gSprites[7].x == 0x100) {
        if (gShopSlideFrame < 14) {
            gShopSlideFrame++;
        } else {
            gJunkItemSlideDone = 1;
        }
        JunkShop_DrawItems();
    }
    if (gJunkItemSlideDone != 0) {
        GsSortPoly(&gShopDlgWindow, &gOt3[gActiveBuffer], 0);
        if (gDlgLineDone != 0) {
            Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
        } else {
            gDlgLineDone = 1;
            Dlg_ResetText();
        }
    }
#ifdef VERSION_JP
    if (gJunkItemAsk != 0 && gDlgTextDone != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    }
    if (gJunkItemAsk == 0 && gJunkItemSlideDone != 0) {
#else
    if (gJunkItemAsk != 0 && gDlgTextDone != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    } else if (gDlgTextHasMore != 0 && gSprites[7].x == 0x100) {
        Dlg_DrawNextIcon();
    }
    if (gJunkItemAsk == 0) {
        if (gJunkItemSlideDone == 0) {
            return;
        }
#endif
        if ((gPadPressed & SM_PAD_OK) && gDlgTextDone != 0) {
            Snd_PlaySe(1);
            if (gJunkDayItems[gJunkItemCursor] == gSave[0].unk320[0].unk2 || gJunkDayItems[gJunkItemCursor] >= 3) {
                gDlgText = gJunkBuyText;
            } else {
                gDlgText = gJunkWrongTypeText;
            }
            gDlgLineDone = 0;
            gJunkItemAsk = 1;
        } else if ((gPadPressed & SM_PAD_BACK) && gDlgTextDone != 0) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000002;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
            gShopSlideFrame = 15;
        } else if ((gPadRepeat & 0xA000) && gJunkItemsLeft == 3) {
            Snd_PlaySe(0);
            switch (gJunkItemCursor) {
            case 0:
                gJunkItemCursor = 1;
                break;
            case 1:
                gJunkItemCursor = 0;
                break;
            }
            gDlgLineDone = 0;
            gDlgText = gJunkItemTexts[gJunkDayItems[gJunkItemCursor]];
        }
#ifdef VERSION_JP
    } else if (gJunkItemAsk != 0 && gDlgTextDone != 0 && ok) {
#else
    } else if (gDlgTextDone != 0 && ok) {
#endif
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gJunkShopStep = 0x80000006;
            } else {
                gJunkShopStep = 0x80000002;
                gShopMenuFrames = 0;
                gShopSlideStep = 0;
                gShopSlideFrame = 15;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000002;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
            gShopSlideFrame = 15;
        } else if (gPadRepeat & 0x5000) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
