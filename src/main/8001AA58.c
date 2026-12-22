#include "common.h"
#include "exe.h"

void SsSetStereo(void);
void SsSetMono(void);

/* US 0x8001AA58 */
void Snd_ApplyOutputMode(void) {
    if (gSoundOptions.unk0[3] == 0) {
        SsSetStereo();
    } else {
        SsSetMono();
    }
}
