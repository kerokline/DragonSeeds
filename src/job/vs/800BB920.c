#include "vs.h"

s32 rand(void);

/* US 0x800BB920 */
void Battle_CmdAttack(void) {
    s32 r;
    s32 t;
    s32 v;

    if (gBattleState[2] == 0) {
        if (gAiMood[gCommandUser] != 1 && gAiMood[gCommandTarget] != 2) {
            r = (rand() & 0xFF) * 100;
            t = r >> 8;
            if (gAiMood[gCommandUser] == 2 || gAiMood[gCommandTarget] == 1) {
                t = r >> 9;
            }
            if (gFighterStats[gCommandTarget].unk1C >= t &&
                gCommands[gCommandTarget][gBattleRound] != 3) {
                gEvadeState = 0x40000000;
                gBattleFlags |= gEvadeBits[gCommandTarget];
                gFighterStatus[gCommandUser].unk14 -= 5;
            }
        }
        v = (((rand() & 0xFF) * 21) >> 8) - 10;
        v += gFighterStatus[gCommandUser].unk14;
        t = (u32)((rand() & 0xFF) * 25) >> 6;
        if (t < gFighterStats[gCommandUser].unk28 &&
            !(gBattleFlags & gEvadeBits[gCommandTarget])) {
            v += 50;
            gBattleFlags |= gCriticalBits[gCommandUser];
        }
        t = gFighterStats[gCommandUser].unk24 * (v + 100) / 100;
        gPendingDamage[gCommandTarget] = t;
        gFighterStatus[gCommandUser].unkC++;
    } else {
        gFighterStatus[gCommandTarget].unk18++;
        gFighterStatus[gCommandUser].unk14 -= 5;
    }
}
