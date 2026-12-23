#include "common.h"
#include "exe.h"

s32 File_StartLoadSectors(u8 *name, u8 *dst, s32 sector, s32 count);
s32 CdReadSync(s32 mode, u8 *result);

/* US 0x80016998 */
s32 File_LoadSectors(u8 *name, u8 *dst, s32 sector, s32 count) {
    s32 r;
    s32 e;

retry:
    r = File_StartLoadSectors(name, dst, sector, count);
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
