#include "common.h"
void DMACallback(s32, s32);
/* US 0x800A8D94 (JOB/DM.X) */
void Mdec_SetInCallback(s32 arg0) {
    DMACallback(0, arg0);
}
