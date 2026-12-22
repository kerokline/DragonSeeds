#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_800330D0(u8 *arg0);
void func_80031460(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_80031C78(void);

extern u8 D_800937C4[4];
extern u8 D_8005AC40[];
extern s32 gSndActive;

/* US 0x8001A938 */
void Snd_StopXa(void) {
    D_800937C4[0] = 0;
    D_800937C4[1] = 0;
    D_800937C4[2] = 0;
    D_800937C4[3] = 0;
    func_800330D0(D_800937C4);
    D_8005AC40[0] = 0xC8;
    func_80031460(9, D_8005AC40, 0, -1);
    func_80031C78();
#ifndef VERSION_JP
    gSndActive &= 2;
#endif
}
