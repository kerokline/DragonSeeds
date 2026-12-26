#include "vs.h"
#include "ps1_addr.h"

/* US 0x800BD118 */
void Battle_End(void) {
    s32 i;
    s32 j;

    if (gBattlePhase < 0) {
        if (gBattleFlags & 0x1000000) {
            gDemoFrame = 0x708;
        }
        gModelRots[0].vy = 0x800;
        gModelRots[1].vy = 0;
        gBattlePhase &= 0x7FFFFFFF;
        gBattleState[21] = 0x80000001;
        gNormalSpeed = -1;
        gBattleFlags &= ~0x600;
        gEvadeState = 0;
        if (gBattleSetup.unk2 == 2) {
            if (gBattleFlags & 0x8000) {
                gBattleState[21] = 0x80000002;
            } else {
                gBattleState[21] = 0x80000003;
            }
        }
    }
    gCurEndFunc = gBattleEndFuncs[PS1_INDEX(gBattleState[21])];
    gCurEndFunc();
    for (i = 0; i < 2; i++) {
        if (gFighterAnim[i].unk0 == 8 &&
            gFighterAnim[i].unk4 == gDefeatFxFrames[gFighterStats[i].unk38][gFighterStats[i].unk3C]) {
            gSeRequest[i] = gDefeatFxSounds[i];
            gFxSeq[i] = 0x8002;
            for (j = 0; j < 4; j++) {
                gFxAction[j][i] = 0;
            }
            if (!(gBattleFlags & 0x2000000)) {
                gBattleFlags |= 0x2000000;
                gFlashMode = 1;
                gFlashStep = 0x18;
                gFlashLevel = 0xFF;
            }
        }
    }
}
