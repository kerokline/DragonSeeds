#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

extern SPair gMode;
extern SPair gTmModeState;
extern void (*D_80052380[])(void);
extern void (*D_8009384C)(void);

/* US 0x8001BEF4 */
void func_8001BEF4(void) {
    if (gMode.unk2 != 0) {
        *(s32 *)&gTmModeState = 0x10000;
        gMode.unk2 = 0;
    }
    D_8009384C = D_80052380[gTmModeState.unk0];
    D_8009384C();
}
