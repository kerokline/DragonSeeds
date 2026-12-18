#include "common.h"

s32 func_8002F960(s32 arg0, s32 arg1);
extern s32 D_80051944;

/* US 0x80016A98 */
s32 func_80016A98(s32 arg0) {
    s32 ret;

    if (D_80051944 != 0) {
        ret = func_8002F960(arg0, 0);
        if (ret == 0) {
            D_80051944 = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
