#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void Gfx_InitView(void);
extern s16 D_80084344;
extern u8 gNowLoading;
extern SPair gVmModeState;

/* US 0x8001BC48 */
void VmMode_RunBattle(void) {
    if (gVmModeState.unk2 != 0) {
        gVmModeState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        Gfx_InitView();
        gNowLoading = 1;
        *(s32 *)&gVmModeState = 0x10001;
    }
}
