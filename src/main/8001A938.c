#include "common.h"

/* Functions in the US exe that are not named yet. */
void DsMix(u8 *arg0);
void DsCommand(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void DsFlush(void);

extern u8 D_800937C4[4];
extern u8 D_8005AC40[];
extern s32 gSndActive;

/* US 0x8001A938 */
void Snd_StopXa(void) {
    D_800937C4[0] = 0;
    D_800937C4[1] = 0;
    D_800937C4[2] = 0;
    D_800937C4[3] = 0;
    DsMix(D_800937C4);
    D_8005AC40[0] = 0xC8;
    DsCommand(9, D_8005AC40, 0, -1);
    DsFlush();
#ifndef VERSION_JP
    gSndActive &= 2;
#endif
}
