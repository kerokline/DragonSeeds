#include "common.h"
#include "exe.h"

extern void (*gTeamSteps[])(void);
extern void (*D_800A8540)(void);

/* US 0x800A1A94 (JOB/CM.X) */
void Team_Run(void) {
    void (*fn)(void);

    if (gCmModeState.s.unk2 != 0) {
        gCmStep.w = 0x10000;
        gCmModeState.s.unk2 = 0;
    }
    fn = gTeamSteps[(s16)gCmStep.w];
    D_800A8540 = fn;
    fn();
}
