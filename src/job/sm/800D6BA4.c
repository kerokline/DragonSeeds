#include "sm.h"
#include "800D6FCC.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800D6BA4 */
void func_800D6BA4(s32 arg0, s16 arg1, s16 arg2, u8 arg3) {
    Unk24 sp;
    s32 d;

    func_800D6FCC(&sp, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    sp.unk8 = 8;
    sp.unkA = 0x10;
    sp.unk4 = arg1;
    sp.unk6 = arg2;
    sp.unk14 = sp.unk15 = sp.unk16 = arg3;
    while (arg0 != 0) {
        d = arg0 % 10;
        sp.unkE = (d % 5) * 8 - 0x28;
        sp.unkF = (d / 5) * 16;
        func_80035E30(&sp, D_8008A7D8[D_800972FC], 0);
        sp.unk4 -= 8;
        arg0 /= 10;
    }
}
