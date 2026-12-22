#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);

/* US 0x80015290 */
void Load_Tm(void) {
    if (gTmModeState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 4; /* JP does not set this. */
#endif
        File_Load(D_8001010C, D_80010140);
        gTmModeState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gTmModeState.w = 0x10001;
    }
}
