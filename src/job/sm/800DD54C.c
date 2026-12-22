#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortPoly(void *arg0, void *arg1, s32 arg2);

/* US 0x800DD54C */
void SpecialGame_DrawTextBox(void) {
    GsSortPoly(&gMiniGameTextBox, &gOt3[D_800972FC], 0);
}
