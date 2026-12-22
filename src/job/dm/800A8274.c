#include "common.h"

void Tim_LoadEntryAt(s32, s32, s32, s32, s32);
extern s16 gPrologueSprites[];

/* US 0x800A8274 (JOB/DM.X) */
void Prologue_LoadPicture4(void) {
    Tim_LoadEntryAt(0xD, 0x140, 0x100, 0x2C0, 0x1F0);
    Tim_LoadEntryAt(0xE, 0x200, 0x100, 0x2C0, 0x1F1);
    gPrologueSprites[0x17] = 0x100;
    gPrologueSprites[0x27] = 0x88;
    gPrologueSprites[0x29] = 0;
}
