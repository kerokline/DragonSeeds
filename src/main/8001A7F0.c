#include "common.h"
#include "exe.h"

void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2);
void SsSeqPause(s16 arg0);

/* US 0x8001A7F0 */
void Snd_PauseBgm(s16 arg0) {
#ifndef VERSION_JP
    SsSeqSetVol(D_800922E8[3], 0, 0);
#endif
    SsSeqPause(arg0);
#ifndef VERSION_JP
    gSndActive &= 1;
#endif
}
