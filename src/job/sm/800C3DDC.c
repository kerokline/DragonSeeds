#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, u16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800C3DDC */
void Shop_DrawBackground(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        func_800D6FCC(&gSprites[6], 0x1000000, i * 2 + 7, 0, 0, 0x2C0, 0x1F0);
        gSprites[6].w = 0x100 - i * 3 * 64;
        gSprites[6].h = 0xF0;
        gSprites[6].x = i * 256 - 0xA0;
        gSprites[6].y = -0x78;
        GsSortFastSprite(&gSprites[6], &gOt3[D_800972FC], 1);
    }
}
