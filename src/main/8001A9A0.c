#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Unk8008A718;

void func_80025480(s16 arg0, u8 arg1, u8 arg2);
void func_800330D0(u8 *arg0);
extern Unk8008A718 gSoundOptions;
extern s16 D_800922EE;
extern u8 D_800937C4[4];

/* US 0x8001A9A0 */
void Snd_ApplyBgmVolume(void) {
    u8 v = gSoundOptions.unk1;

    func_80025480(D_800922EE, v, v);
    D_800937C4[1] = 0;
    D_800937C4[3] = 0;
    D_800937C4[0] = gSoundOptions.unk1 * 90 / 127;
    D_800937C4[2] = gSoundOptions.unk1 * 90 / 127;
    func_800330D0(D_800937C4);
}
