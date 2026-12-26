#include "cm.h"

void printf(char *fmt, s32 arg1);

/* US 0x800A19E0 (JOB/CM.X) */
s32 Gear_Level(s32 arg0, s32 arg1) {
    s32 n;
    s32 i;

    n = 0;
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
