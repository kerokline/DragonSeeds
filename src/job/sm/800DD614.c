#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD614 */
void SpecialGame_DrawPickIcon(void) {
#ifndef VERSION_JP
    /* The place of the button in the text. Retail sets it one time, in SpecialGame_Init. */
    WIDE_DO(gMiniGameButtonIcons[0].x = WIDE_TEXT_X(10, 0x50) - 0x98; gMiniGameButtonIcons[0].y = WIDE_TEXT_Y(10, 0) + 0x36;);
#endif
    WIDE_ANCHOR(WIDE_LEFT);
    GsSortFastSprite(gMiniGameButtonIcons, &gOt2[gActiveBuffer], 1);
    WIDE_ANCHOR(WIDE_CENTER);
}
