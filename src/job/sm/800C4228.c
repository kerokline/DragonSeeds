#include "sm.h"
#include "smooth.h"

/* JP names have 8 glyphs, 12 pixels apart (US 12, 8 apart), and JP stops at
 * the first zero glyph. */
#ifdef VERSION_JP
#define WS_NAME 8
#define WS_STEP 12
#define WS_STOP(glyph) if ((glyph) == 0) { break; }
#else
#define WS_NAME 12
#define WS_STEP 8
#define WS_STOP(glyph)
#endif

void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 Shop_SlidePos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern u8 gShopGearKind;

/* The first reflector of a class. The two forms give the two address codes. */
#ifdef VERSION_JP
#define REFLECTOR_ROW(n) (*(gShopRowStarts[1] + (n)))
#else
#define REFLECTOR_ROW(n) (gShopRowStarts[0][(n) + 3])
#endif

/* US 0x800C4228, JP 0x800C1B20 */
void WeaponShop_DrawStock(s32 arg0) {
    Unk24 p;
    float scale;
    GsBOXF *r;
    s16 i;
    s16 j;
    s32 name;
    s32 price;

    scale = 1.0f;
    if (gWeaponShopSale != 0) {
        scale = 0.8f;
    }
    gPanelBox.g = 0x32;
    gPanelBox.r = 0;
    gPanelBox.b = 0x96;
    gPanelBox.x = Shop_SlidePos(arg0, 0, gShopSlideFrame, -0x90);
    Sprite_Init(&p, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    p.u = 0x90;
    p.w = 0x48;
    p.h = 0x10;
    p.y = -0x60;
    D_8010DAF8.x = p.x = gPanelBox.x + 0x28;
    p.v = (gShopGearKind & 1) * 32 + 0x60;
    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_SLIDE(2, gPanelBox.x, 0);
    GsSortFastSprite(&p, &gOt2[gActiveBuffer], 1);
    p.u = -0x10 - (gShopStockList & 1) * 16;
    if (gShopStockList == 0) {
        p.v = 0x40;
    } else {
        p.v = 0x50;
    }
    p.w = 0x10;
    p.h = 0x10;
    p.x = gPanelBox.x + 0x68;
    GsSortFastSprite(&p, &gOt2[gActiveBuffer], 1);
    Sprite_Init(&D_8010DAF8, 0, 0x1E, 0xB0, 0x38, 0x390, 0x1E5);
    D_8010DAF8.w = 0x50;
    D_8010DAF8.h = 0x10;
    D_8010DAF8.y = -0x60;
    GsSortFastSprite(&D_8010DAF8, &gOt2[gActiveBuffer], 1);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (gShopGearKind & 1) {
        case 0:
            for (i = 0; i < gShopWeaponExtra[gShopStockList] + 2; i++) {
                for (j = 0; j < WS_NAME; j++) {
                    WS_STOP(gShopWeaponNames[(gShopWeaponStock[gShopStockList][i] + gShopRowStarts[0][gShopStockList]) * 2][j])
                    Text_DrawGlyph(gShopWeaponNames[name = (gShopWeaponStock[gShopStockList][i] + gShopRowStarts[0][gShopStockList]) * 2][j],
                                  gPanelBox.x + (s16)(j * WS_STEP + 0xA4), i * 16 + 0x28, 0x20001);
                }
                Shop_DrawNumber(gShopWeaponStats[price = (gShopWeaponStock[gShopStockList][i] + gShopRowStarts[0][gShopStockList]) * 2].price * scale,
                              (s16)(gPanelBox.x + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
        case 1:
            for (i = 0; i < gShopReflectorExtra[gShopStockList] + 1; i++) {
                for (j = 0; j < WS_NAME; j++) {
                    WS_STOP(gShopReflectorNames[(gShopReflectorStock[gShopStockList][i] + REFLECTOR_ROW(gShopStockList)) * 2][j])
                    Text_DrawGlyph(gShopReflectorNames[name = (gShopReflectorStock[gShopStockList][i] + REFLECTOR_ROW(gShopStockList)) * 2][j],
                                  gPanelBox.x + (s16)(j * WS_STEP + 0xA4), i * 16 + 0x28, 0x20001);
                }
                Shop_DrawNumber(gShopReflectorStats[price = (gShopReflectorStock[gShopStockList][i] + REFLECTOR_ROW(gShopStockList)) * 2].price * scale,
                              (s16)(gPanelBox.x + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
    }
    r = &gPanelBox;
    r->y = -0x58;
    r->w = 0xA0;
    r->h = 0x88;
    GsSortBoxFill(r, &gOt3[gActiveBuffer], 0);
    WIDE_ANCHOR(WIDE_CENTER);
    gShopPictureSprite.x = r->x = Shop_SlidePos(arg0, 1, gShopSlideFrame, 0x28);
    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(3, r->x, 0);
    GsSortFastSprite(&gShopPictureSprite, &gOt2[gActiveBuffer], 1);
    r->y = -0x48;
    r->h = 0x68;
    r->w = 0x68;
    GsSortBoxFill(r, &gOt3[gActiveBuffer], 0);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
}
