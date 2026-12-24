#include "common.h"
#include "exe.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *name, u8 *dest);

/* US 0x80015314 */
s32 Load_Vs(void) {
    s32 ok = 0;

    if (gVsLoadPending != 0) {
        if (File_ReadSync(1) != 0) {
            return ok;
        }
        File_Load(D_80010118, PS1_ADDR(gOverlayBase));
        gVsLoadPending = 0;
    }
    if (File_ReadSync(1) == 0) {
        ok = 1;
    }
    return ok;
}
