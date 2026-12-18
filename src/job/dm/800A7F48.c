#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} Sprite;

typedef struct {
    u8 pad0[0x24];
    Sprite a;
    Sprite b;
} S2758;

typedef struct {
    s32 unk0[5];
} S20;

extern S2758 D_800C2758;
extern S20 D_8008A7D8[];
extern s16 D_800972FC;
void func_800A82E0(Sprite *, s32, u16, u8, u8, s16, s16);
void func_80035E30(Sprite *, S20 *, s32);

/* US 0x800A7F48 (JOB/DM.X) */
s32 func_800A7F48(s32 arg0) {
    s16 i;

    for (i = 0; i < 2; i++) {
        func_800A82E0(&D_800C2758.a, 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        D_800C2758.a.unk8 = 0x100 - i * 192;
        D_800C2758.a.unk4 = i * 256 - 0xA0;
        D_800C2758.a.unk6 = -0x78;
        if (arg0 != 0) {
            if (D_800C2758.a.unkA > 16) {
                D_800C2758.a.unkA--;
                D_800C2758.a.unkF = -D_800C2758.a.unkA;
            } else {
                D_800C2758.a.unkA = 16;
                D_800C2758.a.unkF = 0xF0;
            }
        } else if (D_800C2758.a.unkA == 16) {
            D_800C2758.a.unkF = 0xF0;
        }
        func_80035E30(&D_800C2758.a, &D_8008A7D8[D_800972FC], 1);
        func_800A82E0(&D_800C2758.b, 0x1000000, i * 2 + 0x18, 0, 0, 0x2C0, 0x1F1);
        D_800C2758.b.unk8 = 0x100 - i * 192;
        D_800C2758.b.unk4 = i * 256 - 0xA0;
        if (arg0 != 0) {
            if (D_800C2758.b.unkA < 0xF0) {
                D_800C2758.b.unkA++;
                D_800C2758.b.unk6--;
            }
        }
        func_80035E30(&D_800C2758.b, &D_8008A7D8[D_800972FC], 1);
    }
    return D_800C2758.b.unkA == 0xF0;
}
