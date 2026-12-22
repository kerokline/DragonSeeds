#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern s32 gDlgTextHasMore;
extern Unk24 gSprites[];
extern s32 gFrameCount;
extern s16 D_800972FC;
extern u8 gOt0[][20];

/* US 0x800BFAE4 */
void Dlg_DrawPageIconIfMore(s32 arg0) {
    if (gDlgTextHasMore != 0) {
        gSprites[arg0].unkE = (gFrameCount * 2 & 0x10) - 0x20;
        gSprites[arg0].unkF = 0x90;
        gSprites[arg0].unk4 = 8;
        gSprites[arg0].unk6 = 0x58;
        func_80035610(&gSprites[arg0], gOt0[D_800972FC], 1);
    }
}
