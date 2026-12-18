#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);

void func_800D6FCC(Unk24 *arg0, s32 arg1, u16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800C3DDC */
void func_800C3DDC(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        func_800D6FCC(&D_80092170[6], 0x1000000, i * 2 + 7, 0, 0, 0x2C0, 0x1F0);
        D_80092170[6].unk8 = 0x100 - i * 3 * 64;
        D_80092170[6].unkA = 0xF0;
        D_80092170[6].unk4 = i * 256 - 0xA0;
        D_80092170[6].unk6 = -0x78;
        func_80035E30(&D_80092170[6], D_8008A7D8[D_800972FC], 1);
    }
}
