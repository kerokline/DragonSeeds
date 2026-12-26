#include "common.h"

extern volatile u32 *gMdecStatusReg;
extern char gMdecInSyncName[];
s32 Mdec_HandleTimeout(char *);

/* US 0x800A8FE8 (JOB/DM.X) */
s32 Mdec_WaitIn(void) {
    volatile s32 cnt = 0x100000;

    while (*gMdecStatusReg & 0x20000000) {
        if (--cnt == -1) {
            Mdec_HandleTimeout(gMdecInSyncName);
            return -1;
        }
    }
    return 0;
}
