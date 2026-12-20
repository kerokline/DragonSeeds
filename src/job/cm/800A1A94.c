#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A94C_t;

extern D_8008A94C_t gCmModeState;
extern s32 D_8008A76C;
extern void (*D_800A82BC[])(void);
extern void (*D_800A8540)(void);

/* US 0x800A1A94 (JOB/CM.X) */
void func_800A1A94(void) {
    void (*fn)(void);

    if (gCmModeState.unk2 != 0) {
        D_8008A76C = 0x10000;
        gCmModeState.unk2 = 0;
    }
    fn = D_800A82BC[(s16)D_8008A76C];
    D_800A8540 = fn;
    fn();
}
