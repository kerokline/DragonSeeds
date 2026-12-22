#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Struct_80092028;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[4];
    s32 unk20;
    u8 pad24[0x2C];
} Struct_80091DF8;

s32 func_800340D0(s32 arg0);
s32 func_800341A0(s32 arg0);

extern s16 gFxSeq[];
extern s32 gEvadeState;
extern Struct_80091DF8 gModelCoords[];
extern s32 D_8008D610[];
extern Struct_80092028 gModelRots;
extern s32 gBattleFlags;

/* US 0x800BCB40 */
void Battle_EvadeRealign(void) {
    s32 x;
    s32 z;
    s32 r;
    s32 t;
    s32 u;

    if (gFxSeq[0] == -1 && gFxSeq[1] == gFxSeq[0]) {
        if (gEvadeState < 0) {
            x = gModelCoords[2].unk18;
            z = gModelCoords[2].unk20;
            gEvadeState &= 0x7FFFFFFF;
            D_8008D610[22] = 5;
            r = D_8008D610[2] * 500 + 0x8FC;
            if (gModelCoords[1].unk20 == 0) {
                t = ((r * func_800340D0(gModelRots.unk12 + 0x800)) >> 12) + x;
                u = ((r * func_800341A0(gModelRots.unk12 + 0x800)) >> 12) + z;
                x += (t - x) / 2;
                gModelCoords[0].unk20 >>= 1;
                gModelCoords[1].unk20 = -gModelCoords[0].unk20;
                z += (u - z) / 2;
            }
            if (gModelCoords[0].unk20 == 0) {
                t = ((r * func_800340D0(gModelRots.unk12)) >> 12) + x;
                u = ((r * func_800341A0(gModelRots.unk12)) >> 12) + z;
                x += (t - x) / 2;
                gModelCoords[1].unk20 >>= 1;
                gModelCoords[0].unk20 = -gModelCoords[1].unk20;
                z += (u - z) / 2;
            }
            gModelCoords[2].unk18 = x;
            gModelCoords[2].unk20 = z;
        }
        if (D_8008D610[22] >= 0) {
            if (gModelRots.unk2 == 0x800 && gModelRots.unkA != 0) {
                gModelRots.unkA -= 0x40;
                if (gModelRots.unkA > 0) {
                    return;
                }
                gModelRots.unkA = 0;
                D_8008D610[22] = -1;
                gEvadeState = 0;
                gBattleFlags &= ~0x200;
            }
            if (gModelRots.unkA == 0 && gModelRots.unk2 != 0x800) {
                gModelRots.unk2 += 0x40;
                if (gModelRots.unk2 >= 0x800) {
                    gModelRots.unk2 = 0x800;
                    D_8008D610[22] = -1;
                    gEvadeState = 0;
                    gBattleFlags &= ~0x400;
                }
            }
        }
    }
}
