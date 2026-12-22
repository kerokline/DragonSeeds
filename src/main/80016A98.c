#include "common.h"

s32 CdReadSync(s32 arg0, s32 arg1);
extern s32 gCdReadPending;

/* US 0x80016A98 */
s32 File_ReadSync(s32 arg0) {
    s32 ret;

    if (gCdReadPending != 0) {
        ret = CdReadSync(arg0, 0);
        if (ret == 0) {
            gCdReadPending = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
