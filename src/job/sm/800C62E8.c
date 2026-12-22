#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void WeaponShop_RunStep(void);

extern s16 D_8008A778[];
extern s32 gWeaponShopStep;
extern s32 gShopFrameCount;
extern s32 gPadPaused;

/* US 0x800C62E8 */
void WeaponShop_Run(void) {
    if (D_8008A778[1] != 0) {
        gWeaponShopStep = 0x80000000;
        D_8008A778[1] = 0;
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
