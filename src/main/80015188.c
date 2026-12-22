#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
extern u8 D_800100F4[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern SPair gVmModeState;

/* US 0x80015188 */
void Load_Vm(void) {
    if (gVmModeState.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 2; /* JP does not set this. */
#endif
        File_Load(D_800100F4, D_80010140);
        gVmModeState.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        *(s32 *)&gVmModeState = 0x10002;
    }
}
