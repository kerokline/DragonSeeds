#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A970_t;

extern D_8008A970_t gTmModeState;
extern s32 gTmStep;
extern void (*gTradeSteps[])(void);
extern void (*D_800A8B48)(void);

/* US 0x800A61B0 (JOB/TM.X) */
void Trade_Run(void) {
    void (*fn)(void);

    if (gTmModeState.unk2 != 0) {
        gTmStep = 0x10000;
        gTmModeState.unk2 = 0;
    }
    fn = gTradeSteps[(s16)gTmStep];
    D_800A8B48 = fn;
    fn();
}
