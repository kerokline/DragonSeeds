#include "common.h"

void func_80025480(s16 arg0, u8 arg1, u8 arg2);
void func_8002370C(s16 arg0);
extern u8 D_8008A719;
extern s16 D_800922EE;
extern s32 D_800884DC;

/* US 0x8001A8E4 */
void func_8001A8E4(s16 arg0) {
    u8 t = D_8008A719;

    func_80025480(D_800922EE, t, t);
    func_8002370C(arg0);
#ifndef VERSION_JP
    D_800884DC |= 2;
#endif
}
