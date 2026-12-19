#include "sm.h"

void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];

/* US 0x800BCA04 */
void func_800BCA04(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 v;
    s32 last;
    s32 count;

    /* REFACTOR(count): the copies of arg3 and arg1 give them new pseudos, so
     * that global allocation puts them in s4 and s5 ahead of the hoisted
     * table addresses, as in retail. */
    last = arg3;
    count = arg1;

    for (i = 0; i < count; i++) {
        v = 0;
        if (i <= last) {
            v = (last - i) << 9;
            if (v >= 0x1000) {
                v = 0x1000;
            }
        }
        D_80092170[3].unk1E = v;
        D_80092170[2].unk1E = v;
        D_80092170[2].unkE = arg0[0];
        D_80092170[2].unkF = arg0[2];
        D_80092170[2].unk4 = -0x8C;
        D_80092170[2].unk6 = i * 0x18 - 0x54;
        func_80035610(&D_80092170[2], D_8008A7B0[D_800972FC], 0);
        if (arg2 == i) {
            D_80092170[3].unk12 = 0x1E7;
        } else {
            D_80092170[3].unk12 = 0x1E6;
        }
        D_80092170[3].unk6 = i * 0x18 - 0x54;
        D_80092170[3].unk4 = -0x90;
        func_80035610(&D_80092170[3], D_8008A7B0[D_800972FC], 0);
        arg0 += 4;
    }
}
