#include "common.h"

extern volatile u32 *gMdecStatusReg;
extern volatile u32 *gMdecInCtrlReg;
extern volatile u32 *gMdecOutCtrlReg;
extern char D_8009DD70[];
s32 func_8004A140(char *, ...);

/* US 0x800A9128 (JOB/DM.X) */
s32 Mdec_HandleTimeout(char *msg) {
    func_8004A140(D_8009DD70, msg);
    *gMdecStatusReg = 0x80000000;
    *gMdecInCtrlReg = 0;
    *gMdecOutCtrlReg = 0;
    *gMdecOutCtrlReg;
    *gMdecStatusReg = 0x60000000;
    return 0;
}
