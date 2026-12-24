#include "common.h"
#include "ps1_addr.h"
void Mdec_StartDmaIn(u32 *, PS1_PARAM(u16, u32));
/* US 0x800A8C80 (JOB/DM.X) */
void Mdec_StartDecode(u32 *arg0, s32 arg1) {
    if (arg1 & 1) {
        *arg0 &= ~0x08000000;
    } else {
        *arg0 |= 0x08000000;
    }
    if (arg1 & 2) {
        *arg0 |= 0x02000000;
    } else {
        *arg0 &= ~0x02000000;
    }
    Mdec_StartDmaIn(arg0, *(u16 *)arg0);
}
