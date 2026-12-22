#include "common.h"
#include "exe.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void JunkShop_RunStep(void);

extern s32 gJunkShopStep;
extern s32 gShopFrameCount;

/* US 0x800CB25C */
void JunkShop_Run(void) {
    if (D_8008A778.s.unk2 != 0) {
        gJunkShopStep = 0x80000000;
        D_8008A778.s.unk2 = 0;
    }
    JunkShop_RunStep();
    gShopFrameCount++;
}
