#include "common.h"

s32 File_StartLoadSectors(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 gCdReadPending;

/* US 0x80016998 */
s32 File_LoadSectors(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 r;
    s32 e;

retry:
    r = File_StartLoadSectors(arg0, arg1, arg2, arg3);
    if (r < 0) {
        goto retry;
    }
    if (gCdReadPending != 0) {
        e = func_8002F960(0, 0);
        if (e == 0) {
            gCdReadPending = 0;
        }
    } else {
        e = 0;
    }
    if (e != 0) {
        goto retry;
    }
    return r;
}
