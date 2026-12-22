#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    s32 unk2C;
    s32 unk30;
    u8 pad34[0xC];
} Struct_800EE5B8;

s32 func_80049D70(void);

extern s32 gBattleRound;
extern s32 gCommandTarget;
extern s32 gCommandUser;
extern s32 gCommands[][2];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 gPendingDamage[];

/* US 0x800BC098 */
void Battle_CmdReflect(void) {
    s32 t;

    if (gCommands[gCommandTarget][gBattleRound] == 4 && D_800EE5B8[gCommandTarget].unk4 > 0) {
        t = gPendingDamage[gCommandUser];
        gPendingDamage[gCommandUser] = -1;
        if (D_800EE5B8[gCommandUser].unk2C > 0) {
            t = t * ((((func_80049D70() & 0xFF) * 11) >> 8) - D_800EE5B8[gCommandUser].unk30 + 0x5F) / 100;
            gPendingDamage[gCommandTarget] = t;
        }
    }
}
