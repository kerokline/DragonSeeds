#include "common.h"

#ifdef VERSION_JP
/* JP (JP disc) has another layout of gSave (as in JOB/TM.X JP
   0x800A3B4C): 0xD80 bytes for each element, 0x72 for each entry, and the
   fields after the name 0x10 bytes lower. The fields keep their US names.
   The entry count is a guess. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3[0x23];
    /* 0x26 */ s16 unk36;
    /* 0x28 */ s16 unk38;
    /* 0x2A */ s16 unk3A;
    /* 0x2C */ s16 unk3C;
    /* 0x2E */ s16 unk3E;
    /* 0x30 */ s16 unk40;
    /* 0x32 */ s16 unk42;
    /* 0x34 */ s16 unk44;
    /* 0x36 */ u8 unk46[0x1C];
    /* 0x52 */ s16 unk62;
    /* 0x54 */ s16 unk64;
    /* 0x56 */ u8 unk66[9];
    /* 0x5F */ u8 unk6F;
    /* 0x60 */ u8 unk70[5];
    /* 0x65 */ u8 unk75;
    /* 0x66 */ u8 unk76[0xC];
} Entry;

typedef struct {
    u8 unk0[0x310];
    Entry unk320[23];
    u8 unkD4E[0x32];
} D_80084350_t;
#else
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
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

extern D_80084350_t gSave[];
extern Tbl gWeaponStats[];
extern Tbl gReflectorStats[];

/* The entry is indexed again in each access. A pointer local folds 0x320
   into the symbol, and retail does not. */
#ifdef VERSION_JP
#define E gSave[p].unk320[q]
#else
#define E gSave[arg0].unk320[q]
#endif

/* US 0x800A16EC (JOB/VM.X) */
void Dragon_CalcBattleStats(s32 arg0, s32 arg1) {
#ifdef VERSION_JP
    s32 p = arg0; /* JP: this copy also decides the temp registers. */
#endif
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
    b = gWeaponStats[lv].unk2 * 100;
    lv = E.unk6F;
    c = E.unk3E * 100 + E.unk40;
    d = E.unk36 * 100 + E.unk38;
    if (lv > 100) {
        lv = 100;
    }
    f = gWeaponStats[lv].unk6 * 100 + gWeaponStats[lv].unk8;
    lv = E.unk75;
    if (lv > 78) {
        lv = 78;
    }
    g = gReflectorStats[lv].unk6 * 100 + gReflectorStats[lv].unk8;
    v = (a + b * 3) / 2000;
    if (v >= 1000) {
        v = 999;
    }
    E.unk64 = v;
    lv = E.unk6F;
    if (lv < 100 && E.unk2 == gWeaponStats[lv].unkA) {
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
