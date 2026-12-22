#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 Load_Vs(void);
extern SPair gDmModeState;
extern s32 D_8008A748;

/* US 0x8001B948 */
void DmMode_LoadBattle(void) {
    if (gDmModeState.unk2 != 0) {
        D_8008A748 = 1;
        gDmModeState.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        *(s32 *)&gDmModeState = 0x10005;
    }
}
