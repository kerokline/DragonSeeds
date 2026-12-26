#include "sm.h"

/* Functions in the US exe. */
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800BCB48 */
void Menu_DrawYesNo(s32 arg0) {
    s32 i;

    WIDE_ANCHOR(WIDE_RIGHT);
    for (i = 0; i < 2; i++) {
        Sprite_Set(5, 0, 0x2C0, 0x100, 0, 0xC8, 0xB0 + i * 0x18, 0x40, 0x18,
                      0, 0x70, 0x380, 0x1E9);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
        Sprite_Set(5, 0, 0x300, 0x100, 0, 0xD0, 0xB4 + i * 0x18, 0x30, 0x10,
                      i * 3 * 16, 0x70, 0x380, 0x1E4);
        GsSortSprite(&gSprites[5], &gOt0[gActiveBuffer], 1);
        if (arg0 == i) {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, 0x14, 0xFF, 0, 0);
        } else {
            Box_Set(2, 0x40000000, -0xA0, -0x78, 0x3C, 0x14, 0, 0, 0);
        }
        gBoxes[2].y = 0x3A + i * 0x18;
        gBoxes[2].x = 0x2A;
        GsSortBoxFill((Unk24 *)&gBoxes[2], &gOt0[gActiveBuffer], 1);
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
