#include "common.h"

extern s32 *gMdecStatusReg;

/* US 0x800A9110 (JOB/DM.X) */
s32 Mdec_GetStatus(void) {
    return *gMdecStatusReg;
}
