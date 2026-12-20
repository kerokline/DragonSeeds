#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void func_800BFF48(void);

extern s16 D_8008A778[];
extern s32 gWeaponShopStep;
extern s32 D_8010DB44;
extern s32 D_8005ACA8;

/* US 0x800C62E8 */
void WeaponShop_Run(void) {
    if (D_8008A778[1] != 0) {
        gWeaponShopStep = 0x80000000;
        D_8008A778[1] = 0;
    }
    func_800BFF48();
#ifdef VERSION_JP
    D_8010DB44++;
#else
    if (D_8005ACA8 == 0) {
        D_8010DB44++;
    }
#endif
}
