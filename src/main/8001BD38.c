#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void func_800139F8(void);
extern SPair gCmModeState;
extern s16 D_80084344;
extern u8 D_800884C0;

/* US 0x8001BD38 */
void func_8001BD38(void) {
    if (gCmModeState.unk2 != 0) {
        gCmModeState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        *(s32 *)&gCmModeState = 0x10001;
        func_800139F8();
        D_800884C0 = 1;
    }
}
