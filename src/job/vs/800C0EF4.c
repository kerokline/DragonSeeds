#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDB80;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EDBE0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct_8008C8A0;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct_8008A790;

s32 func_800341A0(s32 a);
s32 func_80049D70(void);

extern s32 D_800EDB40;
extern Struct_800EDB80 D_800EDB80;
extern Struct_800EDBE0 D_800EDBE0;
extern Struct_800EDBB8 D_800EDBB8[];
extern s32 D_800C9178[];
extern s32 D_800C9188[];
extern s32 D_800EF0E8;
extern GsCOORDINATE2 D_80091DF8[];
extern Struct_8008C8A0 D_8008C8A0[];
extern Struct_8008A790 D_8008A790;

/* US 0x800C0EF4. One local, m, holds the state and then the random index.
   With a new local for the index, its register is v0, not v1. */
void func_800C0EF4(void) {
    s32 a;
    s32 s;
    s32 m;

    m = D_800EDB40;
    switch (m) {
    case 1:
        a = (D_800EDB80.unk0 + 8) & 0xFFF;
        D_800EDB80.unk0 = a;
        if (a == 0 || a == 0x800) {
            m = func_80049D70() & 3;
            D_800EDB80.unk4 = D_800C9178[m];
        }
        D_800EDBE0.unk2 = ((func_800341A0(D_800EDB80.unk0) * 0x2E8 >> 12) + 0x400) & 0xFFF;
        D_800EDBE0.unk0 = D_800EDB80.unk4 +
                          (D_800EDB80.unk4 * func_800341A0((D_800EDB80.unk0 * 2 + 0x800) & 0xFFE) >> 12);
        break;
    case 4:
        D_800EDBE0.unk2 = (D_800EDBE0.unk2 + D_800C9188[D_800EF0E8 & 1]) & 0xFFF;
        D_800EDBE0.unk0 = 0xC0;
        s = D_800EF0E8 & 1;
        D_8008A790.unkC = D_80091DF8[D_800EF0E8 - 8].t[0];
        D_8008A790.unk10 = -D_8008C8A0[s].unk2;
        if (s != 0) {
            D_8008A790.unk14 = D_80091DF8[1].t[2] - D_80091DF8[5].t[2];
        } else {
            D_8008A790.unk14 = D_80091DF8[0].t[2] + D_80091DF8[4].t[2];
        }
        break;
    case 5:
        D_8008A790.unkC = D_80091DF8[D_800EF0E8 & 1].t[0];
        D_8008A790.unk10 = -D_800EDBB8[D_800EF0E8 & 1].unk10;
        D_800EDB40 = 6;
        D_8008A790.unk14 = D_80091DF8[D_800EF0E8 & 1].t[2];
        /* fallthrough */
    case 6:
        D_800EDBE0.unk2 = (D_800EDBE0.unk2 + D_800C9188[D_800EF0E8 & 1]) & 0xFFF;
        D_800EDBE0.unk0 = 0xC0;
        break;
    }
}
