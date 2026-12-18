#include "common.h"
extern s32 D_800C2658[];
/* US 0x800A6FA8 (JOB/DM.X) */
void func_800A6FA8(void) {
    D_800C2658[0] = 0;
    D_800C2658[4] = 0;
    D_800C2658[1] = 0;
    D_800C2658[2] = 0;
    D_800C2658[3] = 0;
    D_800C2658[6] = 0;
    D_800C2658[7] = 0;
    D_800C2658[8] = 0x40;
}
