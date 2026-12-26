#include "vs.h"

/* US 0x800BB5A0 */
void Battle_ResolveRound(void) {
    s32 n;
    s32 i;

    if (gBattlePhase < 0) {
        gBattleState[20] = 0;
        gBattlePhase &= 0x7FFFFFFF;
        gPendingDamage[0] = -1;
        gPendingDamage[1] = -1;
        gFighterStats[0].unk34 = -1;
        gFighterStats[1].unk34 = -1;
    }
    gBattleRound = 0;
    if (gCommands[0][0] == -1) {
        gBattleRound = 1;
    }
    gCommandUser = 0;
    gCommandTarget = 1;
    gBattleFlags &= ~1;
    gBattleFlags &= ~2;
    n = gCommands[gCommandUser][gBattleRound];
    if (gCommands[gCommandTarget][gBattleRound] < n) {
        n = gCommands[gCommandTarget][gBattleRound];
        gCommandUser = 1;
        gCommandTarget = 0;
    }
    gBattleFlags &= ~0x600;
    gBattleFlags &= ~0x600000;
    gCurCommandFunc = gCommandFuncs[n];
    gCurCommandFunc();
    n = gCommands[gCommandTarget][gBattleRound];
    gCommandUser = gCommandTarget;
    gCommandTarget ^= 1;
    gCurCommandFunc = gCommandFuncs[n];
    gCurCommandFunc();
    gBattlePhase = 0x80000005;
    for (i = 0; i < 2; i++) {
        if (gFighterStatus[i].unk14 > 50) {
            gFighterStatus[i].unk14 = 50;
        }
        if (gFighterStatus[i].unk14 < -50) {
            gFighterStatus[i].unk14 = -50;
        }
    }
}
