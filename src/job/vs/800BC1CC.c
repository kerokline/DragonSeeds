#include "vs.h"

/* US 0x800BC1CC */
void Battle_CmdWait(void) {
    if (gPendingDamage[gCommandUser] == -1 || (gBattleFlags & D_800C7968[gCommandUser])) {
        gFighterStatus[gCommandUser].unk14 += 10;
    }
}
