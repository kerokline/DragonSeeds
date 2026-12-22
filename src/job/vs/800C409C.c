#include "common.h"
#include "exe.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_8009E674;

void Pad_SetVibration(s32 arg0, s32 arg1, s32 arg2);

extern Struct_800EDBA8 gVibration[];
extern s32 gBattleFlags;
extern Struct_8009E674 D_8009E674[];

/* US 0x800C409C */
void Battle_UpdateVibration(void) {
    s32 i;
    s32 x;

    if (gBattleSetup.unk2 != 2) {
        gVibration[1].unk0 = -1;
    }
    for (i = 0; i < 2; i++) {
        x = gVibration[i].unk0;
        if (x == -1) {
            Pad_SetVibration(i, 0, 0);
            Pad_SetVibration(i, 1, 0);
            continue;
        }
        if (!(gBattleFlags & 0x800000)) {
            gVibration[i].unk0 = -1;
            continue;
        }
        switch (x & 0xFFFF) {
        case 0:
        case 1:
            if (!(x & 0x80000000)) {
                gVibration[i].unk4 = D_8009E674[x | 0x80000000].unk0;
                gVibration[i].unk0 = x | 0x80000000;
            }
            Pad_SetVibration(i, 0, D_8009E674[gVibration[i].unk0].unk4);
            Pad_SetVibration(i, 1, D_8009E674[gVibration[i].unk0].unk8);
            if (--gVibration[i].unk4 < 0) {
                gVibration[i].unk0 = -1;
            }
            break;
        case 2:
            if (!(x & 0x80000000)) {
                gVibration[i].unk0 = x | 0x80000000;
                gVibration[i].unk4 = 0;
                Pad_SetVibration(i, 1, 0x96);
            }
            Pad_SetVibration(i, 0, 1);
            if ((gVibration[i].unk4 & 0xFFFF) >= 11) {
                Pad_SetVibration(i, 1, 0);
            }
            if ((gVibration[i].unk4 & 0xFFFF) >= 17) {
                gVibration[i].unk0 = -1;
            }
            gVibration[i].unk4++;
            break;
        case 3:
            if (!(x & 0x80000000)) {
                gVibration[i].unk0 = x | 0x80000000;
                gVibration[i].unk4 = 0xB4;
            }
            Pad_SetVibration(i, 1, gVibration[i].unk4);
            if (!(gVibration[i].unk4 & 3)) {
                gVibration[i].unk4 ^= 0x10000;
                Pad_SetVibration(i, 0, gVibration[i].unk4 >> 16);
            }
            gVibration[i].unk4 -= 2;
            if ((s16)gVibration[i].unk4 <= 0) {
                gVibration[i].unk0 = -1;
            }
            break;
        }
    }
}
