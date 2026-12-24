#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);

/* US 0x80014FE8 */
void Load_Dm(void) {
    if (gDmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 0; /* JP does not set this. */
#endif
        File_Load(D_800100C0, PS1_ADDR(gOverlayBase));
        gDmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gDmModeState.w = 0x10001;
    }
}
