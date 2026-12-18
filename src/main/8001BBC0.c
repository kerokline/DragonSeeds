#include "common.h"

extern s32 D_8008A998[2];
extern s32 D_8008A988;
extern u8 D_800884C0;

/* US 0x8001BBC0 */
void func_8001BBC0(void) {
    D_8008A998[0] = 0x10001;
    D_8008A998[1] = 0;
    D_8008A988 = 0x10001;
    D_800884C0 = 1;
}
