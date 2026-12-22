#include "common.h"
void DMACallback(s32, s32);
/* US 0x800A8DB8 (JOB/DM.X) */
void Mdec_SetOutCallback(s32 arg0) {
    DMACallback(1, arg0);
}
