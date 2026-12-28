#include "sm.h"
#include "smooth.h"

/* Functions in the US JOB/SM.X overlay. */
void JunkShop_RunStep(void);

/* US 0x800CB25C */
void JunkShop_Run(void) {
    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        gJunkShopStep = 0x80000000;
        gSmScene.s.unk2 = 0;
    }
    JunkShop_RunStep();
    gShopFrameCount++;
}
