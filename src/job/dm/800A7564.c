#include "common.h"

void Tim_LoadEntryAt(s32, s32, s32, s32, s32);
extern s16 gPrologueRowY[];
extern s16 gPrologueRowLight[];
extern s32 gPrologueScroll;

#ifdef VERSION_JP
#define ROWS 12
#else
#define ROWS 17
#endif

/* US 0x800A7564 (JOB/DM.X) */
void Prologue_LoadText(void) {
    s16 i = 0;

    Tim_LoadEntryAt(0x12, 0x200, 0, 0x3B0, 0x1E0);
    Tim_LoadEntryAt(0x11, 0x1C0, 0, 0x3B0, 0x1E0);
    Tim_LoadEntryAt(0x10, 0x180, 0, 0x3B0, 0x1E0);
    Tim_LoadEntryAt(0xF, 0x140, 0, 0x3B0, 0x1E0);
    for (; i < ROWS; i++) {
        gPrologueRowY[i] = i * 24 + 0x38;
        gPrologueRowLight[i] = 0;
    }
    gPrologueScroll = 0;
}
