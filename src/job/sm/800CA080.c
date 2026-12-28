#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 gShopGearKind;

/* US 0x800CA080 */
void JunkShop_SendHome(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        switch ((gShopGearKind >> 1) & 1) {
        case 0:
            switch (gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk239[gShopGearIndex] >= 200) {
                    gDlgText = gJunkStorageFullText;
                    gSave[0].unk224 += gJunkWeaponStats[gShopGearIndex].price;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    gSave[0].unk239[gShopGearIndex]++;
                    gDlgText = gJunkSentHomeText;
                }
                break;
            case 1:
                if (gSave[0].unk29D[gShopGearIndex] >= 200) {
                    gDlgText = gJunkStorageFullText;
                    gSave[0].unk224 += gJunkReflectorStats[gShopGearIndex].price;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    gSave[0].unk29D[gShopGearIndex]++;
                    gDlgText = gJunkSentHomeText;
                }
                break;
            }
            break;
        case 1:
            switch (gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk239[gSave[0].unk320[0].gear[0].unk0] < 200) {
                    gSave[0].unk239[gSave[0].unk320[0].gear[0].unk0]++;
                    gDlgText = gJunkSentHomeText;
                    if (gSave[0].unk320[0].stage[0] > gShopStockList) {
                        gSave[0].unk320[0].gear[0].unk0 = gShopGearIndex;
                    }
                } else {
                    gDlgText = gJunkStorageFullText;
                }
                break;
            case 1:
                if (gSave[0].unk29D[gSave[0].unk320[0].gear[1].unk0] >= 200) {
                    gDlgText = gJunkStorageFullText;
                } else {
                    gSave[0].unk29D[gSave[0].unk320[0].gear[1].unk0]++;
                    gDlgText = gJunkSentHomeText;
                    if (gSave[0].unk320[0].stage[0] > gShopStockList) {
                        gSave[0].unk320[0].gear[1].unk0 = gShopGearIndex;
                    }
                }
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (gShopSlideFrame < 32) {
        gShopSlideFrame++;
        gPanelBox.g = 0x32;
        gPanelBox.r = 0;
        gPanelBox.b = 0x96;
        if (gSave[0].unk320[0].stage[0] > gShopStockList) {
            gShopPictureSprite.x = gPanelBox.x =
                (14 - gShopSlideFrame) * (gShopSlideFrame - 14) - 0x70;
        } else {
            gShopPictureSprite.x = gPanelBox.x =
                (16 - gShopSlideFrame) * (gShopSlideFrame - 16) - 0x34;
        }
        gPanelBox.y = -0x48;
        gPanelBox.w = gPanelBox.h = 0x68;
        WIDE_ANCHOR(WIDE_LEFT);
        SMOOTH_SLIDE(7, gPanelBox.x, 0);
        GsSortFastSprite(&gShopPictureSprite, &gOt2[gActiveBuffer], 1);
        GsSortBoxFill(&gPanelBox, &gOt2[gActiveBuffer], 1);
        SMOOTH_SLIDE_END();
        WIDE_ANCHOR(WIDE_CENTER);
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gDlgTextDone != 0) {
        Dlg_DrawNextIcon();
    }
#else
    if (gDlgLineDone != 0 && gSprites[7].x == 0) {
        if (gDlgTextDone != 0 || (gDlgTextHasMore != 0 && gDlgText == gJunkStorageFullText)) {
            Dlg_DrawNextIcon();
        }
    }
#endif
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gJunkItemsLeft = 0;
        gJunkShopStep = 0x80000004;
    }
}
