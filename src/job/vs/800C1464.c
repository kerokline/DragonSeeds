#include "vs.h"

void Fighter_SetAnim(s32 arg0, s32 arg1);

/* US 0x800C1464 */
void Fighter_StepAnims(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (gBattleFlags & gAnimRunBits[i]) {
            gFighterAnim[i].unk4++;
            if (gFighterAnim[i].unk4 >= gFighterAnim[i].unk8) {
                if (gFighterAnim[i].unk0 != 8) {
                    gModelCoords[i].coord.t[2] += gBattleState[gFighterPushSlots[i]];
                    gBattleState[gFighterPushSlots[i]] = 0;
                    Fighter_SetAnim(i, 0);
                } else {
                    gBattleFlags &= ~gAnimRunBits[i];
                    gFighterAnim[i].unk4 = gFighterAnim[i].unk8 - 1;
                }
            }
        }
    }
}
