#include "common.h"

void func_80023550(s16 arg0, s32 arg1, s32 arg2);
extern s32 gSndActive;

/* US 0x8001A7B8 */
void Snd_PlayBgm(s16 arg0) {
    func_80023550(arg0, 1, 0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}
