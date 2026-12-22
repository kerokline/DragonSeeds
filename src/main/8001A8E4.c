#include "common.h"

void func_80025480(s16 arg0, u8 arg1, u8 arg2);
void func_8002370C(s16 arg0);
extern u8 D_8008A719;
extern s16 D_800922EE;
extern s32 gSndActive;

/* US 0x8001A8E4 */
void Snd_ResumeBgm(s16 arg0) {
    u8 t = D_8008A719;

    func_80025480(D_800922EE, t, t);
    func_8002370C(arg0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}
