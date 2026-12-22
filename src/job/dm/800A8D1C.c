#include "common.h"
s32 Mdec_WaitIn(void);
u32 Mdec_GetStatus(void);
/* US 0x800A8D1C (JOB/DM.X) */
s32 Mdec_SyncIn(s32 arg0) {
    s32 ret;

    if (arg0 == 0) {
        ret = Mdec_WaitIn();
    } else {
        ret = (Mdec_GetStatus() >> 29) & 1;
    }
    return ret;
}
