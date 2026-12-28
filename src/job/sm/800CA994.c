#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

extern u8 gShopGearKind;
/* An item name has ITEM_LEN glyphs of ITEM_W pixels. JP stops at the first
 * 0 glyph. */
#ifdef VERSION_JP
#define ITEM_LEN 8
#define ITEM_W 12
#else
#define ITEM_LEN 12
#define ITEM_W 8
#endif

/* US 0x800CA994 */
void JunkShop_DrawGearOffer(void) {
    s16 i;
    s16 j;
    s32 off;
    s32 t;

    gPanelBox.attribute = 0x40000000;
    gPanelBox.g = 0x32;
    gPanelBox.r = 0;
    gPanelBox.b = 0x96;
    off = ((gSave[0].unk238 >> 2) != 0) << 6;
    WIDE_ANCHOR(WIDE_LEFT);
    for (i = 0; i < 2; i++) {
        gPanelBox.w = i * 32 + 0x68;
        t = (16 - gShopSlideFrame) * (gShopSlideFrame - 16);
        gPanelBox.y = i * 0x6C - 0x4C;
        gPanelBox.h = 0x68 - i * 0x58;
        gPanelBox.x = t - (s16)(i * 16 - 0x6C) - (s16)(off + 0xA0);
        SMOOTH_SLIDE(4, t, 0);
        if (i != 0) {
            switch (gShopGearKind) {
            case 0:
                for (j = 0; j < ITEM_LEN; j++) {
#ifdef VERSION_JP
                    if (gJunkWeaponNames[gShopGearIndex][j] == 0) {
                        break;
                    }
#endif
                    Text_DrawGlyph(gJunkWeaponNames[gShopGearIndex][j],
                                  (s16)(gPanelBox.x + (s16)(j * ITEM_W + 0xA0)), 0x98,
                                  0x20001);
                }
                Shop_DrawNumber(gJunkWeaponStats[gShopGearIndex].price,
                              (s16)(gPanelBox.x + 0x120), 0x98, 0x80);
                break;
            case 1:
                for (j = 0; j < ITEM_LEN; j++) {
#ifdef VERSION_JP
                    if (gJunkReflectorNames[gShopGearIndex][j] == 0) {
                        break;
                    }
#endif
                    Text_DrawGlyph(gJunkReflectorNames[gShopGearIndex][j],
                                  (s16)(gPanelBox.x + (s16)(j * ITEM_W + 0xA0)), 0x98,
                                  0x20001);
                }
                Shop_DrawNumber(gJunkReflectorStats[gShopGearIndex].price,
                              (s16)(gPanelBox.x + 0x120), 0x98, 0x80);
                break;
            }
        } else {
            gShopPictureSprite.x = gPanelBox.x;
            GsSortSprite(&gShopPictureSprite, &gOt3[gActiveBuffer], 1);
        }
        GsSortBoxFill(&gPanelBox, &gOt3[gActiveBuffer], 1);
    }
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
}
