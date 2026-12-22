#include "common.h"

s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 gCdReadPending;

/* US 0x80016A98 */
s32 File_ReadSync(s32 arg0) {
    s32 ret;

    if (gCdReadPending != 0) {
        ret = func_8002F960(arg0, 0);
        if (ret == 0) {
            gCdReadPending = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
