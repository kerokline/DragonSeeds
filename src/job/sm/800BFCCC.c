#include "common.h"

/* US 0x800BFCCC */
s32 Menu_OpenScale(s32 arg0, s32 arg1) {
    s32 ret = 0;

    if (arg0 >= arg1) {
        ret = (arg0 - arg1) << 9;
        if (ret >= 0x1000) {
            ret = 0x1000;
        }
    }
    return ret;
}
