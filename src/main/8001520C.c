#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);

/* US 0x8001520C */
void Load_Cm(void) {
    if (gCmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 3; /* JP does not set this. */
#endif
        File_Load(D_80010100, PS1_ADDR(gOverlayBase));
        gCmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gCmModeState.w = 0x10002;
    }
}
