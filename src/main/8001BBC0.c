#include "common.h"

extern s32 gBattleCtx[2];
extern s32 gVmModeState;
extern u8 D_800884C0;

/* US 0x8001BBC0 */
void func_8001BBC0(void) {
    gBattleCtx[0] = 0x10001;
    gBattleCtx[1] = 0;
    gVmModeState = 0x10001;
    D_800884C0 = 1;
}
