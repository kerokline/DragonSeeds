#include "common.h"

void SsSeqSetVol(s16 arg0, s32 arg1, s32 arg2);
void SsSeqPause(s16 arg0);
extern s16 D_800922EE;
extern s32 gSndActive;

/* US 0x8001A7F0 */
void Snd_StopBgm(s16 arg0) {
#ifndef VERSION_JP
    SsSeqSetVol(D_800922EE, 0, 0);
#endif
    SsSeqPause(arg0);
#ifndef VERSION_JP
    gSndActive &= 1;
#endif
}
