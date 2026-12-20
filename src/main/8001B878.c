#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gMode;
extern SPair gDmModeState;
extern u8 D_80093854;
extern void (*D_80093844)(void);
extern void (*D_800522F4[])(void);
extern s32 gPadPressed;
extern s32 D_80093858;

/* The button mask: JP tests one button less. */
#ifdef VERSION_JP
#define BUTTONS 0x800
#else
#define BUTTONS 0x840
#endif

/* US 0x8001B878 */
void func_8001B878(void) {
    if (gMode.unk2 != 0) {
        D_80093854 = 0;
        *(s32 *)&gDmModeState = 0x10000;
        gMode.unk2 = 0;
    }
    D_80093844 = D_800522F4[gDmModeState.unk0];
    D_80093844();
    if (gDmModeState.unk0 >= 2 && gDmModeState.unk0 < 6 && (gPadPressed & BUTTONS)) {
        D_80093858 = 1;
    }
    if (D_80093858 != 0 && gDmModeState.unk0 == 2) {
        *(s32 *)&gDmModeState = 0x10006;
    }
}
