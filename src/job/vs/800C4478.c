#include "vs.h"

/* US 0x800C4478 */
void Battle_EvadeBoth(void) {
    if (gCommands[0][gBattleRound] != 4) {
        gFighterStatus[0].unk14 += 5;
    }
    if (gCommands[0][gBattleRound] != 4) {
        gFighterStatus[1].unk14 += 5;
    }
    gEvadeState = 0;
    gBattleFlags &= ~0x600;
}
