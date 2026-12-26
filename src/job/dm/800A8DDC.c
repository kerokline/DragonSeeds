#include "common.h"

extern volatile u32 *gMdecStatusReg;
extern volatile u32 *gMdecInCtrlReg;
extern volatile u32 *gMdecOutCtrlReg;
extern char gMdecResetErrorFormat[];
extern s32 gMdecQuantPacket[];
extern s32 gMdecScalePacket[];
void printf(char *, ...);
void Mdec_StartDmaIn(s32 *, s32);

/* US 0x800A8DDC (JOB/DM.X) */
void Mdec_Reset(s32 mode) {
    switch (mode) {
    case 0:
        *gMdecStatusReg = 0x80000000;
        *gMdecInCtrlReg = 0;
        *gMdecOutCtrlReg = 0;
        *gMdecStatusReg = 0x60000000;
        Mdec_StartDmaIn(gMdecQuantPacket, 0x20);
        Mdec_StartDmaIn(gMdecScalePacket, 0x20);
        break;
    case 1:
        *gMdecStatusReg = 0x80000000;
        *gMdecInCtrlReg = 0;
        *gMdecOutCtrlReg = 0;
        *gMdecOutCtrlReg;
        *gMdecStatusReg = 0x60000000;
        break;
    default:
        printf(gMdecResetErrorFormat, mode);
        break;
    }
}
