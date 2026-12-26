#include "sm.h"
#include "800D6FCC.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D70C4 */
void Shop_DrawButtonHelp(s16 arg0) {
    Unk24 sp;

    Sprite_Init(&sp, 0, 0x1C, 0xB8, 0xA0, 0x380, 0x1E4);
    sp.w = 0x38;
    sp.h = arg0 * 16;
    sp.x = -0x90;
    sp.y = 2;
    WIDE_ANCHOR(WIDE_LEFT);
    GsSortFastSprite(&sp, &gOt3[gActiveBuffer], 0);
    WIDE_ANCHOR(WIDE_CENTER);
}
