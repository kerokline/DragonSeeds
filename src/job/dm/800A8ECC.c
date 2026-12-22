#include "common.h"
extern volatile u32 *gDmaEnableReg;
extern volatile u32 *gMdecInAddrReg;
extern volatile u32 *gMdecInCountReg;
extern volatile u32 *gMdecCommandReg;
extern volatile u32 *gMdecInCtrlReg;
s32 Mdec_WaitIn(void);
/* US 0x800A8ECC (JOB/DM.X) */
void Mdec_StartDmaIn(u32 *arg0, u32 arg1) {
    Mdec_WaitIn();
    *gDmaEnableReg |= 0x88;
    *gMdecInAddrReg = (u32)(arg0 + 1);
    *gMdecInCountReg = ((arg1 >> 5) << 16) | 0x20;
    *gMdecCommandReg = *arg0;
    *gMdecInCtrlReg = 0x1000201;
}
