#include "vs.h"

s32 rcos(s32 a);
s32 rsin(s32 a);

/* US 0x800BCDE0 */
void Battle_EvadeCircle(void) {
    s32 s;
    s32 o;
    s32 r;
    s32 a;
    s32 v;
    s32 w;

    s = gEvadeState & 1;
    if (gFighterAnim[s].unk4 < gEvadeStartFrames[gFighterAnim[s].unk0]) {
        return;
    }
    if (gEvadeState < 0) {
        gEvadeState &= 0x7FFFFFFF;
        gBattleState[22] = 20;
        a = gModelRots[2].vy;
        gBattleState[21] = a;
        r = gModelCoords[s].coord.t[2];
        o = s ^ 1;
        gModelCoords[o].coord.t[2] -= r;
        gModelCoords[s].coord.t[2] = 0;
        v = (r * rcos(a)) >> 12;
        w = (r * rsin(a)) >> 12;
        gModelCoords[2].coord.t[2] += v;
        gModelCoords[2].coord.t[0] += w;
        gFighterStatus[o].unk18++;
        if (gCommands[s][gBattleRound] == 3) {
            gFighterStatus[s].unkC--;
        } else {
            gFighterStatus[s].unk10--;
        }
        gPendingDamage[s ^ 1] = -1;
        gCamMode = s + 13;
        gNormalSpeed = 0;
#ifdef VERSION_JP
        gBattleFlags |= 0x00100000;
#endif
        if (gCommands[0][gBattleRound] == 4 || gCommands[1][gBattleRound] == 4) {
            gBattleFlags &= ~0x02000000;
        }
        gSeRequest[s] = gEvadeSounds[s];
    }
    if (gBattleState[22] >= 0) {
        gBattleState[22]--;
        gModelRots[2].vy += gEvadeTurns[s];
    } else {
        gCamMode = 0;
        gCamOrbitMotion = 1;
        gNormalSpeed = -1;
#ifdef VERSION_JP
        gBattleFlags &= ~0x00100000;
#endif
        gEvadeState = 0x80000004;
        if (gFlashMode == 3) {
            gFlashMode = -1;
        }
    }
    /* REFACTOR(view): retail reads the low half of the word. */
    gModelRots[s].vy = *(u16 *)&gBattleState[21] - gModelRots[2].vy + gEvadeTurns[s + 2];
}
