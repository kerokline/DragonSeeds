#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 Load_Vs(void);
extern SPair gVmModeState;
extern s32 D_8008A748;

/* US 0x8001BBF0 */
void func_8001BBF0(void) {
    if (gVmModeState.unk2 != 0) {
        D_8008A748 = 1;
        gVmModeState.unk2 = 0;
    }
    if (Load_Vs() != 0) {
        *(s32 *)&gVmModeState = 0x10004;
    }
}
