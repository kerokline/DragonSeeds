#include "common.h"

/* US 0x800D7080 */
s16 Shop_SlideDistance(s32 arg0, s32 arg1) {
    s16 sp[2];
    s32 ret;

    sp[0] = -1;
    sp[1] = 1;
    ret = 0;
    if (arg1 <= 16) {
        ret = (arg1 + arg0 * 16 - 16) * (arg1 + arg0 * 16 - 16);
    }
    return ret;
}
