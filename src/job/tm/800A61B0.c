#include "tm.h"

/* US 0x800A61B0 (JOB/TM.X) */
void Trade_Run(void) {
    void (*fn)(void);

    if (gTmModeState.s.unk2 != 0) {
        gTmStep.w = 0x10000;
        gTmModeState.s.unk2 = 0;
    }
    fn = gTradeSteps[(s16)gTmStep.w];
    gTradeStepFunc = fn;
    fn();
}
