#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
extern u8 D_800100C0[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern SPair gDmModeState;

/* US 0x80014FE8 */
void Load_Dm(void) {
    if (gDmModeState.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 0; /* JP does not set this. */
#endif
        File_Load(D_800100C0, D_80010140);
        gDmModeState.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        *(s32 *)&gDmModeState = 0x10001;
    }
}
