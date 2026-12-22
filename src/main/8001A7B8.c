#include "common.h"

void SsSeqPlay(s16 arg0, s32 arg1, s32 arg2);
extern s32 gSndActive;

/* US 0x8001A7B8 */
void Snd_PlayBgm(s16 arg0) {
    SsSeqPlay(arg0, 1, 0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}
