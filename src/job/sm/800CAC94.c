#include "sm.h"
#include "smooth.h"

/* JP names have 5 glyphs, 12 pixels apart (US 10, 8 apart), and JP stops at
 * the first zero glyph. JP has the same frame width for the two rows. */
#ifdef VERSION_JP
#define JS_NAME 5
#define JS_STEP 12
#define JS_PRICE_X 0x100
#define JS_STOP(glyph) if ((glyph) == 0) { break; }
#else
#define JS_NAME 10
#define JS_STEP 8
#define JS_PRICE_X 0x110
#define JS_STOP(glyph)
#endif

void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5,
                        s16 arg6, s16 arg7, s32 arg8);
void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

/* US 0x800CAC94, JP 0x800C8524 */
void JunkShop_DrawItems(void) {
    s16 i = 0;
    s16 dir[2] = {-1, 1};
    s16 j;
    s16 k;
    s32 t;
    s32 v;
    s32 c;

    gPanelBox.w = 0x68;
    for (; i < 2; i++) {
        /* The first item is at the left, and the second one at the right. */
        WIDE_ANCHOR(i == 0 ? WIDE_LEFT : WIDE_RIGHT);
        gShopPictureSprite.x = gPanelBox.x =
            i * 0x98 + dir[i] * (gShopSlideFrame - 14) * (gShopSlideFrame - 14) - 0x80;
        SMOOTH_SLIDE(5 + i, gPanelBox.x, 0);
        if (gJunkItemsLeft - 1 == i || gJunkItemsLeft == 3) {
            switch (gJunkItemsLeft) {
                case 1:
                    t = (2 - i) << 6;
                    gShopPictureSprite.r = gShopPictureSprite.g = gShopPictureSprite.b = t;
                    break;
                case 2:
                    t = (i + 1) << 6;
                    gShopPictureSprite.r = gShopPictureSprite.g = gShopPictureSprite.b = t;
                    break;
                case 3:
                    t = (2 - ((1 - i) * gJunkItemCursor + i * (1 - gJunkItemCursor))) << 6;
                    gShopPictureSprite.r = gShopPictureSprite.g = gShopPictureSprite.b = t;
                    break;
            }
            gShopPictureSprite.v = i * 0x68;
            gShopPictureSprite.cy = i + 0x1F9;
            GsSortSprite(&gShopPictureSprite, &gOt3[gActiveBuffer], 1);
        }
        switch (gJunkItemsLeft) {
            case 1:
                c = (2 - i) << 6;
                break;
            case 2:
                c = i * 64 + 0x40;
                break;
            case 3:
                c = ((1 - i) * (2 - gJunkItemCursor) + i * (gJunkItemCursor + 1)) << 6;
                break;
            default:
                c = 0x40;
                break;
        }
        Text_SetGlyphStyle(0, c, c, c, 0, 0, 0x1000, 0x1000, 0);
        for (j = 0; j < 2; j++) {
            if (j != 0) {
#ifndef VERSION_JP
                gPanelBox.x -= 8;
#endif
                for (k = 0; k < JS_NAME; k++) {
                    JS_STOP(gJunkItemNames[gJunkDayItems[i]][k])
                    Text_DrawGlyph(gJunkItemNames[gJunkDayItems[i]][k],
                                   gPanelBox.x + (s16)(k * JS_STEP + 0xA0), 0x98, 0x20001);
                }
                switch (gJunkItemsLeft) {
                    case 1:
                        c = (2 - i) << 6;
                        break;
                    case 2:
#ifdef VERSION_JP
                        c = (i + 1) << 6;
#else
                        c = i * 64 + 0x40;
#endif
                        break;
                    case 3:
                        c = ((1 - i) * (2 - gJunkItemCursor) + i * (gJunkItemCursor + 1)) << 6;
                        break;
                }
                Shop_DrawNumber(gJunkItemPrices[gJunkDayItems[i]],
                              (s16)(gPanelBox.x + JS_PRICE_X), 0x98, c);
#ifndef VERSION_JP
                gPanelBox.w = 0x78;
            } else {
                gPanelBox.w = 0x68;
#endif
            }
            gPanelBox.y = j * 0x6C - 0x4C;
            gPanelBox.h = 0x68 - j * 0x58;
            gPanelBox.r = 0;
            switch (gJunkItemsLeft) {
                case 1:
#ifdef VERSION_JP
                    v = 1 - i;
#else
                    v = i;
                    v = 1 - v;
#endif
                    gPanelBox.g = v * 0x32;
                    gPanelBox.b = v * 0x96;
                    break;
                case 2:
                    gPanelBox.g = i * 0x32;
                    gPanelBox.b = i * 0x96;
                    break;
                case 3:
                    v = (1 - i) * (1 - gJunkItemCursor) + i * gJunkItemCursor;
                    gPanelBox.g = v * 0x32;
                    gPanelBox.b = v * 0x96;
                    break;
                default:
                    gPanelBox.b = 0;
                    gPanelBox.g = 0;
                    break;
            }
            GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 1);
        }
    }
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
}
