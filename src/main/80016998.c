#include "common.h"

s32 func_80016234(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 D_80051944;

/* US 0x80016998 */
s32 func_80016998(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 r;
    s32 e;

retry:
    r = func_80016234(arg0, arg1, arg2, arg3);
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
