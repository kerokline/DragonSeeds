#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);
void printf(u8 *fmt, ...);

/* US 0x800150E8 */
void Load_Sm(void) {
    if (gStoryState.s.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this. */
#endif
        File_Load(D_800100D8, PS1_ADDR(gOverlayBase));
        gStoryState.s.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        gStoryState.w = 0x10008;
        printf(D_800100E4, gMode.w, 0x10008);
    }
}
