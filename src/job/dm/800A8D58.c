#include "common.h"
s32 Mdec_WaitOut(void);
u32 Mdec_GetStatus(void);
/* US 0x800A8D58 (JOB/DM.X) */
s32 Mdec_SyncOut(s32 arg0) {
    s32 ret;

    if (arg0 == 0) {
        ret = Mdec_WaitOut();
    } else {
        ret = (Mdec_GetStatus() >> 24) & 1;
    }
    return ret;
}
