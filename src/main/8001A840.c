#include "common.h"

void func_8001FD14(s16 arg0, u8 arg1, s32 arg2);
void func_8001FB50(s16 arg0, u8 arg1, s32 arg2);
extern s32 D_800884DC;
extern u8 D_8008A719;

/* US 0x8001A840 */
void func_8001A840(s32 mode, s16 id, s32 unused, s32 arg3) {
    s32 v = D_8008A719;

    if (mode == 1) {
        func_8001FD14(id, v, arg3);
#ifndef VERSION_JP
        D_800884DC &= 1; /* JP does not keep these flags. */
#endif
    }
    if (mode == 0) {
        func_8001FB50(id, v, arg3);
#ifndef VERSION_JP
        D_800884DC |= 2; /* JP does not keep these flags. */
#endif
    }
}
