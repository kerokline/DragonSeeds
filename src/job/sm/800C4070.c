#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800C4070 */
void Shop_DrawMoney(void) {
    s32 n = gSave[0].unk224;

    WIDE_ANCHOR(WIDE_RIGHT);
    if (n > 999999) {
        Shop_DrawNumber(999999, 0x11C, 0x18, 0x80);
    } else {
        Shop_DrawNumber(n, 0x11C, 0x18, 0x80);
    }
    Sprite_Init(&gSprites[6], 0, 0x1C, 0xF8, 0xA0, 0x380, 0x1E4);
    gSprites[6].x = 0x84;
    gSprites[6].y = -0x60;
    gSprites[6].w = 8;
    gSprites[6].h = 0x10;
    GsSortFastSprite(&gSprites[6], &gOt2[gActiveBuffer], 1);
    Sprite_Init(&gSprites[6], 0, 0x1B, 0x40, 0x70, 0x380, 0x1E9);
    gSprites[6].w = 0x40;
    gSprites[6].h = 0x10;
    gSprites[6].x = 0x50;
    gSprites[6].y = -0x60;
    GsSortFastSprite(&gSprites[6], &gOt3[gActiveBuffer], 1);
    gPanelBox.g = 0x32;
    gPanelBox.r = 0;
    gPanelBox.b = 0x96;
    gPanelBox.x = 0x52;
    gPanelBox.y = -0x5E;
    gPanelBox.w = 0x3C;
    gPanelBox.h = 0xC;
    GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 1);
    WIDE_ANCHOR(WIDE_CENTER);
}
