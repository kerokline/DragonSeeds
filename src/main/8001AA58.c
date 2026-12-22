#include "common.h"

void SsSetStereo(void);
void SsSetMono(void);
extern u8 D_8008A71B;

/* US 0x8001AA58 */
void Snd_ApplyOutputMode(void) {
    if (D_8008A71B == 0) {
        SsSetStereo();
    } else {
        SsSetMono();
    }
}
