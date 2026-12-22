#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 Load_Vs(void);
extern SPair gCmModeState;
extern s32 D_8008A748;

/* US 0x8001BCE0 */
void CmMode_LoadBattle(void) {
    if (gCmModeState.unk2 != 0) {
        D_8008A748 = 1;
        gCmModeState.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        *(s32 *)&gCmModeState = 0x10004;
    }
}
