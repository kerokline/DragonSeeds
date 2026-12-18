#include "common.h"

extern u32 D_8008A74C;
extern u32 D_8008A774;
extern u32 D_8008A89C;
extern u32 D_8008A938;

/* US 0x80014B58 */
void func_80014B58(void) {
    u32 x, y;

    D_8008A74C += D_8008A89C;
    D_8008A74C = D_8008A74C + D_8008A938 + 0x33333333;
    x = D_8008A74C + D_8008A774;
    y = x << 16;
    D_8008A74C = (x >> 16) | y;
}
