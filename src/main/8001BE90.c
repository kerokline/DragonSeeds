#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gMode;
extern SPair gCmModeState;
extern void (*D_8005236C[])(void);
extern void (*D_80093840)(void);

/* US 0x8001BE90 */
void func_8001BE90(void) {
    if (gMode.unk2 != 0) {
        *(s32 *)&gCmModeState = 0x10000;
        gMode.unk2 = 0;
    }
    D_80093840 = D_8005236C[gCmModeState.unk0];
    D_80093840();
}
