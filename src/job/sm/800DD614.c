#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD614 */
void SpecialGame_DrawPickIcon(void) {
    GsSortFastSprite(gMiniGameButtonIcons, &gOt2[gActiveBuffer], 1);
}
