#include "vs.h"

/* US 0x800BB850 */
void Battle_CmdRetreat(void) {
    if (gCommands[gCommandTarget][gBattleRound] != 1) {
        if (D_8008D610[2] == 2) {
            gCommands[gCommandUser][gBattleRound] = 6;
        } else {
            D_8008D610[2]++;
            D_8008D610[D_800C8D44[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
        }
    } else {
        D_8008D610[D_800C8D44[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
    }
}
