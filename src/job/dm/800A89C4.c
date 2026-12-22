#include "common.h"

s32 CdControl(s32, void *, s32);
void VSync(s32);
s32 CdRead2(s32);

/* US 0x800A89C4 (JOB/DM.X) */
void Movie_StartRead(void *arg0) {
    u8 buf[8];

    buf[0] = 0x80;
    do {
        while (CdControl(2, arg0, 0) == 0) {
        }
        while (CdControl(0xE, buf, 0) == 0) {
        }
        VSync(3);
    } while (CdRead2(0x1C0) == 0);
}
