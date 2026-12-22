#include "common.h"
void Mdec_StartDmaOut(s32, s32);
/* US 0x800A8CFC (JOB/DM.X) */
void Mdec_ReceiveImage(s32 arg0, s32 arg1) {
    Mdec_StartDmaOut(arg0, arg1);
}
