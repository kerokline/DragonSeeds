#include "dm.h"

void Tim_LoadEntryAt(s32, s32, s32, s32, s32);

/* US 0x800A8154 (JOB/DM.X) */
void Prologue_LoadPicture1(void) {
    Tim_LoadEntryAt(7, 0x1C0, 0x100, 0x2C0, 0x1F2);
    Tim_LoadEntryAt(8, 0x140, 0x178, 0x2C0, 0x1F1);
    Tim_LoadEntryAt(9, 0x140, 0x100, 0x2C0, 0x1F0);
    gPrologueZoom = 0xA00;
    gPrologueFrontY = 8;
}
