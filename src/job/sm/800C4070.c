#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800C4070 */
void Shop_DrawMoney(void) {
    s32 n = gSave[0].unk224;

    if (n > 999999) {
        Shop_DrawNumber(999999, 0x11C, 0x18, 0x80);
    } else {
        Shop_DrawNumber(n, 0x11C, 0x18, 0x80);
    }
    func_800D6FCC(&gSprites[6], 0, 0x1C, 0xF8, 0xA0, 0x380, 0x1E4);
    gSprites[6].x = 0x84;
    gSprites[6].y = -0x60;
    gSprites[6].w = 8;
    gSprites[6].h = 0x10;
    GsSortFastSprite(&gSprites[6], &gOt2[D_800972FC], 1);
    func_800D6FCC(&gSprites[6], 0, 0x1B, 0x40, 0x70, 0x380, 0x1E9);
    gSprites[6].w = 0x40;
    gSprites[6].h = 0x10;
    gSprites[6].x = 0x50;
    gSprites[6].y = -0x60;
    GsSortFastSprite(&gSprites[6], &gOt3[D_800972FC], 1);
    D_8010DAE0.g = 0x32;
    D_8010DAE0.r = 0;
    D_8010DAE0.b = 0x96;
    D_8010DAE0.x = 0x52;
    D_8010DAE0.y = -0x5E;
    D_8010DAE0.w = 0x3C;
    D_8010DAE0.h = 0xC;
    GsSortBoxFill(&D_8010DAE0, &gOt3[D_800972FC], 1);
}
