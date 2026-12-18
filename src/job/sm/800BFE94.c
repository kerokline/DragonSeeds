#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_8004A140(void *arg0, s32 arg1);

extern s32 D_800E4F20[];
extern s32 D_800E4F38[];
extern u8 D_8009DE64[];
extern u8 D_8009DE6C[];

/* US 0x800BFE94 */
s32 func_800BFE94(s32 arg0, s32 arg1) {
    s32 i;
    s32 n = 0;

    if (arg0 == 0) {
        for (i = 1; i < 3; i++) {
            if (arg1 >= D_800E4F20[i]) {
                n++;
            }
        }
        func_8004A140(D_8009DE64, n);
    } else {
        for (i = 1; i < 3; i++) {
            if (arg1 >= D_800E4F38[i]) {
                n++;
            }
        }
        func_8004A140(D_8009DE6C, n);
    }
    return n;
}
