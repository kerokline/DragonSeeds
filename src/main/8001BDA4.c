#include "common.h"

extern s32 D_80093858[2];
extern s32 gMode;

/* US 0x8001BDA4 */
void func_8001BDA4(void) {
    D_80093858[0] = 0;
    D_80093858[1] = 0;
    gMode = 0x10001;
}
