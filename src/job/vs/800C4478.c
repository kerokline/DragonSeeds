#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

extern s32 gBattleRound;
extern s32 gCommands[];
extern Struct_800EEDF8 gFighterStatus[];
extern s32 gEvadeState;
extern s32 gBattleFlags;

/* US 0x800C4478 */
void Battle_EvadeBoth(void) {
    if (gCommands[gBattleRound] != 4) {
        gFighterStatus[0].unk14 += 5;
    }
    if (gCommands[gBattleRound] != 4) {
        gFighterStatus[1].unk14 += 5;
    }
    gEvadeState = 0;
    gBattleFlags &= ~0x600;
}
