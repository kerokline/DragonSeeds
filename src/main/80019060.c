#include "common.h"
#include "exe.h"

void DsMix(u8 *arg0);
void DsCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);

/* US 0x80019060 */
void Snd_ResumeXa(void) {
    gXaVolume.val1 = 0;
    gXaVolume.val3 = 0;
    gXaVolume.val0 = gSoundOptions.unk0[1] * 90 / 127;
    gXaVolume.val2 = gSoundOptions.unk0[1] * 90 / 127;
    DsMix(&gXaVolume.val0);
    D_8005AC40[0] = 0xC8;
    DsCommand(0x1B, D_8005AC40, 0, -1);
#ifndef VERSION_JP
    gSndActive |= 1; /* JP does not set this flag. */
#endif
}
