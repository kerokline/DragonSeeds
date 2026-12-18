#include "common.h"

extern s16 D_8010D0B0[8];
extern s16 D_8010AE40[];

/* US 0x800DB624 */
void func_800DB624(void) {
    D_8010D0B0[0] = 0;
    D_8010D0B0[1] = 0;
    D_8010D0B0[2] = 0;
    D_8010D0B0[3] = 0;
    D_8010D0B0[4] = 0;
    D_8010D0B0[6] = 0;
    D_8010D0B0[7] = 0;
    D_8010AE40[3] = 0;
    *(s32 *)&D_8010AE40[14] = 0;
}
