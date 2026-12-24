#include "sm.h"

/* Functions in the US exe. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800D8FC0 */
void MuscleGame_DrawTarget(void) {
    GsSortFastSprite(&gMiniGameRoundSprite, &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&gMuscleTargetSprites[0], &gOt2[gActiveBuffer], 0);
    GsSortFastSprite(&gMuscleTargetSprites[1], &gOt2[gActiveBuffer], 0);
}
