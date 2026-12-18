#include "common.h"

extern u32 D_8008A74C;
extern u32 D_8008A774;
extern u32 D_8008A89C;
extern u32 D_8008A938;

/* US 0x800149F4 */
s32 func_800149F4(s32 arg0) {
    u32 r;
    u32 x, y;

    if (arg0 <= 0) {
        return 0;
    }
    r = D_8008A74C % arg0;
    D_8008A74C += D_8008A89C;
    D_8008A74C = D_8008A74C + D_8008A938 + 0x33333333;
    x = D_8008A74C + D_8008A774 * 3;
    y = x << 16;
    D_8008A74C = (x >> 16) | y;
    return r;
}
