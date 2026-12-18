#include "common.h"

extern s32 D_8008A998[2];
extern s32 D_8008A960;

/* US 0x8001BAD0 */
void func_8001BAD0(void) {
    D_8008A998[0] = 0x10001;
    D_8008A998[1] = 0;
    D_8008A960 = 0x10007;
}
