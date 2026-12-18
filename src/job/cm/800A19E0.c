#include "common.h"

extern s32 D_800A8418[];
extern s32 D_800A8424[];
extern char D_8009D7C0[];
extern char D_8009D7C8[];

void func_8004A140(char *fmt, s32 arg1);

/* US 0x800A19E0 (JOB/CM.X) */
s32 func_800A19E0(s32 arg0, s32 arg1) {
    s32 n;
    s32 i;

    n = 0;
    if (arg0 == 0) {
        for (i = 1; i < 3; i++) {
            if (arg1 >= D_800A8418[i]) {
                n++;
            }
        }
        func_8004A140(D_8009D7C0, n);
    } else {
        for (i = 1; i < 3; i++) {
            if (arg1 >= D_800A8424[i]) {
                n++;
            }
        }
        func_8004A140(D_8009D7C8, n);
    }
    return n;
}
