#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 D_8010DF60[][0x24];
extern u8 D_8008A7D8[][20];

/* US 0x800DD594 */
void func_800DD594(void) {
    func_80035E30(D_8010DF60[0], D_8008A7D8[D_800972FC], 1);
    func_80035E30(D_8010DF60[1], D_8008A7D8[D_800972FC], 1);
}
