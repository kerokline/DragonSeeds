#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Struct_800EEDF8;

typedef struct {
    s32 unk0[7];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[5];
} Struct_800EE5B8;

s32 func_80049D70(void);

extern s32 D_8008D618;
extern s16 gAiMood[];
extern s32 gCommandUser;
extern s32 gCommandTarget;
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gBattleRound;
extern s32 gCommands[][2];
extern s32 gEvadeState;
extern s32 gBattleFlags;
extern s32 D_800C7968[];
extern Struct_800EEDF8 gFighterStatus[];
extern s32 D_800C8D54[];
extern s32 gPendingDamage[];

/* US 0x800BB920 */
void Battle_CmdAttack(void) {
    s32 r;
    s32 t;
    s32 v;

    if (D_8008D618 == 0) {
        if (gAiMood[gCommandUser] != 1 && gAiMood[gCommandTarget] != 2) {
            r = (func_80049D70() & 0xFF) * 100;
            t = r >> 8;
            if (gAiMood[gCommandUser] == 2 || gAiMood[gCommandTarget] == 1) {
                t = r >> 9;
            }
            if (D_800EE5B8[gCommandTarget].unk1C >= t &&
                gCommands[gCommandTarget][gBattleRound] != 3) {
                gEvadeState = 0x40000000;
                gBattleFlags |= D_800C7968[gCommandTarget];
                gFighterStatus[gCommandUser].unk14 -= 5;
            }
        }
        v = (((func_80049D70() & 0xFF) * 21) >> 8) - 10;
        v += gFighterStatus[gCommandUser].unk14;
        t = (u32)((func_80049D70() & 0xFF) * 25) >> 6;
        if (t < D_800EE5B8[gCommandUser].unk28 &&
            !(gBattleFlags & D_800C7968[gCommandTarget])) {
            v += 50;
            gBattleFlags |= D_800C8D54[gCommandUser];
        }
        t = D_800EE5B8[gCommandUser].unk24 * (v + 100) / 100;
        gPendingDamage[gCommandTarget] = t;
        gFighterStatus[gCommandUser].unkC++;
    } else {
        gFighterStatus[gCommandTarget].unk18++;
        gFighterStatus[gCommandUser].unk14 -= 5;
    }
}
