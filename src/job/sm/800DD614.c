#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 D_8010DE18[];
extern u8 D_8008A7B0[][20];

/* US 0x800DD614 */
void func_800DD614(void) {
    func_80035E30(D_8010DE18, D_8008A7B0[D_800972FC], 1);
}
