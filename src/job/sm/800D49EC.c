#include "sm.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkD968;

void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
void func_8001A760(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

extern u8 D_80100BDA;
extern Unk24 D_8010D878;
extern Unk24 D_8010D8A8;
extern Unk24 D_8010D8D8[4];
extern UnkD968 D_8010D968;
extern s16 D_8010D87C;
extern s16 D_8010D8AC;
extern s16 D_8010D8DC;
extern s16 D_8010D96C;
extern s16 D_8010D418[];
extern s16 D_8010D588[];
extern s16 D_8010D6F8[];
extern s16 D_8010D860[];
extern s16 D_8010D868[];
extern s16 D_8010D870[];
extern u8 D_8010AE30;
extern u8 D_8010AE31;
extern s16 D_8010AE32;
extern u8 D_8010D417;
extern u8 D_8009225C;
extern s32 gBreedSpecies;
extern s32 gBreedStep;
extern s32 gPadPaused;
extern u32 D_8010DB44;
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* JP has no pause test. */
#ifdef VERSION_JP
#define BF_UNPAUSED 1
#else
#define BF_UNPAUSED (gPadPaused == 0)
#endif

#define SPRITE_COLOR(spr, save)                                                \
    for (m = 0; m < 4; m++) {                                                  \
        (spr).unk4 = (save) + m * 0x82;                                        \
        if (D_8009225C == 0x10) {                                              \
            if (D_8010D417 == 0 && m == 1) {                                   \
                (spr).unk14 = (spr).unk15 = (spr).unk16 =                      \
                    D_8010D8D8[(D_8010AE32 + 1) % 4].unk14;                    \
            } else if (D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 <= 0x40 &&       \
                       D_8010D417 != 0) {                                      \
                (spr).unk14 = (spr).unk15 = (spr).unk16 =                      \
                    D_8010D8D8[(D_8010AE32 + 1) % 4].unk14;                    \
            } else {                                                           \
                (spr).unk14 = (spr).unk15 = (spr).unk16 = 0x40;                \
            }                                                                  \
        } else if (D_8009225C > 0x40) {                                        \
            (spr).unk14 = (spr).unk15 = (spr).unk16 = D_8009225C;              \
        }                                                                      \
        func_80035610(&(spr), D_8008A7D8[D_800972FC], 1);                      \
    }

/* US 0x800D49EC, JP 0x800D21EC */
void func_800D49EC(u8 mode) {
    s16 i;
    s16 m;
    s16 k;
    s16 sp28;
    s16 sp30;
    s16 sp38;
    s16 sp40;
    s16 sp48;
    s32 r0;
    s32 r1;
    s16 c;

    /* REFACTOR(weight): always 0, because mode is a u8. cse does not know the
       value, so loop 1 reads sp48 from its spill slot; combine makes the 0.
       With a plain `sp48 = 0`, cse makes the loop start a constant. */
    sp48 = (u8)(mode >> 8);
    if (D_80100BDA == 0) {
        D_80100BDA = 1;
        func_800D6FCC(&D_8010D878, 0x51000000, 9, 0x40, 0x60, 0x2C0, 0x1F8);
        D_8010D878.unk8 = 0x40;
        D_8010D878.unkA = 0x90;
        D_8010D878.unk4 = -0x90;
        D_8010D878.unk6 = -0x68;
        D_8010D878.unk14 = D_8010D878.unk15 = D_8010D878.unk16 = 0;
        func_800D6FCC(&D_8010D8A8, 0x1000000, 0xB, 0, 0, 0x2C0, 0x1F9);
        D_8010D8A8.unkA = 0x50;
        D_8010D8A8.unk4 = -0xA0;
        D_8010D8A8.unk14 = D_8010D8A8.unk15 = D_8010D8A8.unk16 = 0;
        D_8010D8A8.unk8 = 0x60;
        D_8010D8A8.unk6 = 0x28;
        i = sp48;
        do {
            if (i < 2) {
                func_800D6FCC(&D_8010D8D8[i], 0x1000000, 0xC, (i & 1) << 6, 0, 0x2C0, 0x1FA + i);
            } else {
                func_800D6FCC(&D_8010D8D8[i], 0x1000000, 0xC, (i & 1) << 6, 0x70, 0x2C0, 0x1FA + i);
            }
            D_8010D8D8[i].unk8 = 0x40;
            D_8010D8D8[i].unk14 = D_8010D8D8[i].unk15 = D_8010D8D8[i].unk16 = 0;
            D_8010D8D8[i].unk4 = i * 0x82 - 0x90;
            D_8010D8D8[i].unkA = 0x70;
            D_8010D8D8[i].unk6 = -0x58;
        } while (++i < 4);
        D_8010D968.unk0 = 0x51000000;
        for (i = 0; i < 0xB4; i++) {
            D_8010D418[i] = D_8010D878.unk4 + (s16)(Rng_Range(0x20) + 0x10);
            D_8010D588[i] = Rng_Range(0x90) - 0x68;
            D_8010D6F8[i] = Rng_Range(2) + 1;
        }
        for (i = 0; i < 4; i++) {
            D_8010D868[i] = Rng_Range(2);
            D_8010D860[i] = Rng_Range(7) - 3;
        }
        for (i = 0; i < 4; i++) {
            s16 r;

            r = Rng_Range(9);
            D_8010D870[i] = r;
            if (i == 3) {
                func_8001AD7C((gBreedSpecies & 7) + 0x16, 0x320, 0x70, 0x2C0, 0x1FD);
            } else if (i < 2) {
                func_8001AD7C(r + 0x16, (i % 2) * 32 + 0x300, 0, 0x2C0, 0x1FA + i);
            } else {
                func_8001AD7C(r + 0x16, (i % 2) * 32 + 0x300, 0x70, 0x2C0, 0x1FA + i);
            }
        }
        for (i = 0; i < 4; i++) {
            D_8010D8D8[i].unk4 = i * 0x82 - 0x90;
            D_8010D8D8[i].unk14 = D_8010D8D8[i].unk15 = D_8010D8D8[i].unk16 = 0;
        }
        D_8010AE32 = 0;
        D_8010AE30 = 0;
        D_8010AE31 = 3;
        D_8010D417 = mode;
    }

    if (D_8010D8D8[0].unk14 < 0x40) {
        for (i = 0; i < 4; i++) {
            if (BF_UNPAUSED) {
                D_8010D8D8[i].unk14++;
            }
            D_8010D8D8[i].unk15 = D_8010D8D8[i].unk16 = D_8010D8D8[i].unk14;
        }
    }
    if (D_8010D878.unk14 < 0x80) {
        if (BF_UNPAUSED) {
            D_8010D878.unk14++;
        }
        D_8010D8A8.unk14 = D_8010D8A8.unk15 = D_8010D8A8.unk16 = D_8010D878.unk14;
        D_8010D878.unk15 = D_8010D878.unk16 = D_8010D878.unk14;
    }

    if (D_8010AE32 == 2 && D_8010D8D8[3].unk4 == -(u16)D_8010D878.unk8 / 2) {
        if (D_8010D417 != 0) {
            D_8010D417 = 0;
            func_8001A760(6);
            Snd_PlaySe(7);
        }
        if (D_8010AE30 == 0 && D_8010AE31 != 0) {
            if (BF_UNPAUSED) {
                D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 -= 0x10;
            }
            if (D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 == 0) {
                Snd_PlaySe(8);
                D_8010AE30 = 1;
            }
        } else if (D_8010AE30 == 1 && D_8010AE31 != 0) {
            if (BF_UNPAUSED) {
                D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 += 0x10;
            }
            if (D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 == 0xF0) {
                func_8001A760(8);
                D_8010AE30 = 0;
                D_8010AE31--;
            }
        } else {
            if (D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 > 0x40) {
                if (BF_UNPAUSED) {
                    D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 -= 0x10;
                }
            }
        }
        D_8010D8D8[(D_8010AE32 + 1) % 4].unk15 =
            D_8010D8D8[(D_8010AE32 + 1) % 4].unk16 =
                D_8010D8D8[(D_8010AE32 + 1) % 4].unk14;
        if (D_8010AE31 == 0 && D_8010AE30 == 0 &&
            D_8010D8D8[(D_8010AE32 + 1) % 4].unk14 == 0x80) {
            if (mode != 0) {
                gBreedStep = 0x80000005;
            }
        }
    } else {
        D_8010D417 = 1;
    }

    if (mode != 0) {
        if (BF_UNPAUSED) {
            D_8010D878.unk4 -= D_8010D417;
            D_8010D8AC = D_8010D878.unk4 - 0x10;
        }
    }
    if (BF_UNPAUSED) {
        for (i = 0; i < 4; i++) {
            D_8010D8D8[i].unk4 -= D_8010D417;
        }
    }

    if (D_8010D8A8.unk4 < -(u16)D_8010D8A8.unk8 - 0xA0) {
        D_8010D8A8.unk4 += 0x82;
        D_8010AE32++;
        D_8010D878.unk4 += 0x82;
        for (i = 0; i < 4; i++) {
            if (D_8010D8D8[i].unk4 < -(u16)D_8010D8D8[i].unk8 - 0xA0) {
                s16 r;

                D_8010D8D8[i].unk4 += 0x208;
                r = Rng_Range(9);
                D_8010D870[i] = r;
                func_8001AD7C(r + 0x16, (i % 2) * 32 + 0x300, (i / 2) * 0x70, 0x2C0,
                              0x1FA + i);
            }
        }
        D_8010D968.unk4 += 0x82;
    }

    sp28 = D_8010D878.unk4;
    sp30 = D_8010D8AC;
    sp38 = D_8010D8D8[0].unk4;
    sp40 = D_8010D8D8[0].unk6;
    sp48 = D_8010D96C;

    SPRITE_COLOR(D_8010D878, sp28)
    D_8010D87C = sp28;
    SPRITE_COLOR(D_8010D8A8, sp30)
    D_8010D8AC = sp30;

    for (m = 0; m < 4; m++) {
        D_8010D8D8[0].unk4 = sp38 + m * 0x82;
        if (BF_UNPAUSED) {
            if (!(D_8010DB44 & 1) && D_8010D868[m] == 0) {
                D_8010D860[m]--;
            }
            if (D_8010DB44 % 5 == 0 && D_8010D868[m] == 1) {
                D_8010D860[m]++;
            }
        }
        D_8010D8D8[m].unk6 = sp40;
        D_8010D8D8[m].unk6 += D_8010D860[m];
        if (D_8010D860[m] >= 4) {
            D_8010D868[m] = 0;
        } else if (D_8010D860[m] < -3) {
            D_8010D868[m] = 1;
        }
        func_80035610(&D_8010D8D8[m], D_8008A7D8[D_800972FC], 1);
    }
    D_8010D8DC = sp38;

    for (k = 0; k < 0x3C; k++) {
        for (i = 0; i < 3; i++) {
            r0 = Rng_Range(3);
            r1 = Rng_Range(0x20);
            if (BF_UNPAUSED) {
                if (r0 == 0) {
                    D_8010D418[i + k * 3]++;
                } else if (r0 == 1) {
                    D_8010D418[i + k * 3]--;
                }
                D_8010D418[i + k * 3] -= D_8010D417;
                if (D_8010D418[i + k * 3] <= D_8010D878.unk4 + 10 &&
                    D_8010D418[i + k * 3] >= D_8010D878.unk4 - 10) {
                    D_8010D418[i + k * 3]++;
                } else {
                    if (D_8010D418[i + k * 3] >= D_8010D878.unk4 + 0x36 &&
                        D_8010D418[i + k * 3] <= D_8010D878.unk4 + 0x4A) {
                        D_8010D418[i + k * 3]--;
                    } else if (D_8010D418[i + k * 3] < D_8010D878.unk4 - 10) {
                        D_8010D418[i + k * 3] += 0x82;
                    }
                }
                D_8010D588[i + k * 3] -= D_8010D6F8[i + k * 3];
            }
            if (D_8010D588[i + k * 3] >= D_8010D878.unk6 + 0x80) {
                s32 y;

                y = D_8010D588[i + k * 3] - 0x90;
                c = (D_8010D878.unk6 - y) * 4;
            } else if (D_8010D588[i + k * 3] < D_8010D878.unk6 + 0x20) {
                c = -((D_8010D878.unk6 - D_8010D588[i + k * 3]) * 2);
            } else {
                c = 0x80;
            }
            D_8010D968.unk0 = 0x51000000;
            D_8010D968.unk6 = D_8010D588[i + k * 3];
            D_8010D968.unk8 = D_8010D968.unkA = D_8010D6F8[i + k * 3];
            D_8010D968.unkE = c;
            if (c > 0x40) {
                D_8010D968.unkC = D_8010D968.unkD = c - 0x40;
            } else {
                D_8010D968.unkC = D_8010D968.unkD = c;
            }
            for (m = 0; m < 4; m++) {
                D_8010D968.unk4 = D_8010D418[i + k * 3] + m * 0x82;
                if (D_8010D968.unk6 > D_8010D878.unk6 + 8 &&
                    D_8010D968.unk6 < D_8010D878.unk6 + 0x90) {
                    func_80035360(&D_8010D968, D_8008A7D8[D_800972FC],
                                  (u16)(((i + 1) * (k + 1)) % 2));
                }
            }
            D_8010D968.unk4 = sp48;
            if (D_8010D968.unk6 < D_8010D878.unk6) {
                D_8010D418[i + k * 3] = D_8010D878.unk4 + (s16)(r1 + 0x10);
                D_8010D588[i + k * 3] = D_8010D878.unk6 + D_8010D878.unkA;
            }
        }
    }
    D_8010D87C = sp28;
    D_8010D8AC = sp30;
    D_8010D8D8[0].unk4 = sp38;
    D_8010D8D8[0].unk6 = sp40;
    D_8010D968.unk4 = sp48;
}
