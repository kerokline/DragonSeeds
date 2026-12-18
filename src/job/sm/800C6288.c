#include "common.h"

extern s16 D_8010D2E0[];
extern s16 D_8010D300[];
extern s32 D_8010D318;

/* US 0x800C6288 */
void func_800C6288(void) {
    s16 i;

    for (i = 0; i < 12; i++) {
        D_8010D2E0[i] = i * 24 + 0x58;
        D_8010D300[i] = 0;
    }
    D_8010D318 = 0;
}
