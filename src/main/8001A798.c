#include "common.h"

void SsUtAllKeyOff(s32 arg0);

/* US 0x8001A798 */
void Snd_StopAllVoices(void) {
    SsUtAllKeyOff(0);
}
