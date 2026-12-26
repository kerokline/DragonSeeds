#include "vs.h"

/* US 0x800C4508 */
void Battle_UpdateEvade(void) {
    if (gEvadeState & 0x40000000) {
        gEvadeState = gEvadeStates[(gBattleFlags >> 9) & 3];
    }
    gCurEvadeFunc = gEvadeFuncs[*(u8 *)&gEvadeState];
    gCurEvadeFunc();
}
