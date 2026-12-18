#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80016AE0(s32 arg0, s32 arg1, s32 arg2);

extern u8 D_80084672;
extern s32 D_80160008;
extern s32 D_8016000C;

/* US 0x800DB65C */
void func_800DB65C(void) {
    s32 *p = (s32 *)0x80160004;

    switch (D_80084672) {
    case 0:
        func_80016AE0(*p + 0x80160000, 0x80120000, 0);
        break;
    case 1:
        func_80016AE0(D_80160008 + 0x80160000, 0x80120000, 0);
        break;
    case 2:
        func_80016AE0(D_8016000C + 0x80160000, 0x80120000, 0);
        break;
    }
}
