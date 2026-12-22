#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

void SsVoKeyOff(s32 arg0, s32 arg1);
void SsVoKeyOn(s32 arg0, s32 arg1, u16 arg2, u16 arg3);
extern Pair D_80051954[];
extern u8 D_8008A71A;

/* US 0x8001A6DC */
void Snd_PlaySe(s32 arg0) {
    u16 vol;

    vol = D_8008A71A * 36 / 127;
    SsVoKeyOff(D_80051954[arg0].unk0, D_80051954[arg0].unk4);
    SsVoKeyOn(D_80051954[arg0].unk0, D_80051954[arg0].unk4, vol, vol);
}
