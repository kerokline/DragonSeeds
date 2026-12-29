#include "cm.h"
#include "smooth.h"

/* US 0x800A1A94 (JOB/CM.X) */
void Team_Run(void) {
    void (*fn)(void);

    SMOOTH_SCENE();
    if (gCmModeState.s.unk2 != 0) {
        gCmStep.w = 0x10000;
        gCmModeState.s.unk2 = 0;
    }
    fn = gTeamSteps[(s16)gCmStep.w];
    gTeamStepFunc = fn;
    fn();
}
