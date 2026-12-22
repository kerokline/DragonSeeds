#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD614 */
void SpecialGame_DrawPickIcon(void) {
    GsSortFastSprite(D_8010DE18, &gOt2[D_800972FC], 1);
}
