#include "common.h"
#include "exe.h"

void SsVoKeyOff(s32 arg0, s32 arg1);

/* US 0x8001A760 */
void Snd_StopSe(s32 arg0) {
    SsVoKeyOff(D_80051954[arg0].a, D_80051954[arg0].b);
}
