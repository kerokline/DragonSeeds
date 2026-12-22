#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

extern Struct_800EDBB8 gFighterAnim[];
extern s32 gFighterMotionData[];

/* US 0x800C4680 */
void Fighter_SetAnim(s32 arg0, s32 arg1) {
    s32 *e;
    gFighterAnim[arg0].unk0 = arg1;
    gFighterAnim[arg0].unk4 = 0;
    e = (s32 *)(gFighterMotionData[arg0] + gFighterAnim[arg0].unk0 * 8);
    /* REFACTOR(count): *e++ is one more reference for e. It decides the v0/v1 tie in local allocation. */
    gFighterAnim[arg0].unkC = *e++;
    gFighterAnim[arg0].unk8 = *e;
    gFighterAnim[arg0].unk10 = *(s16 *)(*(s32 *)(gFighterMotionData[arg0] + 0x60) + gFighterMotionData[arg0] + 2);
}
