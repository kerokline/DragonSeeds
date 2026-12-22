#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
void func_8004A140(u8 *fmt, ...);
extern u8 D_800100D8[];
extern u8 D_800100E4[];
extern s32 D_80010140;
extern s32 gPadCheckMode;
extern s32 gMode;
extern SPair gStoryState;

/* US 0x800150E8 */
void Load_Sm(void) {
    if (gStoryState.unk2 != 0) {
        if (File_ReadSync(1) != 0) {
            return;
        }
#ifndef VERSION_JP
        gPadCheckMode = 1; /* JP does not set this. */
#endif
        File_Load(D_800100D8, D_80010140);
        gStoryState.unk2 = 0;
    }
    if (File_ReadSync(1) == 0) {
        *(s32 *)&gStoryState = 0x10008;
        func_8004A140(D_800100E4, gMode, 0x10008);
    }
}
