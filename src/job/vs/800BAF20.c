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
                r -= D_800C7F7C[D_800EE0C0[arg0 + 1]][v][level][j];
                if (r < 0) {
                    gCommandInput[arg0][arg1] = D_800C7F40[j];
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
    if (gBattleFlags & D_800C7F5C[arg0 ^ 1]) {
        if (arg2 == 0 && gCommandInput[arg0 ^ 1][1] != -1) {
            FighterStatus *hp = gFighterStatus;
            FighterStats *stats = gFighterStats;

            level = hp[arg0 ^ 1].unk0 * 100 / stats[arg0 ^ 1].unkC;
            if (D_800C8D20[D_800EE0C0[0]] < level && (rand() & 0xFF) < D_800C8D18[D_800EE0C0[0]]) {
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
            level += D_800C8CFC[gCommandInput[arg0 ^ 1][k]];
            if ((s16)level < 0) {
                level = 0;
            }
            if ((s16)level >= 3) {
                level = 2;
            }
            r = rand() & 0x3FF;
            v = gCommandInput[arg0 ^ 1][k] - 1;
            for (j = 0; r >= 0; j++) {
                r -= D_800C82DC[arg2 - 1][idx][level][v][j];
                if (r < 0) {
                    gCommandInput[arg0][k] = D_800C7F40[j];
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
