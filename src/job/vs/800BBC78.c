#include "vs.h"

s32 rand(void);

/* US 0x800BBC78 */
void Battle_CmdSpecial(void) {
    s32 v;
    s32 t;
    s32 r;
    s32 a;
    s32 b;
    s32 c;

    if (gFighterStats[gCommandUser].unk4 <= 0) {
        return;
    }
    if (gCommands[gCommandTarget][gBattleRound] == 3 && gBattleState[2] == 0 &&
        !(gBattleFlags & gEvadeBits[gCommandUser])) {
        return;
    }
    v = (((rand() & 0xFF) * 11) >> 8) - 5;
    v += gFighterStatus[gCommandUser].unk14;
    switch (gFighterStats[gCommandUser].unk0) {
        case 0:
            a = gFighterStats[gCommandTarget].unk0;
            if (a == 1) {
                v -= 10;
            }
            if (a == 2) {
                v += 10;
            }
            break;
        case 1:
            b = gFighterStats[gCommandTarget].unk0;
            if (b == 2) {
                v -= 10;
            }
            if (b == 0) {
                v += 10;
            }
            break;
        case 2:
            c = gFighterStats[gCommandTarget].unk0;
            if (c == 0) {
                v -= 10;
            }
            if (c == 1) {
                v += 10;
            }
            break;
    }
    t = gFighterStats[gCommandUser].unk8 * (v + 100) / 100;
    gPendingDamage[gCommandTarget] = t;
    if (gCommands[gCommandTarget][gBattleRound] == 5) {
        return;
    }
    gFighterStatus[gCommandUser].unk10++;
    if (gAiMood[gCommandUser] == 1 || gAiMood[gCommandTarget] == 2) {
        return;
    }
    r = (rand() & 0xFF) * 100;
    t = r >> 8;
    if (gAiMood[gCommandUser] == 2 || gAiMood[gCommandTarget] == 1) {
        t = r >> 9;
    }
    if (gFighterStats[gCommandTarget].unk1C >= t) {
        gEvadeState = 0x40000000;
        gBattleFlags |= gEvadeBits[gCommandTarget];
        if ((gBattleFlags & gEvadeBits[gCommandUser]) && gCommands[gCommandTarget][gBattleRound] == 3) {
            gPendingDamage[gCommandTarget] = -1;
            gFighterStatus[gCommandUser].unk10--;
        }
    }
}
