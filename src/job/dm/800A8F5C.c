#include "common.h"
extern volatile u32 *gDmaEnableReg;
extern volatile u32 *gMdecOutCtrlReg;
extern volatile u32 *gMdecOutAddrReg;
extern volatile u32 *gMdecOutCountReg;
s32 Mdec_WaitOut(void);
/* US 0x800A8F5C (JOB/DM.X) */
void Mdec_StartDmaOut(u32 arg0, u32 arg1) {
    Mdec_WaitOut();
    *gDmaEnableReg |= 0x88;
    *gMdecOutCtrlReg = 0;
    *gMdecOutAddrReg = arg0;
    *gMdecOutCountReg = ((arg1 >> 5) << 16) | 0x20;
    *gMdecOutCtrlReg = 0x1000200;
}
