#include "sm.h"
#include "smooth.h"

void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800BCA04 */
void Menu_DrawList(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 v;
    s32 last;
    s32 count;

    /* REFACTOR(count): the copies of arg3 and arg1 give them new pseudos, so
     * that global allocation puts them in s4 and s5 ahead of the hoisted
     * table addresses, as in retail. */
    last = arg3;
    count = arg1;

    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_PLACE(2040, 0, last);
    for (i = 0; i < count; i++) {
        v = 0;
        if (i <= last) {
            v = (last - i) << 9;
            if (v >= 0x1000) {
                v = 0x1000;
            }
        }
        gSprites[3].scaley = v;
        gSprites[2].scaley = v;
        gSprites[2].u = arg0[0];
        gSprites[2].v = arg0[2];
        gSprites[2].x = -0x8C;
        gSprites[2].y = i * 0x18 - 0x54;
        SMOOTH_SPRITE(&gSprites[2], i * 2, 0);
        GsSortSprite(&gSprites[2], &gOt2[gActiveBuffer], 0);
        if (arg2 == i) {
            gSprites[3].cy = 0x1E7;
        } else {
            gSprites[3].cy = 0x1E6;
        }
        gSprites[3].y = i * 0x18 - 0x54;
        gSprites[3].x = -0x90;
        SMOOTH_SPRITE(&gSprites[3], i * 2 + 1, 0);
        GsSortSprite(&gSprites[3], &gOt2[gActiveBuffer], 0);
        arg0 += 4;
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
