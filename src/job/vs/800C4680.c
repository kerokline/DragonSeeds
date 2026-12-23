#include "vs.h"

/* US 0x800C4680 */
void Fighter_SetAnim(s32 arg0, s32 arg1) {
    s32 *e;
    gFighterAnim[arg0].unk0 = arg1;
    gFighterAnim[arg0].unk4 = 0;
    e = (s32 *)((u8 *)gFighterMotionData[arg0] + gFighterAnim[arg0].unk0 * 8);
    /* REFACTOR(count): *e++ is one more reference for e. It decides the v0/v1 tie in local allocation. */
    gFighterAnim[arg0].unkC = *e++;
    gFighterAnim[arg0].unk8 = *e;
    gFighterAnim[arg0].unk10 = *(s16 *)((u8 *)gFighterMotionData[arg0] + (*(s32 *)((u8 *)gFighterMotionData[arg0] + 0x60) + 2));
}
