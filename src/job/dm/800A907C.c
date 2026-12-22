#include "common.h"

extern volatile u32 *gMdecOutCtrlReg;
extern char D_8009DD60[];
s32 Mdec_HandleTimeout(char *);

/* US 0x800A907C (JOB/DM.X) */
s32 Mdec_WaitOut(void) {
    volatile s32 cnt = 0x100000;

    while (*gMdecOutCtrlReg & 0x1000000) {
        if (--cnt == -1) {
            Mdec_HandleTimeout(D_8009DD60);
            return -1;
        }
    }
    return 0;
}
