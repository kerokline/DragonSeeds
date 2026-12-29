#include "vm.h"
#include "smooth.h"

/* US 0x800A8698 (JOB/VM.X) */
void Duel_Run(void) {
    void (*f)(void);

    SMOOTH_SCENE();
    if (gVmModeState.s.unk2 != 0) {
        gVmStep.w = 0x10000;
        gVmModeState.s.unk2 = 0;
    }
    f = gDuelSteps[gVmStep.s.unk0];
    gDuelStepFunc = f;
    f();
}
