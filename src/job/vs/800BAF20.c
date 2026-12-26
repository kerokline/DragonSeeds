#include "vs.h"

s32 rand(void);

/* US 0x800BAF20 */
void Ai_PickCommands(s32 arg0, s32 arg1, s32 arg2) {
    s32 idx;
    s32 j;
    s32 k;
    s32 v;
    s32 level;
    s16 r;

    if (gCommandInput[arg0][arg1] == -1) {
        if (!(rand() & 0x1F) || gCommandInput[arg0 ^ 1][1] != -1) {
            r = rand() & 0x3FF;
            level = (gBattleState[15] >> (arg0 * 16)) & 0xFFFF;
            j = 0;
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            v = (gFighterStats[arg0 ^ 1].unk4 == 0) * 2;
            if (gFighterStats[arg0].unk4 == 0) {
                v++;
            }
            for (; gCommandInput[arg0][arg1] <= 0; j++) {
                r -= gAiCommandWeights[gAiSettings[arg0 + 1]][v][level][j];
                if (r < 0) {
                    gCommandInput[arg0][arg1] = gButtonCommands[j];
                    if (j == 0) {
                        gBattleState[15] -= 1 << (arg0 * 16);
                    }
                    if (j == 1) {
                        gBattleState[15] += 1 << (arg0 * 16);
                    }
                }
            }
            if (arg1 != 0) {
                if (gCommandInput[arg0][0] == 1 && gCommandInput[arg0][1] == 2) {
                    gCommandInput[arg0][1] = -1;
                    gBattleState[15] -= 1 << (arg0 * 16);
                }
                if (gCommandInput[arg0][0] == 2 && gCommandInput[arg0][1] == 1) {
                    gCommandInput[arg0][1] = -1;
                    gBattleState[15] += 1 << (arg0 * 16);
                }
                if (gCommandInput[arg0][0] == 2 && gCommandInput[arg0][1] == 3) {
                    gCommandInput[arg0][1] = -1;
                }
                if (gCommandInput[arg0][0] == 3 && gCommandInput[arg0][1] == 1) {
                    gCommandInput[arg0][1] = -1;
                    gBattleState[15] += 1 << (arg0 * 16);
                }
            }
        }
    }
    if (gBattleFlags & gPadControlBits[arg0 ^ 1]) {
        if (arg2 == 0 && gCommandInput[arg0 ^ 1][1] != -1) {
            FighterStatus *hp = gFighterStatus;
            FighterStats *stats = gFighterStats;

            level = hp[arg0 ^ 1].unk0 * 100 / stats[arg0 ^ 1].unkC;
            if (gAiCounterHpLimits[gAiSettings[0]] < level && (rand() & 0xFF) < gAiCounterChances[gAiSettings[0]]) {
                arg2 = 1;
                gAiMood[arg0] = 1;
            }
        }
    }
    if (arg2 != 0 && gCommandInput[arg0 ^ 1][1] != -1) {
        gBattleState[15] = gBattleState[2] + (gBattleState[2] << 16);
        idx = (gFighterStats[arg0 ^ 1].unk4 == 0) * 2;
        if (gFighterStats[arg0].unk4 == 0) {
            idx++;
        }
        level = (gBattleState[15] >> (arg0 * 16)) & 0xFFFF;
        if (gBattleSetup.unk2 == 0 && gBattleState[0] < 900) {
            arg2 = 3;
        }
        for (k = 0; k < 2; k++) {
            level += gAiRangeSteps[gCommandInput[arg0 ^ 1][k]];
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            r = rand() & 0x3FF;
            v = gCommandInput[arg0 ^ 1][k] - 1;
            for (j = 0; r >= 0; j++) {
                r -= gAiCounterWeights[arg2 - 1][idx][level][v][j];
                if (r < 0) {
                    gCommandInput[arg0][k] = gButtonCommands[j];
                    if (j == 0) {
                        level--;
                        gBattleState[15] -= 1 << (arg0 * 16);
                    }
                    if (j == 1) {
                        level++;
                        gBattleState[15] += 1 << (arg0 * 16);
                    }
                }
            }
        }
    }
}
