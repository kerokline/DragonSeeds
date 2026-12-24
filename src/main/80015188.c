#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);

/* US 0x80015188 */
void Load_Vm(void) {
    if (gVmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 2; /* JP does not set this. */
#endif
        File_Load(D_800100F4, PS1_ADDR(gOverlayBase));
        gVmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gVmModeState.w = 0x10002;
    }
}
