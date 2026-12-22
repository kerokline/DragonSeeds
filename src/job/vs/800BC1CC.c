#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

extern s32 gCommandUser;
extern s32 gPendingDamage[];
extern s32 D_800C7968[];
extern Struct_800EEDF8 gFighterStatus[];
extern s32 gBattleFlags;

/* US 0x800BC1CC */
void Battle_CmdWait(void) {
    if (gPendingDamage[gCommandUser] == -1 || (gBattleFlags & D_800C7968[gCommandUser])) {
        gFighterStatus[gCommandUser].unk14 += 10;
    }
}
