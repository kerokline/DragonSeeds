// 7 diffs (unchanged from r4), first: sched2 places li t4,0x1E7 at +0xE4, retail at +0xFC after lw D_8010DDF0. Variant with scalar flag word: w/c.c (also 7).
#include "sm.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk8;

extern Unk24 D_8010DB78[];
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DCC0[];
extern Unk24 D_8010DDF0[];
extern Unk24 D_8010DE60[];
extern Unk24 D_8010DEA8[];
extern Unk24 D_8010DF18[];
extern UnkAE40 gMiniGame;
extern Unk8 D_8010CD90[];

/* US 0x800D9344 */
void MuscleGame_ResetRound(void) {
    s32 flag = 0x8000000;

    D_8010DB78[0].unk6 = 0x78;
    D_8010DB78[1].unk6 = 0x78;
    D_8010DEA8[1].unk4 = -8;
    D_8010DEA8[1].unk6 = -0x30;
    D_8010DE60[1].unk4 = 0x38;
    D_8010DE60[1].unk6 = -0x40;
    D_8010DF18[1].unk4 = 0x78;
    D_8010DF18[1].unk6 = -0x30;
    D_8010DCC0[0].unk4 = -0x10;
    D_8010DCC0[0].unk6 = -0x5C;
    D_8010DCC0[1].unk4 = 0x30;
    D_8010DCC0[1].unk6 = -0x6C;
    D_8010DCC0[2].unk4 = 0x70;
    D_8010DCC0[2].unk6 = -0x5C;
    gMiniGame.unk18 = 0;
    gMiniGame.unk1C = 0;
    D_8010DDF0[0].unkC = 0xA;
    D_8010DDF0[0].unk6 = 0;
    D_8010DDF0[0].unk4 = -0x28;
    D_8010DDF0[0].unk10 = 0x3A0;
    D_8010DDF0[0].unk12 = 0x1E8;
    D_8010DDF0[0].unk1C = 0x1000;
    D_8010DDF0[0].unk1E = 0x1000;
    D_8010DDF0[0].unk0 = D_8010DDF0[0].unk0 | (flag | 0x40);
    D_8010DDF0[0].unkE = D_8010CD90[11].unk0;
    D_8010DDF0[0].unkF = D_8010CD90[11].unk2 + 0xA0;
    D_8010DDF0[0].unk8 = D_8010CD90[11].unk4;
    D_8010DDF0[0].unkA = D_8010CD90[11].unk6;
    D_8010DDF0[0].unk20 = 0;
    D_8010DEA8[0].unkC = 0xA;
    D_8010DEA8[0].unk4 = -0x20;
    D_8010DEA8[0].unk6 = -0x30;
    D_8010DEA8[0].unk10 = 0x3A0;
    D_8010DEA8[0].unk12 = 0x1E7;
    D_8010DEA8[0].unk1E = 0x1000;
    D_8010DEA8[0].unk1C = 0x1000;
    D_8010DEA8[0].unk20 = 0;
    D_8010DE60[0].unkC = 0xA;
    D_8010DE60[0].unk4 = 0;
    D_8010DE60[0].unk6 = -0x38;
    D_8010DE60[0].unk10 = 0x3A0;
    D_8010DE60[0].unk12 = 0x1E7;
    D_8010DEA8[0].unk0 = D_8010DEA8[0].unk0 | (flag | 0x40);
    D_8010DEA8[0].unkE = D_8010CD90[8].unk0;
    D_8010DEA8[0].unkF = D_8010CD90[8].unk2 + 0xA0;
    D_8010DEA8[0].unk8 = D_8010CD90[8].unk4;
    D_8010DEA8[0].unkA = D_8010CD90[8].unk6;
    D_8010DE60[0].unk0 = D_8010DE60[0].unk0 | (flag | 0x40);
    D_8010DE60[0].unkE = D_8010CD90[9].unk0;
    D_8010DE60[0].unkF = D_8010CD90[9].unk2 + 0xA0;
    D_8010DE60[0].unk8 = D_8010CD90[9].unk4;
    D_8010DE60[0].unkA = D_8010CD90[9].unk6;
    D_8010DE60[0].unk1E = 0x1000;
    D_8010DE60[0].unk1C = 0x1000;
    D_8010DE60[0].unk20 = 0;
    D_8010DF18[0].unkC = 0xA;
    D_8010DF18[0].unk4 = 0x20;
    D_8010DF18[0].unk6 = -0x30;
    D_8010DF18[0].unk10 = 0x3A0;
    D_8010DF18[0].unk12 = 0x1E7;
    D_8010DF18[0].unk1E = 0x1000;
    D_8010DF18[0].unk1C = 0x1000;
    D_8010DF18[0].unk20 = 0;
    D_8010DDF0[0].unk4 = -0x28;
    D_8010DDF0[0].unk6 = 0;
    D_8010DEA8[0].unk4 = -0x20;
    D_8010DEA8[0].unk6 = -0x30;
    D_8010DE60[0].unk4 = 0;
    D_8010DE60[0].unk6 = -0x38;
    D_8010DF18[0].unk4 = 0x20;
    D_8010DF18[0].unk6 = -0x30;
    D_8010DC50[2].unk4 = 0x18;
    D_8010DC50[2].unk6 = -0x48;
    D_8010DC50[1].unk4 = -8;
    D_8010DC50[1].unk6 = -0x50;
    D_8010DC50[0].unk4 = -0x28;
    D_8010DF18[0].unk0 = D_8010DF18[0].unk0 | (flag | 0x40);
    D_8010DF18[0].unkE = D_8010CD90[10].unk0;
    D_8010DF18[0].unkF = D_8010CD90[10].unk2 + 0xA0;
    D_8010DF18[0].unk8 = D_8010CD90[10].unk4;
    D_8010DF18[0].unkA = D_8010CD90[10].unk6;
    D_8010DC50[0].unk6 = -0x48;
}
