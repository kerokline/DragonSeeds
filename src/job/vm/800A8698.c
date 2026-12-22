#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gVmModeState;
extern SPair gVmStep;
extern void (*gDuelSteps[])(void);
extern void (*D_800AB234)(void);

/* US 0x800A8698 (JOB/VM.X) */
void Duel_Run(void) {
    void (*f)(void);

    if (gVmModeState.unk2 != 0) {
        *(s32 *)&gVmStep = 0x10000;
        gVmModeState.unk2 = 0;
    }
    f = gDuelSteps[gVmStep.unk0];
    D_800AB234 = f;
    f();
}
