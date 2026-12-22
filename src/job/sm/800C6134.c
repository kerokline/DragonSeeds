#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

/* US 0x800C6134 */
void Ending_DrawNumber(s32 arg0, s32 arg1, s32 arg2) {
    s32 n = arg0;
    Unk24 sp;
    s32 d;

    if (n >= 1000) {
        n = 999;
    }
    func_800D6FCC(&sp, 0, 0x1D, 0, 0, 0x380, 0x1E5);
    sp.x = arg1 - 0xA0;
    sp.y = arg2 - 0x78;
    sp.w = 0x10;
    sp.h = 0x18;
    if (n == 0) {
        sp.u = 0x60;
        sp.v = 0x60;
        GsSortFastSprite(&sp, &gOt2[D_800972FC], 1);
    } else {
        while (n != 0) {
            d = n % 10;
            sp.v = 0x60;
            sp.u = d * 16 + 0x60;
            GsSortFastSprite(&sp, &gOt2[D_800972FC], 1);
            sp.x -= 12;
            n /= 10;
        }
    }
}
