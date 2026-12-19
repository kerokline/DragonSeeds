#include "common.h"

extern volatile u32 *D_800B150C;
extern char D_8009DD50[];
s32 func_800A9128(char *);

/* US 0x800A8FE8 (JOB/DM.X) */
s32 func_800A8FE8(void) {
    volatile s32 cnt = 0x100000;

    while (*D_800B150C & 0x20000000) {
        if (--cnt == -1) {
            func_800A9128(D_8009DD50);
            return -1;
        }
    }
    return 0;
}
