#include "common.h"

s32 func_8002CB84(s32 arg0, s32 arg1);
s32 File_StartLoad(u8 *arg0, s32 arg1);
s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 gCdReadPending;

/* US 0x800168F4 */
s32 File_Load(u8 *name, s32 dest) {
    s32 r;
    s32 e;

retry:
    if (func_8002CB84(0, 0) != 2) {
        goto retry;
    }
    r = File_StartLoad(name, dest);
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
