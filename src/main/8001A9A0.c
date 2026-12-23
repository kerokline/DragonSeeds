#include "common.h"
#include "exe.h"

void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2);
void DsMix(u8 *arg0);

/* US 0x8001A9A0 */
void Snd_ApplyBgmVolume(void) {
    u8 v = gSoundOptions.unk0[1];

    SsSeqSetVol(D_800922E8[3], v, v);
    D_800937C4.val1 = 0;
    D_800937C4.val3 = 0;
    D_800937C4.val0 = gSoundOptions.unk0[1] * 90 / 127;
    D_800937C4.val2 = gSoundOptions.unk0[1] * 90 / 127;
    DsMix(&D_800937C4.val0);
}
