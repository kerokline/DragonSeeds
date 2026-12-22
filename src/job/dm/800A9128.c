#include "common.h"

extern volatile u32 *D_800B150C;
extern volatile u32 *D_800B14E0;
extern volatile u32 *D_800B14EC;
extern char D_8009DD70[];
s32 func_8004A140(char *, ...);

/* US 0x800A9128 (JOB/DM.X) */
s32 func_800A9128(char *msg) {
    func_8004A140(D_8009DD70, msg);
    *D_800B150C = 0x80000000;
    *D_800B14E0 = 0;
    *D_800B14EC = 0;
    *D_800B14EC;
    *D_800B150C = 0x60000000;
    return 0;
}
