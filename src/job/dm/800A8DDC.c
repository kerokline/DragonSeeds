#include "common.h"

extern volatile u32 *gMdecStatusReg;
extern volatile u32 *gMdecInCtrlReg;
extern volatile u32 *gMdecOutCtrlReg;
extern char D_8009DD34[];
extern s32 D_800B13C8[];
extern s32 D_800B144C[];
void func_8004A140(char *, ...);
void Mdec_StartDmaIn(s32 *, s32);

/* US 0x800A8DDC (JOB/DM.X) */
void Mdec_Reset(s32 mode) {
    switch (mode) {
    case 0:
        *gMdecStatusReg = 0x80000000;
        *gMdecInCtrlReg = 0;
        *gMdecOutCtrlReg = 0;
        *gMdecStatusReg = 0x60000000;
        Mdec_StartDmaIn(D_800B13C8, 0x20);
        Mdec_StartDmaIn(D_800B144C, 0x20);
        break;
    case 1:
        *gMdecStatusReg = 0x80000000;
        *gMdecInCtrlReg = 0;
        *gMdecOutCtrlReg = 0;
        *gMdecOutCtrlReg;
        *gMdecStatusReg = 0x60000000;
        break;
    default:
        func_8004A140(D_8009DD34, mode);
        break;
    }
}
