#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD594 */
void SpecialGame_DrawBackground(void) {
    GsSortFastSprite(&gMiniGameBackSprites[0], &gOt3[gActiveBuffer], 1);
    GsSortFastSprite(&gMiniGameBackSprites[1], &gOt3[gActiveBuffer], 1);
}
