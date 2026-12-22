#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
extern u8 D_8001010C[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern SPair gTmModeState;

/* US 0x80015290 */
void Load_Tm(void) {
    if (gTmModeState.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 4; /* JP does not set this. */
#endif
        File_Load(D_8001010C, D_80010140);
        gTmModeState.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        *(s32 *)&gTmModeState = 0x10001;
    }
}
