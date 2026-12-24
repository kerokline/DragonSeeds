#include "vs.h"

s32 rand(void);

/* US 0x800BC098 */
void Battle_CmdReflect(void) {
    s32 t;

    if (gCommands[gCommandTarget][gBattleRound] == 4 && gFighterStats[gCommandTarget].unk4 > 0) {
        t = gPendingDamage[gCommandUser];
        gPendingDamage[gCommandUser] = -1;
        if (gFighterStats[gCommandUser].unk2C > 0) {
            t = t * ((((rand() & 0xFF) * 11) >> 8) - gFighterStats[gCommandUser].unk30 + 0x5F) / 100;
            gPendingDamage[gCommandTarget] = t;
        }
    }
}
