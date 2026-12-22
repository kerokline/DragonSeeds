#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800D9064 */
void MuscleGame_DrawCover(void) {
    GsSortFastSprite(&D_8010DB78[0], &gOt2[D_800972FC], 1);
    GsSortFastSprite(&D_8010DB78[1], &gOt2[D_800972FC], 1);
}
