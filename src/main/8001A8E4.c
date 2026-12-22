#include "common.h"

void SsSeqSetVol(s16 arg0, u8 arg1, u8 arg2);
void SsSeqReplay(s16 arg0);
extern u8 D_8008A719;
extern s16 D_800922EE;
extern s32 gSndActive;

/* US 0x8001A8E4 */
void Snd_ResumeBgm(s16 arg0) {
    u8 t = D_8008A719;

    SsSeqSetVol(D_800922EE, t, t);
    SsSeqReplay(arg0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}
