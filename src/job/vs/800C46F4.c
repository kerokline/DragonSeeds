#include "common.h"

void Pad_SetVibration(s32 arg0, s32 arg1, s32 arg2);

/* US 0x800C46F4 */
void Battle_PadPause(void) {
    Pad_SetVibration(0, 0, 0);
    Pad_SetVibration(0, 1, 0);
    Pad_SetVibration(1, 0, 0);
    Pad_SetVibration(1, 1, 0);
}
