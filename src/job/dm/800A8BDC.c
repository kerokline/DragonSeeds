#include "common.h"
extern u32 D_800B13C8[];
extern u32 D_800B13CC[];
extern u32 D_800B140C[];
extern u32 D_800B144C[];
void func_800A8ECC(u32 *, u32);
/* US 0x800A8BDC (JOB/DM.X) */
u32 *func_800A8BDC(u32 *arg0) {
    u32 *src;
    u32 *dst;
    s32 i;

    src = arg0;
    dst = D_800B13CC;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = D_800B140C;
    src = arg0 + 16;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    func_800A8ECC(D_800B13C8, 0x20);
    func_800A8ECC(D_800B144C, 0x20);
    return arg0;
}
