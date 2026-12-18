#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800C6134 */
void func_800C6134(s32 arg0, s32 arg1, s32 arg2) {
    s32 n = arg0;
    Unk24 sp;
    s32 d;

    if (n >= 1000) {
        n = 999;
    }
    func_800D6FCC(&sp, 0, 0x1D, 0, 0, 0x380, 0x1E5);
    sp.unk4 = arg1 - 0xA0;
    sp.unk6 = arg2 - 0x78;
    sp.unk8 = 0x10;
    sp.unkA = 0x18;
    if (n == 0) {
        sp.unkE = 0x60;
        sp.unkF = 0x60;
        func_80035E30(&sp, D_8008A7B0[D_800972FC], 1);
    } else {
        while (n != 0) {
            d = n % 10;
            sp.unkF = 0x60;
            sp.unkE = d * 16 + 0x60;
            func_80035E30(&sp, D_8008A7B0[D_800972FC], 1);
            sp.unk4 -= 12;
            n /= 10;
        }
    }
}
