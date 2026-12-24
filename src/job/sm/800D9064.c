#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D9064 */
void MuscleGame_DrawCover(void) {
    GsSortFastSprite(&gMuscleCoverSprites[0], &gOt2[gActiveBuffer], 1);
    GsSortFastSprite(&gMuscleCoverSprites[1], &gOt2[gActiveBuffer], 1);
}
