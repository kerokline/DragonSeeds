#include "vs.h"

/* US 0x800BC1CC */
void Battle_CmdWait(void) {
    if (gPendingDamage[gCommandUser] == -1 || (gBattleFlags & gEvadeBits[gCommandUser])) {
        gFighterStatus[gCommandUser].unk14 += 10;
    }
}
