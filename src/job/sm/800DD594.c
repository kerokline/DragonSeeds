#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 gMiniGameBackSprites[][0x24];
extern u8 gOt3[][20];

/* US 0x800DD594 */
void SpecialGame_DrawBackground(void) {
    func_80035E30(gMiniGameBackSprites[0], gOt3[D_800972FC], 1);
    func_80035E30(gMiniGameBackSprites[1], gOt3[D_800972FC], 1);
}
