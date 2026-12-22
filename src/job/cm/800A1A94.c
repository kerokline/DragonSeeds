#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A94C_t;

extern D_8008A94C_t gCmModeState;
extern s32 gCmStep;
extern void (*gTeamSteps[])(void);
extern void (*D_800A8540)(void);

/* US 0x800A1A94 (JOB/CM.X) */
void Team_Run(void) {
    void (*fn)(void);

    if (gCmModeState.unk2 != 0) {
        gCmStep = 0x10000;
        gCmModeState.unk2 = 0;
    }
    fn = gTeamSteps[(s16)gCmStep];
    D_800A8540 = fn;
    fn();
}
