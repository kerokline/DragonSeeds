#include "common.h"
#include "exe.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void WeaponShop_RunStep(void);

extern s32 gWeaponShopStep;
extern s32 gShopFrameCount;

/* US 0x800C62E8 */
void WeaponShop_Run(void) {
    if (D_8008A778.s.unk2 != 0) {
        gWeaponShopStep = 0x80000000;
        D_8008A778.s.unk2 = 0;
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
