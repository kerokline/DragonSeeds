#include "cm.h"

/* US 0x8009EFF0 (JOB/CM.X) */
s32 Team_CalcStat(s32 arg0, s32 arg1) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 lvl;
    s32 r;

    a = gRosterStats[arg1].unkA * 100;
    lvl = gRosterForms[arg1].unk0[4];
    if (lvl > 100) {
        lvl = 100;
    }
    b = gWeaponStats[lvl].unk2 * 100;
    c = gRosterStats[arg1].unkC * 100;
    d = gRosterStats[arg1].unk0 * 100 + gRosterStats[arg1].unk2;
    lvl = gRosterForms[arg1].unk0[4];
    if (lvl > 100) {
        lvl = 100;
    }
    e = gWeaponStats[lvl].unk6 * 100 + gWeaponStats[lvl].unk8;
    lvl = gRosterForms[arg1].unk0[5];
    if (lvl > 78) {
        lvl = 78;
    }
    f = gReflectorStats[lvl].unk6 * 100 + gReflectorStats[lvl].unk8;
    if (arg0 == 0) {
        r = (a + b * 3) / 2000;
        if (r > 999) {
            r = 999;
        }
        return r;
    } else {
        r = (c * 25) / ((d + e + f) * 10);
        if (r < 0) {
            r = 0;
        }
        if (r > 99) {
            r = 99;
        }
    }
    return r;
}
