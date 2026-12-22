#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void Gfx_InitView(void);
extern SPair gDmModeState;
extern s16 D_80084344;
extern s32 gAttractSkip;
extern u8 gNowLoading;

/* US 0x8001B9A0 */
void DmMode_RunBattle(void) {
    if (gDmModeState.unk2 != 0) {
        gDmModeState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        gAttractSkip = 1;
        *(s32 *)&gDmModeState = 0x10000;
        Gfx_InitView();
        gNowLoading = 1;
    }
}
