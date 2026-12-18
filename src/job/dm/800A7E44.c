#include "common.h"

typedef struct {
    u8 pad0[0x24];
    s32 sub[1];
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
} S2758;

typedef struct {
    s32 unk0[5];
} S20;

extern S2758 D_800C2758;
extern S20 D_8008A7D8[];
extern s16 D_800972FC;
void func_800A82E0(void *, s32, u16, u8, u8, s16, s16);
void func_80035E30(void *, S20 *, s32);

/* US 0x800A7E44 (JOB/DM.X) */
void func_800A7E44(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        func_800A82E0(D_800C2758.sub, 0x1000000, i * 2 + 0x15, 0, 0, 0x2C0, 0x1F0);
        D_800C2758.unk2E = 0xF0;
        D_800C2758.unk2C = 0x100 - i * 192;
        D_800C2758.unk28 = i * 256 - 0xA0;
        D_800C2758.unk2A = -0x78;
        func_80035E30(D_800C2758.sub, &D_8008A7D8[D_800972FC], 1);
    }
}
