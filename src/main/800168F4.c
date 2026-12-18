#include "common.h"

s32 func_8002CB84(s32 arg0, s32 arg1);
s32 func_80015DB8(u8 *arg0, s32 arg1);
s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 D_80051944;

/* US 0x800168F4 */
s32 func_800168F4(u8 *name, s32 dest) {
    s32 r;
    s32 e;

retry:
    if (func_8002CB84(0, 0) != 2) {
        goto retry;
    }
    r = func_80015DB8(name, dest);
    if (r < 0) {
        goto retry;
    }
    if (D_80051944 != 0) {
        e = func_8002F960(0, 0);
        if (e == 0) {
            D_80051944 = 0;
        }
    } else {
        e = 0;
    }
    if (e != 0) {
        goto retry;
    }
    return r;
}
