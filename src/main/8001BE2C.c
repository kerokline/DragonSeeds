#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gMode;
extern SPair gVmModeState;
extern void (*D_80052358[])(void);
extern void (*D_80093850)(void);

/* US 0x8001BE2C */
void func_8001BE2C(void) {
    if (gMode.unk2 != 0) {
        *(s32 *)&gVmModeState = 0x10000;
        gMode.unk2 = 0;
    }
    D_80093850 = D_80052358[gVmModeState.unk0];
    D_80093850();
}
