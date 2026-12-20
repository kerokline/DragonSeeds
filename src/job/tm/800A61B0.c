#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A970_t;

extern D_8008A970_t gTmModeState;
extern s32 D_8008A77C;
extern void (*D_800A82BC[])(void);
extern void (*D_800A8B48)(void);

/* US 0x800A61B0 (JOB/TM.X) */
void func_800A61B0(void) {
    void (*fn)(void);

    if (gTmModeState.unk2 != 0) {
        D_8008A77C = 0x10000;
        gTmModeState.unk2 = 0;
    }
    fn = D_800A82BC[(s16)D_8008A77C];
    D_800A8B48 = fn;
    fn();
}
