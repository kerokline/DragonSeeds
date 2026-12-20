/* DM 0x800A9128 near miss: 8 diffs with gcc-2.8.1 -mno-split-addresses -fno-delayed-branch (11 with nosplit alone, 11 with REORDER settings). First diff: retail sets v0=0 before the dead read of *D_800B14EC, so the read uses v1/a0; ours sets v0 at the end. Epilogue (lw ra; addiu sp; jr ra; nop) matches only with -fno-delayed-branch. */
#include "common.h"

extern volatile u32 *D_800B150C;
extern volatile u32 *D_800B14E0;
extern volatile u32 *D_800B14EC;
extern char D_8009DD70[];
void func_8004A140(char *, char *);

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
