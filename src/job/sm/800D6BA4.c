#include "sm.h"
#include "800D6FCC.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D6BA4 */
void Breed_DrawNumber(s32 arg0, s16 arg1, s16 arg2, u8 arg3) {
    Unk24 sp;
    s32 d;

    func_800D6FCC(&sp, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    sp.w = 8;
    sp.h = 0x10;
    sp.x = arg1;
    sp.y = arg2;
    sp.r = sp.g = sp.b = arg3;
    while (arg0 != 0) {
        d = arg0 % 10;
        sp.u = (d % 5) * 8 - 0x28;
        sp.v = (d / 5) * 16;
        GsSortFastSprite(&sp, &gOt3[D_800972FC], 0);
        sp.x -= 8;
        arg0 /= 10;
    }
}
