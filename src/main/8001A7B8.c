#include "common.h"

void func_80023550(s16 arg0, s32 arg1, s32 arg2);
extern s32 D_800884DC;

/* US 0x8001A7B8 */
void func_8001A7B8(s16 arg0) {
    func_80023550(arg0, 1, 0);
#ifndef VERSION_JP
    D_800884DC |= 2;
#endif
}
