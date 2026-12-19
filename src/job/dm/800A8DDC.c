#include "common.h"

extern volatile u32 *D_800B150C;
extern volatile u32 *D_800B14E0;
extern volatile u32 *D_800B14EC;
extern char D_8009DD34[];
extern s32 D_800B13C8[];
extern s32 D_800B144C[];
void func_8004A140(char *, ...);
void func_800A8ECC(s32 *, s32);

/* US 0x800A8DDC (JOB/DM.X) */
void func_800A8DDC(s32 mode) {
    switch (mode) {
    case 0:
        *D_800B150C = 0x80000000;
        *D_800B14E0 = 0;
        *D_800B14EC = 0;
        *D_800B150C = 0x60000000;
        func_800A8ECC(D_800B13C8, 0x20);
        func_800A8ECC(D_800B144C, 0x20);
        break;
    case 1:
        *D_800B150C = 0x80000000;
        *D_800B14E0 = 0;
        *D_800B14EC = 0;
        *D_800B14EC;
        *D_800B150C = 0x60000000;
        break;
    default:
        func_8004A140(D_8009DD34, mode);
        break;
    }
}
