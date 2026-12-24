#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD65C */
void SpecialGame_DrawStartIcon(void) {
    GsSortFastSprite(&gMiniGameButtonIcons[1], &gOt2[gActiveBuffer], 1);
}
