#include "common.h"

extern s32 D_8008A998[2];
extern s32 D_8008A94C;

/* US 0x8001BCBC */
void func_8001BCBC(void) {
    D_8008A998[0] = 0x10001;
    D_8008A998[1] = 0;
    D_8008A94C = 0x10001;
}
