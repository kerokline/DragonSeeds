#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80035440(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 gMiniGameTextBox[];
extern u8 gOt3[][20];

/* US 0x800DD54C */
void SpecialGame_DrawTextBox(void) {
    func_80035440(gMiniGameTextBox, gOt3[D_800972FC], 0);
}
