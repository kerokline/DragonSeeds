#include "common.h"
extern u8 D_800C287E;
extern void (*D_800B13C0[])(void);
/* US 0x800A8A34 (JOB/DM.X) */
void func_800A8A34(void) {
    D_800B13C0[D_800C287E]();
}
