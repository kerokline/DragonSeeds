#include "sm.h"

s32 Rng_Range(s32 arg0);
void printf(char *, ...);

/* US 0x800BE048. The copy of arg1 in save, k used again for record 0x2C in
   case 2, and w (not v) in the last block give the retail registers. */
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    s32 k;
    s32 n;
    s32 slot;
    s32 st;
    s32 r;
    s32 x;
    s32 q;
    s32 pr[3];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 v;
    s32 save;
    s32 w;

    /* REFACTOR(count): a copy of arg1. It goes to t2 when k has a1. */
    save = arg1;
    if (arg3 != 0) {
        for (k = 0; k < arg3; k++) {
            gSave[save].unk228[3] += 3;
            if (gSave[save].unk228[3] >= 24) {
                gSave[save].unk228[3] = 6;
                gSave[save].unk228[2]++;
                gShopStockAge[0]++;
                gShopStockAge[1]++;
                if (gSave[save].unk228[2] >= gMonthDays[gSave[save].unk228[1] - 1] + 1) {
                    gSave[save].unk228[2] = 1;
                    if (++gSave[save].unk228[1] >= 13) {
                        gSave[save].unk228[1] = 1;
                        if (++gSave[save].unk228[0] >= 10000) {
                            gSave[save].unk228[0] = 0;
                        }
                    }
                }
            }
        }
    }
    slot = arg2;
    for (n = 0; n < 2; n++) {
        if (gSave[save].unk320[slot].kind == 1 &&
            gDragonClassTable[(u8)(gSave[save].unk320[slot].stage[1] % 3)][gSave[save].unk320[slot].stage[0]] != 6) {
            gSave[save].unk320[slot].age[1] += arg3;
            if (gSave[save].unk320[slot].age[1] >= 6) {
                gSave[save].unk320[slot].age[1] -= 6;
                if (++gSave[save].unk320[slot].age[0] >= 1000) {
                    gSave[save].unk320[slot].age[0] = 999;
                }
                if (gSave[save].unk320[slot].awake == 0) {
                    st = gSave[save].unk320[slot].stage[0];
                    gSave[save].unk320[slot].awake = 1;
                    switch (st) {
                    case 0:
                        x = gSave[save].unk320[slot].unk66;
                        if (x >= 2) {
                            gSave[save].unk320[slot].stage[1] = Rng_Range(2) * 6;
                        } else {
                            gSave[save].unk320[slot].stage[1] = x * 6;
                        }
                        break;
                    case 1:
                        for (k = 2; k < 6; k++) {
                            gSave[save].unk320[slot].stageDays[k] = 2;
                        }
                        break;
                    case 2:
                        /* REFACTOR(count): k used again. It is then passed in a1, so it takes a1 before arg1. */
                        k = gSave[save].unk320[slot].unk2C[0];
                        if (k == 0) {
                            gSave[save].unk320[slot].stage[1] += 0;
                            gSave[save].unk320[slot].stageDays[st] = 8;
                        } else {
                            printf(gGrowthAgeDebugFormat, k, gSave[save].unk320[slot].age[0]);
                            if (gSave[save].unk320[slot].unk2C[0] * 100 / (gSave[save].unk320[slot].age[0] * 6) < 41) {
                                printf(gGrowthPath0DebugText);
                                gSave[save].unk320[slot].stage[1] += 0;
                            } else {
                                printf(gGrowthPath3DebugText);
                                gSave[save].unk320[slot].stage[1] += 3;
                            }
                            q = gSave[save].unk320[slot].unk2C[1] * 100 / gSave[save].unk320[slot].unk2C[0];
                            if (q < 50) {
                                gSave[save].unk320[slot].stageDays[st] = 8;
                            } else if (q < 75) {
                                gSave[save].unk320[slot].stageDays[st] = 9;
                            } else if (q < 90) {
                                gSave[save].unk320[slot].stageDays[st] = 10;
                            } else if (q < 95) {
                                gSave[save].unk320[slot].stageDays[st] = 11;
                            } else {
                                gSave[save].unk320[slot].stageDays[st] = 12;
                            }
                        }
                        gSave[save].unk220 |= 1;
                        break;
                    case 3:
                        r = 0;
                        if (gSave[save].unk320[slot].unk67 == 1) {
                            pr[0] = 0;
                            pr[1] = 0;
                            pr[2] = 100;
                        } else {
                            if (gSave[save].unk320[slot].unk2C[2] == 0) {
                                pr[2] = 10;
                            } else {
                                pr[2] = gSave[save].unk320[slot].wisdom >> 2;
                                if (pr[2] > 25) {
                                    pr[2] = 25;
                                }
                            }
                            r = 2;
                            pr[1] = 10;
                            pr[0] = 90 - pr[2];
                            for (i = 0; i < 10; i++) {
                                if (Rng_Range(101) <= pr[1]) {
                                    r = 1;
                                    break;
                                }
                                if (Rng_Range(101) <= pr[2]) {
                                    r = 0;
                                    break;
                                }
                                if (Rng_Range(101) <= pr[0]) {
                                    break;
                                }
                            }
                        }
                        printf(gGrowthOddsDebugFormat, pr[0], pr[1], pr[2], r);
                        switch (r) {
                        case 0:
                            gSave[save].unk320[slot].stage[1] += 2;
                            break;
                        case 1:
                            gSave[save].unk320[slot].stage[1] += 1;
                            gSave[save].unk320[slot].stageDays[st] = Rng_Range(3) + 4;
                            break;
                        default:
                            gSave[save].unk320[slot].stageDays[st] = Rng_Range(3) + 4;
                            break;
                        }
                        break;
                    case 4:
                        gSave[save].unk320[slot].stageDays[st] = 3;
                        break;
                    default:
                        gSave[save].unk320[slot].kind = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            gDragonDeparted = 1;
                            printf(gGrowthDepartEndDebugText);
                        }
                        break;
                    }
                    if (st != 0) {
                        gSave[save].unk320[slot].wisdom += gSave[save].unk320[slot].stageDays[st - 1];
                        if (gSave[save].unk320[slot].wisdom >= 100) {
                            gSave[save].unk320[slot].wisdom = 99;
                        }
                        if (gSave[save].unk320[slot].unk2C[0] > 0) {
                            gSave[save].unk320[slot].attacks += (100 - gSave[save].unk320[slot].unk2C[1] * 100 / gSave[save].unk320[slot].unk2C[0]) / 20;
                        }
                        if (gSave[save].unk320[slot].attacks >= 100) {
                            gSave[save].unk320[slot].attacks = 99;
                        }
                    }
                    gSave[save].unk320[slot].stage[0]++;
                }
                if (gSave[save].unk320[slot].stageDays[0] == gSave[save].unk320[slot].age[0]) {
                    gSave[save].unk320[slot].awake = 0;
                }
                if (gSave[save].unk320[slot].stageDays[0] + gSave[save].unk320[slot].stageDays[1] == gSave[save].unk320[slot].age[0]) {
                    gSave[save].unk320[slot].awake = 0;
                }
                if (gSave[save].unk320[slot].stageDays[0] + gSave[save].unk320[slot].stageDays[1] + gSave[save].unk320[slot].stageDays[2] == gSave[save].unk320[slot].age[0]) {
                    gSave[save].unk320[slot].awake = 0;
                }
                if (gSave[save].unk320[slot].stageDays[0] + gSave[save].unk320[slot].stageDays[1] + gSave[save].unk320[slot].stageDays[2] + gSave[save].unk320[slot].stageDays[3] == gSave[save].unk320[slot].age[0]) {
                    gSave[save].unk320[slot].awake = 0;
                    if (gStageNameIndex[(u8)(gSave[save].unk320[slot].stage[1] % 3)][gSave[save].unk320[slot].stage[0]] == 4) {
                        gSave[save].unk320[slot].kind = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            gDragonDeparted = 1;
                            printf(gGrowthDepartStageDebugText);
                        }
                    }
                }
                if (gSave[save].unk320[slot].stageDays[0] + gSave[save].unk320[slot].stageDays[1] + gSave[save].unk320[slot].stageDays[2] + gSave[save].unk320[slot].stageDays[3] + gSave[save].unk320[slot].stageDays[4] == gSave[save].unk320[slot].age[0]) {
                    gSave[save].unk320[slot].awake = 0;
                    if (gStageNameIndex[(u8)(gSave[save].unk320[slot].stage[1] % 3)][gSave[save].unk320[slot].stage[0]] == 4) {
                        gSave[save].unk320[slot].kind = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            gDragonDeparted = 1;
                            printf(gGrowthDepartStageDebugText);
                        }
                    }
                }
                if (gStageNameIndex[(u8)(gSave[save].unk320[slot].stage[1] % 3)][gSave[save].unk320[slot].stage[0]] == 4) {
                    v = gSave[save].unk320[slot].unk42 * 100 + gSave[save].unk320[slot].unk44;
                    v -= v / 10;
                    if (v > 99989) {
                        gSave[save].unk320[slot].unk42 = 999;
                        gSave[save].unk320[slot].unk44 = 90;
                    } else {
                        gSave[save].unk320[slot].unk42 = v / 100;
                        gSave[save].unk320[slot].unk44 = v % 100;
                    }
                    v = gSave[save].unk320[slot].unk3A * 100 + gSave[save].unk320[slot].unk3C;
                    v -= v / 10;
                    if (v > 99989) {
                        gSave[save].unk320[slot].unk3A = 999;
                        gSave[save].unk320[slot].unk3C = 90;
                    } else {
                        gSave[save].unk320[slot].unk3A = v / 100;
                        gSave[save].unk320[slot].unk3C = v % 100;
                    }
                    v = gSave[save].unk320[slot].unk46 * 100 + gSave[save].unk320[slot].unk48;
                    v -= v / 10;
                    if (v > 99989) {
                        gSave[save].unk320[slot].unk46 = 999;
                        gSave[save].unk320[slot].unk48 = 90;
                    } else {
                        gSave[save].unk320[slot].unk46 = v / 100;
                        gSave[save].unk320[slot].unk48 = v % 100;
                    }
                }
            }
            if ((slot != 0x11 && arg0 == 0) || (slot == 0x11 && gSave[save].unk320[slot].stage[0] != 0)) {
                v = gSave[save].unk320[slot].unk36 * 100 + gSave[save].unk320[slot].unk38;
                v += (gSave[save].unk320[slot].unk4A * 100 + gSave[save].unk320[slot].unk4C) * arg3 * 3 / 10;
                if (v >= 9990) {
                    gSave[save].unk320[slot].unk36 = 99;
                    gSave[save].unk320[slot].unk38 = 90;
                } else {
                    gSave[save].unk320[slot].unk36 = v / 100;
                    gSave[save].unk320[slot].unk38 = v % 100;
                }
                v = gSave[save].unk320[slot].unk3A * 100 + gSave[save].unk320[slot].unk3C;
                v += (gSave[save].unk320[slot].unk4E * 100 + gSave[save].unk320[slot].unk50) * arg3 * 3;
                if (v > 99989) {
                    gSave[save].unk320[slot].unk3A = 999;
                    gSave[save].unk320[slot].unk3C = 90;
                } else {
                    gSave[save].unk320[slot].unk3A = v / 100;
                    gSave[save].unk320[slot].unk3C = v % 100;
                }
            }
            if (arg0 == 1 && slot != 0x11) {
                v = gSave[save].unk320[slot].unk3E * 100 + gSave[save].unk320[slot].unk40;
                v += (gSave[save].unk320[slot].unk52 * 100 + gSave[save].unk320[slot].unk54) * arg4 * 15 / 10;
                if (v > 99989) {
                    gSave[save].unk320[slot].unk3E = 999;
                    gSave[save].unk320[slot].unk40 = 90;
                } else {
                    gSave[save].unk320[slot].unk3E = v / 100;
                    gSave[save].unk320[slot].unk40 = v % 100;
                }
                v = gSave[save].unk320[slot].unk42 * 100 + gSave[save].unk320[slot].unk44;
                v += (gSave[save].unk320[slot].unk56 * 100 + gSave[save].unk320[slot].unk58) * arg5;
                if (v > 99989) {
                    gSave[save].unk320[slot].unk42 = 999;
                    gSave[save].unk320[slot].unk44 = 90;
                } else {
                    gSave[save].unk320[slot].unk42 = v / 100;
                    gSave[save].unk320[slot].unk44 = v % 100;
                }
                v = gSave[save].unk320[slot].unk46 * 100 + gSave[save].unk320[slot].unk48;
                v += (gSave[save].unk320[slot].unk5A * 100 + gSave[save].unk320[slot].unk5C) * arg6;
                if (v > 99989) {
                    gSave[save].unk320[slot].unk46 = 999;
                    gSave[save].unk320[slot].unk48 = 90;
                } else {
                    gSave[save].unk320[slot].unk46 = v / 100;
                    gSave[save].unk320[slot].unk48 = v % 100;
                }
            }
        }
        a = gSave[save].unk320[slot].unk42 * 100 + gSave[save].unk320[slot].unk44;
        r = gSave[save].unk320[slot].gear[0].unk0;
        if (r > 100) {
            r = 100;
        }
        b = gWeaponStats[r].power * 100;
        c = gSave[save].unk320[slot].unk3E * 100 + gSave[save].unk320[slot].unk40;
        d = gSave[save].unk320[slot].unk36 * 100 + gSave[save].unk320[slot].unk38;
        r = gSave[save].unk320[slot].gear[0].unk0;
        if (r > 100) {
            r = 100;
        }
        e = gWeaponStats[r].weight * 100 + gWeaponStats[r].weightFrac;
        r = gSave[save].unk320[slot].gear[1].unk0;
        if (r > 78) {
            r = 78;
        }
        f = gReflectorStats[r].weight * 100 + gReflectorStats[r].weightFrac;
        w = (a + b * 3) / 2000;
        if (w >= 1000) {
            w = 999;
        }
        gSave[save].unk320[slot].unk64 = w;
        r = gSave[save].unk320[slot].gear[0].unk0;
        if (r < 100 && gSave[save].unk320[slot].type == gWeaponStats[r].type) {
            w = (s16)w;
            w += w / 10;
            if (w >= 1000) {
                w = 999;
            }
            gSave[save].unk320[slot].unk64 = w;
            printf(gGrowthAttackUpDebugText);
        }
        w = WEIGHT_QUOTIENT(c * 25, (d + e + f) * 10);
        if (w < 0) {
            w = 0;
        }
        if (w >= 100) {
            w = 99;
        }
        gSave[save].unk320[slot].unk62 = w;
        slot = 0x11;
    }
}
