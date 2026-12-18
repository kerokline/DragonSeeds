#include "common.h"

extern s32 D_800A8B50[][9];

/* US 0x800A6154 (JOB/TM.X) */
void func_800A6154(s32 arg0) {
    D_800A8B50[arg0][0] = 0;
}
