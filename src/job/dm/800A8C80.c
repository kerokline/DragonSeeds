#include "common.h"
void func_800A8ECC(u32 *, u16);
/* US 0x800A8C80 (JOB/DM.X) */
void func_800A8C80(u32 *arg0, s32 arg1) {
    if (arg1 & 1) {
        *arg0 &= ~0x08000000;
    } else {
        *arg0 |= 0x08000000;
    }
    if (arg1 & 2) {
        *arg0 |= 0x02000000;
    } else {
        *arg0 &= ~0x02000000;
    }
    func_800A8ECC(arg0, *(u16 *)arg0);
}
