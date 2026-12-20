#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void Lab_Explain(s32 *arg0);

extern s32 gBiobankStep;

/* US 0x800D6D10 */
void Biobank_Explain(void) {
    Lab_Explain(&gBiobankStep);
}
