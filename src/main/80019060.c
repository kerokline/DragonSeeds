#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Unk8008A718;

void func_800330D0(u8 *arg0);
void func_80031460(s32 arg0, u8 *arg1, s32 arg2, s32 arg3);
extern Unk8008A718 gSoundOptions;
extern u8 D_800937C4[4];
extern u8 D_8005AC40[];
extern s32 gSndActive;

/* US 0x80019060 */
void Snd_ResumeXa(void) {
    D_800937C4[1] = 0;
    D_800937C4[3] = 0;
    D_800937C4[0] = gSoundOptions.unk1 * 90 / 127;
    D_800937C4[2] = gSoundOptions.unk1 * 90 / 127;
    func_800330D0(D_800937C4);
    D_8005AC40[0] = 0xC8;
    func_80031460(0x1B, D_8005AC40, 0, -1);
#ifndef VERSION_JP
    gSndActive |= 1; /* JP does not set this flag. */
#endif
}
