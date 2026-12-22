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
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC[4];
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
extern s32 gPendingDamage[];

/* US 0x800BBC78 */
void Battle_CmdSpecial(void) {
    s32 v;
    s32 t;
    s32 r;
    s32 a;
    s32 b;
    s32 c;

    if (D_800EE5B8[gCommandUser].unk4 <= 0) {
        return;
    }
    if (gCommands[gCommandTarget][gBattleRound] == 3 && D_8008D618 == 0 &&
        !(gBattleFlags & D_800C7968[gCommandUser])) {
        return;
    }
    v = (((func_80049D70() & 0xFF) * 11) >> 8) - 5;
    v += gFighterStatus[gCommandUser].unk14;
    switch (D_800EE5B8[gCommandUser].unk0) {
        case 0:
            a = D_800EE5B8[gCommandTarget].unk0;
            if (a == 1) {
                v -= 10;
            }
            if (a == 2) {
                v += 10;
            }
            break;
        case 1:
            b = D_800EE5B8[gCommandTarget].unk0;
            if (b == 2) {
                v -= 10;
            }
            if (b == 0) {
                v += 10;
            }
            break;
        case 2:
            c = D_800EE5B8[gCommandTarget].unk0;
            if (c == 0) {
                v -= 10;
            }
            if (c == 1) {
                v += 10;
            }
            break;
    }
    t = D_800EE5B8[gCommandUser].unk8 * (v + 100) / 100;
    gPendingDamage[gCommandTarget] = t;
    if (gCommands[gCommandTarget][gBattleRound] == 5) {
        return;
    }
    gFighterStatus[gCommandUser].unk10++;
    if (gAiMood[gCommandUser] == 1 || gAiMood[gCommandTarget] == 2) {
        return;
    }
    r = (func_80049D70() & 0xFF) * 100;
    t = r >> 8;
    if (gAiMood[gCommandUser] == 2 || gAiMood[gCommandTarget] == 1) {
        t = r >> 9;
    }
    if (D_800EE5B8[gCommandTarget].unk1C >= t) {
        gEvadeState = 0x40000000;
        gBattleFlags |= D_800C7968[gCommandTarget];
        if ((gBattleFlags & D_800C7968[gCommandUser]) && gCommands[gCommandTarget][gBattleRound] == 3) {
            gPendingDamage[gCommandTarget] = -1;
            gFighterStatus[gCommandUser].unk10--;
        }
    }
}
