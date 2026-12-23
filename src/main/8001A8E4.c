#include "common.h"
#include "exe.h"

void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2);
void SsSeqReplay(s16 arg0);

/* US 0x8001A8E4 */
void Snd_ResumeBgm(s16 arg0) {
    u8 t = gSoundOptions.unk0[1];

    SsSeqSetVol(D_800922E8[3], t, t);
    SsSeqReplay(arg0);
#ifndef VERSION_JP
    gSndActive |= 2;
#endif
}
