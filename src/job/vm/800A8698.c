#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gVmModeState;
extern SPair D_8008A784;
extern void (*D_800AA724[])(void);
extern void (*D_800AB234)(void);

/* US 0x800A8698 (JOB/VM.X) */
void func_800A8698(void) {
    void (*f)(void);

    if (gVmModeState.unk2 != 0) {
        *(s32 *)&D_8008A784 = 0x10000;
        gVmModeState.unk2 = 0;
    }
    f = D_800AA724[D_8008A784.unk0];
    D_800AB234 = f;
    f();
}
