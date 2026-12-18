#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800C3EE0 */
void func_800C3EE0(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    Unk24 sp;
    s32 d;

    func_800D6FCC(&sp, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    sp.unk4 = arg1 - 0xA0;
    sp.unk6 = arg2 - 0x78;
    sp.unk8 = 8;
    sp.unk14 = sp.unk15 = sp.unk16 = arg3;
    sp.unkA = 0x10;
    if (arg0 == 0) {
        sp.unkE = 0xD8;
        sp.unkF = 0x20;
        func_80035E30(&sp, D_8008A7B0[D_800972FC], 1);
    } else {
        while (arg0 != 0) {
            d = arg0 % 10;
            if (d < 5) {
                sp.unkE = d * 8 - 0x28;
                sp.unkF = 0x20;
            } else {
                sp.unkE = d * 8 - 0x50;
                sp.unkF = 0x30;
            }
            func_80035E30(&sp, D_8008A7B0[D_800972FC], 1);
            sp.unk4 -= 8;
            arg0 /= 10;
        }
    }
}
