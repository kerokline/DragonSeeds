#include "common.h"

void func_8001AD7C(s32, s32, s32, s32, s32);
extern s16 D_800C280C;
extern s16 D_800C280E;

/* US 0x800A8154 (JOB/DM.X) */
void func_800A8154(void) {
    func_8001AD7C(7, 0x1C0, 0x100, 0x2C0, 0x1F2);
    func_8001AD7C(8, 0x140, 0x178, 0x2C0, 0x1F1);
    func_8001AD7C(9, 0x140, 0x100, 0x2C0, 0x1F0);
    D_800C280E = 0xA00;
    D_800C280C = 8;
}
