#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3[0x33];
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ u8 unk46[0x1C];
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 unk66[9];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
} Entry;

typedef struct {
    u8 unk0[0x320];
    Entry unk320[25];
    u8 unkFD2[0x2E];
} D_80084350_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

extern D_80084350_t D_80084350[];
extern Tbl D_800A97E4[];
extern Tbl D_800A9CA0[];

/* The entry is indexed again in each access. A pointer local folds 0x320
   into the symbol, and retail does not. */
#define E D_80084350[arg0].unk320[q]

/* US 0x800A16EC (JOB/VM.X) */
void func_800A16EC(s32 arg0, s32 arg1) {
    s32 q = arg1; /* This copy decides the temp registers. */
    s32 lv;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 f;
    s32 g;
    s32 v;
    s32 r;

    a = E.unk42 * 100 + E.unk44;
    lv = E.unk6F;
    if (lv > 100) {
        lv = 100;
    }
    b = D_800A97E4[lv].unk2 * 100;
    lv = E.unk6F;
    c = E.unk3E * 100 + E.unk40;
    d = E.unk36 * 100 + E.unk38;
    if (lv > 100) {
        lv = 100;
    }
    f = D_800A97E4[lv].unk6 * 100 + D_800A97E4[lv].unk8;
    lv = E.unk75;
    if (lv > 78) {
        lv = 78;
    }
    g = D_800A9CA0[lv].unk6 * 100 + D_800A9CA0[lv].unk8;
    v = (a + b * 3) / 2000;
    if (v >= 1000) {
        v = 999;
    }
    E.unk64 = v;
    lv = E.unk6F;
    if (lv < 100 && E.unk2 == D_800A97E4[lv].unkA) {
        v = E.unk64;
        v += v / 10;
        if (v >= 1000) {
            v = 999;
        }
        E.unk64 = v;
    }
    r = c * 25 / ((d + f + g) * 10);
    if (r < 0) {
        r = 0;
    }
    if (r >= 100) {
        r = 99;
    }
    E.unk62 = r;
}
