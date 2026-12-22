#include "common.h"
#include "exe.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

void Fighter_SetAnim(s32 arg0, s32 arg1);

extern u32 gBattleFlags;
extern u32 D_800C9190[];
extern Struct_800EDBB8 gFighterAnim[];
extern s32 D_800C8D44[];

/* US 0x800C1464 */
void Fighter_StepAnims(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (gBattleFlags & D_800C9190[i]) {
            gFighterAnim[i].unk4++;
            if (gFighterAnim[i].unk4 >= gFighterAnim[i].unk8) {
                if (gFighterAnim[i].unk0 != 8) {
                    gModelCoords[i].coord.t[2] += D_8008D610[D_800C8D44[i]];
                    D_8008D610[D_800C8D44[i]] = 0;
                    Fighter_SetAnim(i, 0);
                } else {
                    gBattleFlags &= ~D_800C9190[i];
                    gFighterAnim[i].unk4 = gFighterAnim[i].unk8 - 1;
                }
            }
        }
    }
}
