#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void func_800CB2AC(void);

extern s16 D_8008A778[];
extern s32 D_8010DAA4;
extern s32 D_8010DB44;
extern s32 D_8005ACA8;

/* US 0x800D7184 */
void func_800D7184(void) {
    if (D_8008A778[1] != 0) {
        D_8008A778[1] = 0;
        D_8010DAA4 = 0x80000000;
    }
    func_800CB2AC();
#ifdef VERSION_JP
    D_8010DB44++;
#else
    if (D_8005ACA8 == 0) {
        D_8010DB44++;
    }
#endif
}
