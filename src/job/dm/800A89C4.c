#include "common.h"

s32 func_8002CBEC(s32, void *, s32);
void func_8002BD50(s32);
s32 func_8002FBA0(s32);

/* US 0x800A89C4 (JOB/DM.X) */
void Movie_StartRead(void *arg0) {
    u8 buf[8];

    buf[0] = 0x80;
    do {
        while (func_8002CBEC(2, arg0, 0) == 0) {
        }
        while (func_8002CBEC(0xE, buf, 0) == 0) {
        }
        func_8002BD50(3);
    } while (func_8002FBA0(0x1C0) == 0);
}
