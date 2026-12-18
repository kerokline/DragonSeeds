#include "common.h"
extern volatile u32 *D_800B1510;
extern volatile u32 *D_800B14EC;
extern volatile u32 *D_800B14E4;
extern volatile u32 *D_800B14E8;
s32 func_800A907C(void);
/* US 0x800A8F5C (JOB/DM.X) */
void func_800A8F5C(u32 arg0, u32 arg1) {
    func_800A907C();
    *D_800B1510 |= 0x88;
    *D_800B14EC = 0;
    *D_800B14E4 = arg0;
    *D_800B14E8 = ((arg1 >> 5) << 16) | 0x20;
    *D_800B14EC = 0x1000200;
}
