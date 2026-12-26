#include "sm.h"

/* Functions in the US exe. */
void printf(void *arg0, s32 arg1);

/* US 0x800BFE94 */
s32 Gear_Level(s32 arg0, s32 arg1) {
    s32 i;
    s32 n = 0;

    if (arg0 == 0) {
        for (i = 1; i < 3; i++) {
            if (arg1 >= gWeaponGroupStarts[i]) {
                n++;
            }
        }
        printf(gGearWeaponLevelFormat, n);
    } else {
        for (i = 1; i < 3; i++) {
            if (arg1 >= gReflectorGroupStarts[i]) {
                n++;
            }
        }
        printf(gGearReflectorLevelFormat, n);
    }
    return n;
}
