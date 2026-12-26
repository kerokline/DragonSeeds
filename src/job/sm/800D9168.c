#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D9168 */
void MuscleGame_DrawSlashIcon(void) {
    WIDE_ANCHOR(WIDE_LEFT);
    GsSortFastSprite(gMiniGameButtonIcons, &gOt2[gActiveBuffer], 1);
    WIDE_ANCHOR(WIDE_CENTER);
}
