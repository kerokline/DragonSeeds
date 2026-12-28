#include "sm.h"
#include "smooth.h"

/* Functions in the US JOB/SM.X overlay. */
void WeaponShop_RunStep(void);

/* US 0x800C62E8 */
void WeaponShop_Run(void) {
    WIDE_SCENE();
    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        gWeaponShopStep = 0x80000000;
        gSmScene.s.unk2 = 0;
    }
    WeaponShop_RunStep();
#ifdef VERSION_JP
    gShopFrameCount++;
#else
    if (gPadPaused == 0) {
        gShopFrameCount++;
    }
#endif
}
