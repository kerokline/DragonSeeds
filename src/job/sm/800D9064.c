#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D9064 */
void MuscleGame_DrawCover(void) {
    SMOOTH_PLACE(2012, 0, 0);
    SMOOTH_SPRITE(&gMuscleCoverSprites[0], 0, -gMuscleCoverSprites[0].y);
    GsSortFastSprite(&gMuscleCoverSprites[0], &gOt2[gActiveBuffer], 1);
    SMOOTH_SPRITE(&gMuscleCoverSprites[1], 1, -gMuscleCoverSprites[1].y);
    GsSortFastSprite(&gMuscleCoverSprites[1], &gOt2[gActiveBuffer], 1);
}
