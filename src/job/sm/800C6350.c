#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800168F4(void *arg0, void *arg1);

extern u8 D_8009E0E4[];
extern u8 D_800F8926;

/* US 0x800C6350 */
void func_800C6350(void) {
    func_80014A68(0x10000, 0x20, 0x50000000, 0);
    func_800168F4(D_8009E0E4, (void *)0x80160000);
    D_800F8926 = 0;
}
