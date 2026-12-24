#include "common.h"
#include "exe.h"

void SsSeqSetVol(s16 arg0, s16 arg1, s16 arg2);
void DsMix(u8 *arg0);

/* US 0x8001A9A0 */
void Snd_ApplyBgmVolume(void) {
    u8 v = gSoundOptions.unk0[1];

    SsSeqSetVol(gSeqIds[3], v, v);
    gXaVolume.val1 = 0;
    gXaVolume.val3 = 0;
    gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
    gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
    DsMix(&gXaVolume.val0);
}
