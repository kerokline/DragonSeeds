#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void func_800D6690(s32 *arg0);

extern s32 D_8010DAB0;

/* US 0x800D6D10 */
void func_800D6D10(void) {
    func_800D6690(&D_8010DAB0);
}
