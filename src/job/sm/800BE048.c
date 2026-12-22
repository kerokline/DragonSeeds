#include "sm.h"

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
extern u8 gDragonClassTable[][6];
extern u8 gStageNameIndex[][6];
extern s16 D_800E486C[];
extern char D_8009E070[];
extern char D_8009E078[];
extern char D_8009E080[];
extern char D_8009E088[];
extern char D_8009E09C[];
extern char D_8009E0B0[];
extern char D_8009E0BC[];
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
                D_8008A766[0]++;
                D_8008A766[1]++;
                if (gSave[save].unk228[2] >= D_800E486C[gSave[save].unk228[1] - 1] + 1) {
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
        if (gSave[save].unk320[slot].unk0 == 1 &&
            gDragonClassTable[(u8)(gSave[save].unk320[slot].unk28[1] % 3)][gSave[save].unk320[slot].unk28[0]] != 6) {
            gSave[save].unk320[slot].unk24[1] += arg3;
            if (gSave[save].unk320[slot].unk24[1] >= 6) {
                gSave[save].unk320[slot].unk24[1] -= 6;
                if (++gSave[save].unk320[slot].unk24[0] >= 1000) {
                    gSave[save].unk320[slot].unk24[0] = 999;
                }
                if (gSave[save].unk320[slot].unk3 == 0) {
                    st = gSave[save].unk320[slot].unk28[0];
                    gSave[save].unk320[slot].unk3 = 1;
                    switch (st) {
                    case 0:
                        x = gSave[save].unk320[slot].unk66;
                        if (x >= 2) {
                            gSave[save].unk320[slot].unk28[1] = Rng_Range(2) * 6;
                        } else {
                            gSave[save].unk320[slot].unk28[1] = x * 6;
                        }
                        break;
                    case 1:
                        for (k = 2; k < 6; k++) {
                            gSave[save].unk320[slot].unk69[k] = 2;
                        }
                        break;
                    case 2:
                        /* REFACTOR(count): k used again. It is then passed in a1, so it takes a1 before arg1. */
                        k = gSave[save].unk320[slot].unk2C[0];
                        if (k == 0) {
                            gSave[save].unk320[slot].unk28[1] += 0;
                            gSave[save].unk320[slot].unk69[st] = 8;
                        } else {
                            printf(D_8009E070, k, gSave[save].unk320[slot].unk24[0]);
                            if (gSave[save].unk320[slot].unk2C[0] * 100 / (gSave[save].unk320[slot].unk24[0] * 6) < 41) {
                                printf(D_8009E078);
                                gSave[save].unk320[slot].unk28[1] += 0;
                            } else {
                                printf(D_8009E080);
                                gSave[save].unk320[slot].unk28[1] += 3;
                            }
                            q = gSave[save].unk320[slot].unk2C[1] * 100 / gSave[save].unk320[slot].unk2C[0];
                            if (q < 50) {
                                gSave[save].unk320[slot].unk69[st] = 8;
                            } else if (q < 75) {
                                gSave[save].unk320[slot].unk69[st] = 9;
                            } else if (q < 90) {
                                gSave[save].unk320[slot].unk69[st] = 10;
                            } else if (q < 95) {
                                gSave[save].unk320[slot].unk69[st] = 11;
                            } else {
                                gSave[save].unk320[slot].unk69[st] = 12;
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
                                pr[2] = gSave[save].unk320[slot].unk5F >> 2;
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
                        printf(D_8009E088, pr[0], pr[1], pr[2], r);
                        switch (r) {
                        case 0:
                            gSave[save].unk320[slot].unk28[1] += 2;
                            break;
                        case 1:
                            gSave[save].unk320[slot].unk28[1] += 1;
                            gSave[save].unk320[slot].unk69[st] = Rng_Range(3) + 4;
                            break;
                        default:
                            gSave[save].unk320[slot].unk69[st] = Rng_Range(3) + 4;
                            break;
                        }
                        break;
                    case 4:
                        gSave[save].unk320[slot].unk69[st] = 3;
                        break;
                    default:
                        gSave[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            D_8009386C = 1;
                            printf(D_8009E09C);
                        }
                        break;
                    }
                    if (st != 0) {
                        gSave[save].unk320[slot].unk5F += gSave[save].unk320[slot].unk69[st - 1];
                        if (gSave[save].unk320[slot].unk5F >= 100) {
                            gSave[save].unk320[slot].unk5F = 99;
                        }
                        if (gSave[save].unk320[slot].unk2C[0] > 0) {
                            gSave[save].unk320[slot].unk60 += (100 - gSave[save].unk320[slot].unk2C[1] * 100 / gSave[save].unk320[slot].unk2C[0]) / 20;
                        }
                        if (gSave[save].unk320[slot].unk60 >= 100) {
                            gSave[save].unk320[slot].unk60 = 99;
                        }
                    }
                    gSave[save].unk320[slot].unk28[0]++;
                }
                if (gSave[save].unk320[slot].unk69[0] == gSave[save].unk320[slot].unk24[0]) {
                    gSave[save].unk320[slot].unk3 = 0;
                }
                if (gSave[save].unk320[slot].unk69[0] + gSave[save].unk320[slot].unk69[1] == gSave[save].unk320[slot].unk24[0]) {
                    gSave[save].unk320[slot].unk3 = 0;
                }
                if (gSave[save].unk320[slot].unk69[0] + gSave[save].unk320[slot].unk69[1] + gSave[save].unk320[slot].unk69[2] == gSave[save].unk320[slot].unk24[0]) {
                    gSave[save].unk320[slot].unk3 = 0;
                }
                if (gSave[save].unk320[slot].unk69[0] + gSave[save].unk320[slot].unk69[1] + gSave[save].unk320[slot].unk69[2] + gSave[save].unk320[slot].unk69[3] == gSave[save].unk320[slot].unk24[0]) {
                    gSave[save].unk320[slot].unk3 = 0;
                    if (gStageNameIndex[(u8)(gSave[save].unk320[slot].unk28[1] % 3)][gSave[save].unk320[slot].unk28[0]] == 4) {
                        gSave[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            D_8009386C = 1;
                            printf(D_8009E0B0);
                        }
                    }
                }
                if (gSave[save].unk320[slot].unk69[0] + gSave[save].unk320[slot].unk69[1] + gSave[save].unk320[slot].unk69[2] + gSave[save].unk320[slot].unk69[3] + gSave[save].unk320[slot].unk69[4] == gSave[save].unk320[slot].unk24[0]) {
                    gSave[save].unk320[slot].unk3 = 0;
                    if (gStageNameIndex[(u8)(gSave[save].unk320[slot].unk28[1] % 3)][gSave[save].unk320[slot].unk28[0]] == 4) {
                        gSave[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            gBiobankLastCell = 0;
                            D_8009386C = 1;
                            printf(D_8009E0B0);
                        }
                    }
                }
                if (gStageNameIndex[(u8)(gSave[save].unk320[slot].unk28[1] % 3)][gSave[save].unk320[slot].unk28[0]] == 4) {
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
            if ((slot != 0x11 && arg0 == 0) || (slot == 0x11 && gSave[save].unk320[slot].unk28[0] != 0)) {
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
        r = gSave[save].unk320[slot].unk6F[0].unk0;
        if (r > 100) {
            r = 100;
        }
        b = gWeaponStats[r].unk2 * 100;
        c = gSave[save].unk320[slot].unk3E * 100 + gSave[save].unk320[slot].unk40;
        d = gSave[save].unk320[slot].unk36 * 100 + gSave[save].unk320[slot].unk38;
        r = gSave[save].unk320[slot].unk6F[0].unk0;
        if (r > 100) {
            r = 100;
        }
        e = gWeaponStats[r].unk6 * 100 + gWeaponStats[r].unk8;
        r = gSave[save].unk320[slot].unk6F[1].unk0;
        if (r > 78) {
            r = 78;
        }
        f = gReflectorStats[r].unk6 * 100 + gReflectorStats[r].unk8;
        w = (a + b * 3) / 2000;
        if (w >= 1000) {
            w = 999;
        }
        gSave[save].unk320[slot].unk64 = w;
        r = gSave[save].unk320[slot].unk6F[0].unk0;
        if (r < 100 && gSave[save].unk320[slot].unk2 == gWeaponStats[r].unkA) {
            w = (s16)w;
            w += w / 10;
            if (w >= 1000) {
                w = 999;
            }
            gSave[save].unk320[slot].unk64 = w;
            printf(D_8009E0BC);
        }
        w = c * 25 / ((d + e + f) * 10);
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
