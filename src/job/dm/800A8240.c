#include "common.h"
void Tim_LoadEntryAt(s32, s32, s32, s32, s32);
/* US 0x800A8240 (JOB/DM.X) */
void Prologue_LoadPicture3(void) {
    Tim_LoadEntryAt(0xC, 0x140, 0x100, 0x2C0, 0x1F0);
}
