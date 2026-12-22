#include "common.h"

extern s32 gBattleRound;
extern s32 gCommandTarget;
extern s32 gCommandUser;
extern s32 gCommands[][2];
extern s32 D_8008D610[];
extern s32 D_800C8D44[];
extern s32 D_800C8D4C[];

/* US 0x800BB850 */
void Battle_CmdRetreat(void) {
    if (gCommands[gCommandTarget][gBattleRound] != 1) {
        if (D_8008D610[2] == 2) {
            gCommands[gCommandUser][gBattleRound] = 6;
        } else {
            D_8008D610[2]++;
            D_8008D610[D_800C8D44[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
        }
    } else {
        D_8008D610[D_800C8D44[gCommandUser]] = D_800C8D4C[gCommandUser ^ 1];
    }
}
