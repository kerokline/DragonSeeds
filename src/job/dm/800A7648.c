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
    s32 unk0[5];
} S20;

extern Sprite D_800C2758[];
extern s32 D_800C274C;
extern s16 D_800C2818[];
extern s16 D_800C2848[];
extern s32 D_800C2874;
extern S20 D_8008A7D8[];
extern s16 D_800972FC;
void func_800A82E0(Sprite *, s32, u16, u8, u8, s16, s16);
void func_80035E30(Sprite *, S20 *, s32);

#ifdef VERSION_JP
#define TOP_Y 0x19
#define HOLD_FRAMES 0x40
#else
#define TOP_Y 0x39
#define HOLD_FRAMES 0x80
#endif

/* US 0x800A7648 (JOB/DM.X) */
s32 func_800A7648(u16 (*arg0)[2], s32 arg1) {
    s16 i;

    if (arg1 == 0 || D_800C2818[3] - (D_800C2874 >> 4) >= TOP_Y) {
        D_800C274C = 0;
        D_800C2874 += 9;
    } else {
        D_800C274C++;
    }
    for (i = 0; arg0[i][0] + arg0[i][1] != 0; i++) {
        func_800A82E0(D_800C2758, 0x50000000, arg0[i][0], 0, arg0[i][1] * 24, 0x3B0, 0x1E0);
        D_800C2758[0].unk8 = 0x100;
        D_800C2758[0].unkA = 0x18;
        D_800C2758[0].unk4 = -0x80;
        D_800C2758[0].unk6 = D_800C2818[i] - (D_800C2874 >> 4);
        if (D_800C2818[i] - (D_800C2874 >> 4) < -16 && D_800C2848[i] != 0 && arg1 == 0) {
            D_800C2848[i] -= 2;
        } else if (D_800C2818[i] - (D_800C2874 >> 4) < 0x30 && D_800C2848[i] < 0xFE) {
            D_800C2848[i] += 2;
        }
        D_800C2758[0].unk14 = D_800C2758[0].unk15 = D_800C2758[0].unk16 = D_800C2848[i];
        if ((u16)(D_800C2758[0].unk6 + 0x77) < 0xEF && arg0[i][0] != 0) {
            func_80035E30(D_800C2758, &D_8008A7D8[D_800972FC], 0);
        }
    }
    if (D_800C2758[0].unk6 < -0x57 || D_800C274C > HOLD_FRAMES) {
        return 1;
    }
    return 0;
}
