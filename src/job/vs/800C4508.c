#include "vs.h"

/* US 0x800C4508 */
void Battle_UpdateEvade(void) {
    if (gEvadeState & 0x40000000) {
        gEvadeState = D_800C8E04[(gBattleFlags >> 9) & 3];
    }
    D_800EE0FC = gEvadeFuncs[*(u8 *)&gEvadeState];
    D_800EE0FC();
}
