#include "common.h"
void ResetCallback(void);
void Mdec_Reset(s32);
/* US 0x800A8B1C (JOB/DM.X) */
void Mdec_Init(s32 arg0) {
    if (arg0 == 0) {
        ResetCallback();
    }
    Mdec_Reset(arg0);
}
