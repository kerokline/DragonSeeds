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

extern s16 D_800EDB7C[];
extern s32 D_800EDB58;
extern Struct_80091DF8 D_80091DF8[];
extern s32 D_8008D610[];
extern Struct_80092028 D_80092028;
extern s32 D_800EDC00;

/* US 0x800BCB40 */
void func_800BCB40(void) {
    s32 x;
    s32 z;
    s32 r;
    s32 t;
    s32 u;

    if (D_800EDB7C[0] == -1 && D_800EDB7C[1] == D_800EDB7C[0]) {
        if (D_800EDB58 < 0) {
            x = D_80091DF8[2].unk18;
            z = D_80091DF8[2].unk20;
            D_800EDB58 &= 0x7FFFFFFF;
            D_8008D610[22] = 5;
            r = D_8008D610[2] * 500 + 0x8FC;
            if (D_80091DF8[1].unk20 == 0) {
                t = ((r * func_800340D0(D_80092028.unk12 + 0x800)) >> 12) + x;
                u = ((r * func_800341A0(D_80092028.unk12 + 0x800)) >> 12) + z;
                x += (t - x) / 2;
                D_80091DF8[0].unk20 >>= 1;
                D_80091DF8[1].unk20 = -D_80091DF8[0].unk20;
                z += (u - z) / 2;
            }
            if (D_80091DF8[0].unk20 == 0) {
                t = ((r * func_800340D0(D_80092028.unk12)) >> 12) + x;
                u = ((r * func_800341A0(D_80092028.unk12)) >> 12) + z;
                x += (t - x) / 2;
                D_80091DF8[1].unk20 >>= 1;
                D_80091DF8[0].unk20 = -D_80091DF8[1].unk20;
                z += (u - z) / 2;
            }
            D_80091DF8[2].unk18 = x;
            D_80091DF8[2].unk20 = z;
        }
        if (D_8008D610[22] >= 0) {
            if (D_80092028.unk2 == 0x800 && D_80092028.unkA != 0) {
                D_80092028.unkA -= 0x40;
                if (D_80092028.unkA > 0) {
                    return;
                }
                D_80092028.unkA = 0;
                D_8008D610[22] = -1;
                D_800EDB58 = 0;
                D_800EDC00 &= ~0x200;
            }
            if (D_80092028.unkA == 0 && D_80092028.unk2 != 0x800) {
                D_80092028.unk2 += 0x40;
                if (D_80092028.unk2 >= 0x800) {
                    D_80092028.unk2 = 0x800;
                    D_8008D610[22] = -1;
                    D_800EDB58 = 0;
                    D_800EDC00 &= ~0x400;
                }
            }
        }
    }
}
