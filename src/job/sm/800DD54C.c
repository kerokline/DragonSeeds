#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80035440(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 D_8010DEF0[];
extern u8 D_8008A7D8[][20];

/* US 0x800DD54C */
void func_800DD54C(void) {
    func_80035440(D_8010DEF0, D_8008A7D8[D_800972FC], 0);
}
