#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void func_800D6690(s32 *arg0);

extern s32 D_8010DAAC;

/* US 0x800D6CEC */
void func_800D6CEC(void) {
    func_800D6690(&D_8010DAAC);
}
