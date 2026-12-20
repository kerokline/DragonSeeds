#include "common.h"

/* Functions in the US JOB/SM.X overlay that are not named yet. */
void Lab_Explain(s32 *arg0);

extern s32 gBreedStep;

/* US 0x800D6CEC */
void Breed_Explain(void) {
    Lab_Explain(&gBreedStep);
}
