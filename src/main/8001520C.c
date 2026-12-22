#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
extern u8 D_80010100[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern SPair gCmModeState;

/* US 0x8001520C */
void Load_Cm(void) {
    if (gCmModeState.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 3; /* JP does not set this. */
#endif
        File_Load(D_80010100, D_80010140);
        gCmModeState.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        *(s32 *)&gCmModeState = 0x10002;
    }
}
