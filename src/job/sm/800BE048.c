#include "sm.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ u8 unk4[0x10];
#else
    /* 0x04 */ u8 unk4[0x20];
#endif
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 unk32[4];
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 unk66;
    /* 0x67 */ u8 unk67;
    /* 0x68 */ u8 unk68;
    /* 0x69 */ u8 unk69[6];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
} Rec;

/* JP names are 6 characters, so the JP record is 0x72 bytes from 0x310,
 * the fields after the name are 0x10 lower, and the save block is 0xD80
 * bytes. The count of 23 records on JP is a guess (as in 0x800BF310). */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x210];
#else
    /* 0x000 */ u8 unk0[0x220];
#endif
    /* 0x220 */ u16 unk220;
    /* 0x222 */ u8 unk222[6];
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ u8 unk238[0xE8];
#ifdef VERSION_JP
    /* 0x310 */ Rec unk320[23];
    /* 0xD4E */ u8 unkFD2[0x32];
#else
    /* 0x320 */ Rec unk320[25];
    /* 0xFD2 */ u8 unkFD2[0x2E];
#endif
} Unk84350;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

extern Unk84350 D_80084350[];
extern Tbl D_800DEC90[];
extern Tbl D_800DF14C[];
extern u8 D_800E46DC[][6];
extern u8 D_800E46F0[][6];
extern s16 D_800E486C[];
extern u8 D_8008A766[2];
extern s8 D_8005188C;
extern u8 D_8009386C;
extern char D_8009E070[];
extern char D_8009E078[];
extern char D_8009E080[];
extern char D_8009E088[];
extern char D_8009E09C[];
extern char D_8009E0B0[];
extern char D_8009E0BC[];
s32 Rng_Range(s32 arg0);
void func_8004A140(char *, ...);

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
            D_80084350[save].unk234 += 3;
            if (D_80084350[save].unk234 >= 24) {
                D_80084350[save].unk234 = 6;
                D_80084350[save].unk230++;
                D_8008A766[0]++;
                D_8008A766[1]++;
                if (D_80084350[save].unk230 >= D_800E486C[D_80084350[save].unk22C - 1] + 1) {
                    D_80084350[save].unk230 = 1;
                    if (++D_80084350[save].unk22C >= 13) {
                        D_80084350[save].unk22C = 1;
                        if (++D_80084350[save].unk228 >= 10000) {
                            D_80084350[save].unk228 = 0;
                        }
                    }
                }
            }
        }
    }
    slot = arg2;
    for (n = 0; n < 2; n++) {
        if (D_80084350[save].unk320[slot].unk0 == 1 &&
            D_800E46DC[(u8)(D_80084350[save].unk320[slot].unk29 % 3)][D_80084350[save].unk320[slot].unk28] != 6) {
            D_80084350[save].unk320[slot].unk26 += arg3;
            if (D_80084350[save].unk320[slot].unk26 >= 6) {
                D_80084350[save].unk320[slot].unk26 -= 6;
                if (++D_80084350[save].unk320[slot].unk24 >= 1000) {
                    D_80084350[save].unk320[slot].unk24 = 999;
                }
                if (D_80084350[save].unk320[slot].unk3 == 0) {
                    st = D_80084350[save].unk320[slot].unk28;
                    D_80084350[save].unk320[slot].unk3 = 1;
                    switch (st) {
                    case 0:
                        x = D_80084350[save].unk320[slot].unk66;
                        if (x >= 2) {
                            D_80084350[save].unk320[slot].unk29 = Rng_Range(2) * 6;
                        } else {
                            D_80084350[save].unk320[slot].unk29 = x * 6;
                        }
                        break;
                    case 1:
                        for (k = 2; k < 6; k++) {
                            D_80084350[save].unk320[slot].unk69[k] = 2;
                        }
                        break;
                    case 2:
                        /* REFACTOR(count): k used again. It is then passed in a1, so it takes a1 before arg1. */
                        k = D_80084350[save].unk320[slot].unk2C;
                        if (k == 0) {
                            D_80084350[save].unk320[slot].unk29 += 0;
                            D_80084350[save].unk320[slot].unk69[st] = 8;
                        } else {
                            func_8004A140(D_8009E070, k, D_80084350[save].unk320[slot].unk24);
                            if (D_80084350[save].unk320[slot].unk2C * 100 / (D_80084350[save].unk320[slot].unk24 * 6) < 41) {
                                func_8004A140(D_8009E078);
                                D_80084350[save].unk320[slot].unk29 += 0;
                            } else {
                                func_8004A140(D_8009E080);
                                D_80084350[save].unk320[slot].unk29 += 3;
                            }
                            q = D_80084350[save].unk320[slot].unk2E * 100 / D_80084350[save].unk320[slot].unk2C;
                            if (q < 50) {
                                D_80084350[save].unk320[slot].unk69[st] = 8;
                            } else if (q < 75) {
                                D_80084350[save].unk320[slot].unk69[st] = 9;
                            } else if (q < 90) {
                                D_80084350[save].unk320[slot].unk69[st] = 10;
                            } else if (q < 95) {
                                D_80084350[save].unk320[slot].unk69[st] = 11;
                            } else {
                                D_80084350[save].unk320[slot].unk69[st] = 12;
                            }
                        }
                        D_80084350[save].unk220 |= 1;
                        break;
                    case 3:
                        r = 0;
                        if (D_80084350[save].unk320[slot].unk67 == 1) {
                            pr[0] = 0;
                            pr[1] = 0;
                            pr[2] = 100;
                        } else {
                            if (D_80084350[save].unk320[slot].unk30 == 0) {
                                pr[2] = 10;
                            } else {
                                pr[2] = D_80084350[save].unk320[slot].unk5F >> 2;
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
                        func_8004A140(D_8009E088, pr[0], pr[1], pr[2], r);
                        switch (r) {
                        case 0:
                            D_80084350[save].unk320[slot].unk29 += 2;
                            break;
                        case 1:
                            D_80084350[save].unk320[slot].unk29 += 1;
                            D_80084350[save].unk320[slot].unk69[st] = Rng_Range(3) + 4;
                            break;
                        default:
                            D_80084350[save].unk320[slot].unk69[st] = Rng_Range(3) + 4;
                            break;
                        }
                        break;
                    case 4:
                        D_80084350[save].unk320[slot].unk69[st] = 3;
                        break;
                    default:
                        D_80084350[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            D_8005188C = 0;
                            D_8009386C = 1;
                            func_8004A140(D_8009E09C);
                        }
                        break;
                    }
                    if (st != 0) {
                        D_80084350[save].unk320[slot].unk5F += D_80084350[save].unk320[slot].unk69[st - 1];
                        if (D_80084350[save].unk320[slot].unk5F >= 100) {
                            D_80084350[save].unk320[slot].unk5F = 99;
                        }
                        if (D_80084350[save].unk320[slot].unk2C > 0) {
                            D_80084350[save].unk320[slot].unk60 += (100 - D_80084350[save].unk320[slot].unk2E * 100 / D_80084350[save].unk320[slot].unk2C) / 20;
                        }
                        if (D_80084350[save].unk320[slot].unk60 >= 100) {
                            D_80084350[save].unk320[slot].unk60 = 99;
                        }
                    }
                    D_80084350[save].unk320[slot].unk28++;
                }
                if (D_80084350[save].unk320[slot].unk69[0] == D_80084350[save].unk320[slot].unk24) {
                    D_80084350[save].unk320[slot].unk3 = 0;
                }
                if (D_80084350[save].unk320[slot].unk69[0] + D_80084350[save].unk320[slot].unk69[1] == D_80084350[save].unk320[slot].unk24) {
                    D_80084350[save].unk320[slot].unk3 = 0;
                }
                if (D_80084350[save].unk320[slot].unk69[0] + D_80084350[save].unk320[slot].unk69[1] + D_80084350[save].unk320[slot].unk69[2] == D_80084350[save].unk320[slot].unk24) {
                    D_80084350[save].unk320[slot].unk3 = 0;
                }
                if (D_80084350[save].unk320[slot].unk69[0] + D_80084350[save].unk320[slot].unk69[1] + D_80084350[save].unk320[slot].unk69[2] + D_80084350[save].unk320[slot].unk69[3] == D_80084350[save].unk320[slot].unk24) {
                    D_80084350[save].unk320[slot].unk3 = 0;
                    if (D_800E46F0[(u8)(D_80084350[save].unk320[slot].unk29 % 3)][D_80084350[save].unk320[slot].unk28] == 4) {
                        D_80084350[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            D_8005188C = 0;
                            D_8009386C = 1;
                            func_8004A140(D_8009E0B0);
                        }
                    }
                }
                if (D_80084350[save].unk320[slot].unk69[0] + D_80084350[save].unk320[slot].unk69[1] + D_80084350[save].unk320[slot].unk69[2] + D_80084350[save].unk320[slot].unk69[3] + D_80084350[save].unk320[slot].unk69[4] == D_80084350[save].unk320[slot].unk24) {
                    D_80084350[save].unk320[slot].unk3 = 0;
                    if (D_800E46F0[(u8)(D_80084350[save].unk320[slot].unk29 % 3)][D_80084350[save].unk320[slot].unk28] == 4) {
                        D_80084350[save].unk320[slot].unk0 = 0;
                        if (slot != 0x11) {
                            D_8005188C = 0;
                            D_8009386C = 1;
                            func_8004A140(D_8009E0B0);
                        }
                    }
                }
                if (D_800E46F0[(u8)(D_80084350[save].unk320[slot].unk29 % 3)][D_80084350[save].unk320[slot].unk28] == 4) {
                    v = D_80084350[save].unk320[slot].unk42 * 100 + D_80084350[save].unk320[slot].unk44;
                    v -= v / 10;
                    if (v > 99989) {
                        D_80084350[save].unk320[slot].unk42 = 999;
                        D_80084350[save].unk320[slot].unk44 = 90;
                    } else {
                        D_80084350[save].unk320[slot].unk42 = v / 100;
                        D_80084350[save].unk320[slot].unk44 = v % 100;
                    }
                    v = D_80084350[save].unk320[slot].unk3A * 100 + D_80084350[save].unk320[slot].unk3C;
                    v -= v / 10;
                    if (v > 99989) {
                        D_80084350[save].unk320[slot].unk3A = 999;
                        D_80084350[save].unk320[slot].unk3C = 90;
                    } else {
                        D_80084350[save].unk320[slot].unk3A = v / 100;
                        D_80084350[save].unk320[slot].unk3C = v % 100;
                    }
                    v = D_80084350[save].unk320[slot].unk46 * 100 + D_80084350[save].unk320[slot].unk48;
                    v -= v / 10;
                    if (v > 99989) {
                        D_80084350[save].unk320[slot].unk46 = 999;
                        D_80084350[save].unk320[slot].unk48 = 90;
                    } else {
                        D_80084350[save].unk320[slot].unk46 = v / 100;
                        D_80084350[save].unk320[slot].unk48 = v % 100;
                    }
                }
            }
            if ((slot != 0x11 && arg0 == 0) || (slot == 0x11 && D_80084350[save].unk320[slot].unk28 != 0)) {
                v = D_80084350[save].unk320[slot].unk36 * 100 + D_80084350[save].unk320[slot].unk38;
                v += (D_80084350[save].unk320[slot].unk4A * 100 + D_80084350[save].unk320[slot].unk4C) * arg3 * 3 / 10;
                if (v >= 9990) {
                    D_80084350[save].unk320[slot].unk36 = 99;
                    D_80084350[save].unk320[slot].unk38 = 90;
                } else {
                    D_80084350[save].unk320[slot].unk36 = v / 100;
                    D_80084350[save].unk320[slot].unk38 = v % 100;
                }
                v = D_80084350[save].unk320[slot].unk3A * 100 + D_80084350[save].unk320[slot].unk3C;
                v += (D_80084350[save].unk320[slot].unk4E * 100 + D_80084350[save].unk320[slot].unk50) * arg3 * 3;
                if (v > 99989) {
                    D_80084350[save].unk320[slot].unk3A = 999;
                    D_80084350[save].unk320[slot].unk3C = 90;
                } else {
                    D_80084350[save].unk320[slot].unk3A = v / 100;
                    D_80084350[save].unk320[slot].unk3C = v % 100;
                }
            }
            if (arg0 == 1 && slot != 0x11) {
                v = D_80084350[save].unk320[slot].unk3E * 100 + D_80084350[save].unk320[slot].unk40;
                v += (D_80084350[save].unk320[slot].unk52 * 100 + D_80084350[save].unk320[slot].unk54) * arg4 * 15 / 10;
                if (v > 99989) {
                    D_80084350[save].unk320[slot].unk3E = 999;
                    D_80084350[save].unk320[slot].unk40 = 90;
                } else {
                    D_80084350[save].unk320[slot].unk3E = v / 100;
                    D_80084350[save].unk320[slot].unk40 = v % 100;
                }
                v = D_80084350[save].unk320[slot].unk42 * 100 + D_80084350[save].unk320[slot].unk44;
                v += (D_80084350[save].unk320[slot].unk56 * 100 + D_80084350[save].unk320[slot].unk58) * arg5;
                if (v > 99989) {
                    D_80084350[save].unk320[slot].unk42 = 999;
                    D_80084350[save].unk320[slot].unk44 = 90;
                } else {
                    D_80084350[save].unk320[slot].unk42 = v / 100;
                    D_80084350[save].unk320[slot].unk44 = v % 100;
                }
                v = D_80084350[save].unk320[slot].unk46 * 100 + D_80084350[save].unk320[slot].unk48;
                v += (D_80084350[save].unk320[slot].unk5A * 100 + D_80084350[save].unk320[slot].unk5C) * arg6;
                if (v > 99989) {
                    D_80084350[save].unk320[slot].unk46 = 999;
                    D_80084350[save].unk320[slot].unk48 = 90;
                } else {
                    D_80084350[save].unk320[slot].unk46 = v / 100;
                    D_80084350[save].unk320[slot].unk48 = v % 100;
                }
            }
        }
        a = D_80084350[save].unk320[slot].unk42 * 100 + D_80084350[save].unk320[slot].unk44;
        r = D_80084350[save].unk320[slot].unk6F;
        if (r > 100) {
            r = 100;
        }
        b = D_800DEC90[r].unk2 * 100;
        c = D_80084350[save].unk320[slot].unk3E * 100 + D_80084350[save].unk320[slot].unk40;
        d = D_80084350[save].unk320[slot].unk36 * 100 + D_80084350[save].unk320[slot].unk38;
        r = D_80084350[save].unk320[slot].unk6F;
        if (r > 100) {
            r = 100;
        }
        e = D_800DEC90[r].unk6 * 100 + D_800DEC90[r].unk8;
        r = D_80084350[save].unk320[slot].unk75;
        if (r > 78) {
            r = 78;
        }
        f = D_800DF14C[r].unk6 * 100 + D_800DF14C[r].unk8;
        w = (a + b * 3) / 2000;
        if (w >= 1000) {
            w = 999;
        }
        D_80084350[save].unk320[slot].unk64 = w;
        r = D_80084350[save].unk320[slot].unk6F;
        if (r < 100 && D_80084350[save].unk320[slot].unk2 == D_800DEC90[r].unkA) {
            w = (s16)w;
            w += w / 10;
            if (w >= 1000) {
                w = 999;
            }
            D_80084350[save].unk320[slot].unk64 = w;
            func_8004A140(D_8009E0BC);
        }
        w = c * 25 / ((d + e + f) * 10);
        if (w < 0) {
            w = 0;
        }
        if (w >= 100) {
            w = 99;
        }
        D_80084350[save].unk320[slot].unk62 = w;
        slot = 0x11;
    }
}
