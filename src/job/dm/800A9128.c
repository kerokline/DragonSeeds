#include "common.h"

extern volatile u32 *gMdecStatusReg;
extern volatile u32 *gMdecInCtrlReg;
extern volatile u32 *gMdecOutCtrlReg;
extern char gMdecTimeoutFormat[];
s32 printf(char *, ...);

/* US 0x800A9128 (JOB/DM.X) */
s32 Mdec_HandleTimeout(char *msg) {
    printf(gMdecTimeoutFormat, msg);
    *gMdecStatusReg = 0x80000000;
    *gMdecInCtrlReg = 0;
    *gMdecOutCtrlReg = 0;
    *gMdecOutCtrlReg;
    *gMdecStatusReg = 0x60000000;
    return 0;
}
