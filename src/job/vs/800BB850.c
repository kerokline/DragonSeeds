#include "vs.h"

/* US 0x800BB850 */
void Battle_CmdRetreat(void) {
    if (gCommands[gCommandTarget][gBattleRound] != 1) {
        if (gBattleState[2] == 2) {
            gCommands[gCommandUser][gBattleRound] = 6;
        } else {
            gBattleState[2]++;
            gBattleState[gFighterPushSlots[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
        }
    } else {
        gBattleState[gFighterPushSlots[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
    }
}
