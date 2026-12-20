#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_800B9644(void);
void func_800139F8(void);
extern SPair gDmModeState;
extern s16 D_80084344;
extern s32 D_80093858;
extern u8 D_800884C0;

/* US 0x8001B9A0 */
void func_8001B9A0(void) {
    if (gDmModeState.unk2 != 0) {
        gDmModeState.unk2 = 0;
    }
    func_800B9644();
    if (D_80084344 != 0) {
        D_80093858 = 1;
        *(s32 *)&gDmModeState = 0x10000;
        func_800139F8();
        D_800884C0 = 1;
    }
}
