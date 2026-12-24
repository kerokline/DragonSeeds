#include "common.h"
#include "exe.h"

/* Functions in the US exe. */
void DsMix(u8 *arg0);
void DsCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void DsFlush(void);

/* US 0x8001A938 */
void Snd_StopXa(void) {
    gXaVolume.val0 = 0;
    gXaVolume.val1 = 0;
    gXaVolume.val2 = 0;
    gXaVolume.val3 = 0;
    DsMix(&gXaVolume.val0);
    D_8005AC40[0] = 0xC8;
    DsCommand(9, D_8005AC40, 0, -1);
    DsFlush();
#ifndef VERSION_JP
    gSndActive &= 2;
#endif
}
