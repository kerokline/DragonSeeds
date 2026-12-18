#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void func_800C6390(void);

extern s16 D_8008A778[];
extern s32 D_8010D384;
extern s32 D_8010DB44;

/* US 0x800CB25C */
void func_800CB25C(void) {
    if (D_8008A778[1] != 0) {
        D_8010D384 = 0x80000000;
        D_8008A778[1] = 0;
    }
    func_800C6390();
    D_8010DB44++;
}
