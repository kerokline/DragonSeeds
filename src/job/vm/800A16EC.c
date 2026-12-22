#include "common.h"
#include "exe.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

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
    lv = E.unk6F[0].unk0;
    if (lv > 100) {
        lv = 100;
    }
    b = gWeaponStats[lv].unk2 * 100;
    lv = E.unk6F[0].unk0;
    c = E.unk3E * 100 + E.unk40;
    d = E.unk36 * 100 + E.unk38;
    if (lv > 100) {
        lv = 100;
    }
    f = gWeaponStats[lv].unk6 * 100 + gWeaponStats[lv].unk8;
    lv = E.unk6F[1].unk0;
    if (lv > 78) {
        lv = 78;
    }
    g = gReflectorStats[lv].unk6 * 100 + gReflectorStats[lv].unk8;
    v = (a + b * 3) / 2000;
    if (v >= 1000) {
        v = 999;
    }
    E.unk64 = v;
    lv = E.unk6F[0].unk0;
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
