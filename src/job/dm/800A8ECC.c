#include "common.h"
extern volatile u32 *D_800B1510;
extern volatile u32 *D_800B14D8;
extern volatile u32 *D_800B14DC;
extern volatile u32 *D_800B1508;
extern volatile u32 *D_800B14E0;
s32 func_800A8FE8(void);
/* US 0x800A8ECC (JOB/DM.X) */
void func_800A8ECC(u32 *arg0, u32 arg1) {
    func_800A8FE8();
    *D_800B1510 |= 0x88;
    *D_800B14D8 = (u32)(arg0 + 1);
    *D_800B14DC = ((arg1 >> 5) << 16) | 0x20;
    *D_800B1508 = *arg0;
    *D_800B14E0 = 0x1000201;
}
