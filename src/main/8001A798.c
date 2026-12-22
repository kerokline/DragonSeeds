#include "common.h"

void func_80025840(s32 arg0);

/* US 0x8001A798 */
void Snd_StopAllVoices(void) {
    func_80025840(0);
}
