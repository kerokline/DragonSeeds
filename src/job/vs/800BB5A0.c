#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0xC];
} Struct_800EEDF8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x8];
} Struct_800EE5B8;

extern s32 gBattlePhase;
extern s32 D_8008D660;
extern s32 gPendingDamage[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleRound;
extern s32 gCommands[][2];
extern s32 gCommandUser;
extern s32 gCommandTarget;
extern s32 gBattleFlags;
extern void (*gCommandFuncs[])(void);
extern void (*D_800EE0B8)(void);
extern Struct_800EEDF8 gFighterStatus[];

/* US 0x800BB5A0 */
void Battle_ResolveRound(void) {
    s32 n;
    s32 i;

    if (gBattlePhase < 0) {
        D_8008D660 = 0;
        gBattlePhase &= 0x7FFFFFFF;
        gPendingDamage[0] = -1;
        gPendingDamage[1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
    }
    gBattleRound = 0;
    if (gCommands[0][0] == -1) {
        gBattleRound = 1;
    }
    gCommandUser = 0;
    gCommandTarget = 1;
    gBattleFlags &= ~1;
    gBattleFlags &= ~2;
    n = gCommands[gCommandUser][gBattleRound];
    if (gCommands[gCommandTarget][gBattleRound] < n) {
        n = gCommands[gCommandTarget][gBattleRound];
        gCommandUser = 1;
        gCommandTarget = 0;
    }
    gBattleFlags &= ~0x600;
    gBattleFlags &= ~0x600000;
    D_800EE0B8 = gCommandFuncs[n];
    D_800EE0B8();
    n = gCommands[gCommandTarget][gBattleRound];
    gCommandUser = gCommandTarget;
    gCommandTarget ^= 1;
    D_800EE0B8 = gCommandFuncs[n];
    D_800EE0B8();
    gBattlePhase = 0x80000005;
    for (i = 0; i < 2; i++) {
        if (gFighterStatus[i].unk14 > 50) {
            gFighterStatus[i].unk14 = 50;
        }
        if (gFighterStatus[i].unk14 < -50) {
            gFighterStatus[i].unk14 = -50;
        }
    }
}
