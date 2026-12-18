#include "sm.h"
#include "800D6FCC.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800D70C4 */
void func_800D70C4(s16 arg0) {
    Unk24 sp;

    func_800D6FCC(&sp, 0, 0x1C, 0xB8, 0xA0, 0x380, 0x1E4);
    sp.unk8 = 0x38;
    sp.unkA = arg0 * 16;
    sp.unk4 = -0x90;
    sp.unk6 = 2;
    func_80035E30(&sp, D_8008A7D8[D_800972FC], 0);
}
