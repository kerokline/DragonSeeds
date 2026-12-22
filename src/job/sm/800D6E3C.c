#include "sm.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void Lab_Explain(s32 *arg0);

/* US 0x800D6E3C */
void Nursery_Explain(void) {
    Lab_Explain(&gNurseryStep);
}
