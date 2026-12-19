#include "common.h"

extern volatile u32 *D_800B14EC;
extern char D_8009DD60[];
s32 func_800A9128(char *);

/* US 0x800A907C (JOB/DM.X) */
s32 func_800A907C(void) {
    volatile s32 cnt = 0x100000;

    while (*D_800B14EC & 0x1000000) {
        if (--cnt == -1) {
            func_800A9128(D_8009DD60);
            return -1;
        }
    }
    return 0;
}
