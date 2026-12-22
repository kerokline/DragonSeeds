#include "common.h"
void func_8002BF60(void);
void Mdec_Reset(s32);
/* US 0x800A8B1C (JOB/DM.X) */
void Mdec_Init(s32 arg0) {
    if (arg0 == 0) {
        func_8002BF60();
    }
    Mdec_Reset(arg0);
}
