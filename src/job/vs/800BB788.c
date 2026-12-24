#include "vs.h"

/* US 0x800BB788 */
void Battle_CmdAdvance(void) {
    if (gCommands[gCommandTarget][gBattleRound] != 2) {
        if (gBattleState[2] == 0) {
            gCommands[gCommandUser][gBattleRound] = 6;
        } else {
            gBattleState[2]--;
            gBattleState[gFighterPushSlots[gCommandUser]] = D_800C8D4C[gCommandUser];
        }
    } else {
        gBattleState[gFighterPushSlots[gCommandUser]] = D_800C8D4C[gCommandUser];
    }
}
