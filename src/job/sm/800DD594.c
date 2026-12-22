#include "common.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 gMiniGameBackSprites[][0x24];
extern u8 gOt3[][20];

/* US 0x800DD594 */
void SpecialGame_DrawBackground(void) {
    GsSortFastSprite(gMiniGameBackSprites[0], gOt3[D_800972FC], 1);
    GsSortFastSprite(gMiniGameBackSprites[1], gOt3[D_800972FC], 1);
}
