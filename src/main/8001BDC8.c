#include "common.h"
#include "exe.h"

/* US 0x8001BDC8 */
void StoryMode_Run(void) {
    if (gMode.s.unk2 != 0) {
        gStoryState.w = 0x10000;
        gMode.s.unk2 = 0;
    }
    D_80093848 = D_8005232C[gStoryState.s.unk0];
    D_80093848();
}
