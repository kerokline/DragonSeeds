#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

/* US 0x800DCC68 */
void SpecialGame_DrawCursor(void) {
    GsSortFastSprite(&D_8010DC50[0], &gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DC50[1], &gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DC50[2], &gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DEA8[0], &gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DDF0, &gOt3[D_800972FC], 0);
    GsSortFastSprite(&D_8010DBC0[3], &gOt2[D_800972FC], 0);
}
