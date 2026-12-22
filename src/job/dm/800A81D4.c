#include "dm.h"

void Tim_LoadEntryAt(s32, s32, s32, s32, s32);

/* US 0x800A81D4 (JOB/DM.X) */
void Prologue_LoadPicture2(void) {
    Tim_LoadEntryAt(0xA, 0x200, 0x100, 0x2C0, 0x1F0);
    Tim_LoadEntryAt(0xB, 0x140, 0x100, 0x2C0, 0x1F1);
    gPrologueSprites[1].unkA = 0x100;
    gPrologueSprites[2].unk6 = 0x88;
    gPrologueSprites[2].unkA = 0;
}
