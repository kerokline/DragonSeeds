#include "common.h"
#include "exe.h"

s32 CdSync(s32 mode, u8 *result);
s32 File_StartLoad(u8 *name, u8 *dst);
s32 CdReadSync(s32 mode, u8 *result);

/* US 0x800168F4 */
s32 File_Load(u8 *name, u8 *dest) {
    s32 r;
    s32 e;

retry:
    if (CdSync(0, 0) != 2) {
        goto retry;
    }
    r = File_StartLoad(name, dest);
    if (r < 0) {
        goto retry;
    }
    if (gCdReadPending != 0) {
        e = CdReadSync(0, 0);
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
