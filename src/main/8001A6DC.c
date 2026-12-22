#include "common.h"
#include "exe.h"

void SsVoKeyOff(s32 arg0, s32 arg1);
void SsVoKeyOn(s32 arg0, s32 arg1, u16 arg2, u16 arg3);

/* US 0x8001A6DC */
void Snd_PlaySe(s32 arg0) {
    u16 vol;

    vol = gSoundOptions.unk0[2] * 36 / 127;
    SsVoKeyOff(D_80051954[arg0].a, D_80051954[arg0].b);
    SsVoKeyOn(D_80051954[arg0].a, D_80051954[arg0].b, vol, vol);
}
