#include "common.h"

extern u8 D_80084670[][130];

/* US 0x800BFCF8 */
void func_800BFCF8(s32 arg0) {
    /* The bound is a local: cse cannot carry its value into the loop, so
       the loop keeps it in a register and is not reversed. */
    s32 n = 0x82;
    s32 i;
    u8 *p = D_80084670[arg0];

    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
}
