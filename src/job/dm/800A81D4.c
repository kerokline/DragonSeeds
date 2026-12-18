#include "common.h"

void func_8001AD7C(s32, s32, s32, s32, s32);
extern s16 D_800C2758[];

/* US 0x800A81D4 (JOB/DM.X) */
void func_800A81D4(void) {
    func_8001AD7C(0xA, 0x200, 0x100, 0x2C0, 0x1F0);
    func_8001AD7C(0xB, 0x140, 0x100, 0x2C0, 0x1F1);
    D_800C2758[0x17] = 0x100;
    D_800C2758[0x27] = 0x88;
    D_800C2758[0x29] = 0;
}
