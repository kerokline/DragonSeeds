#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

void func_800BCD6C(void);
u8 NameEntry_Update(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800BF980(void);
u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Breed_DrawStats(void);
void func_800D49EC(s32 arg0);
void Dlg_DrawNextIcon(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 func_800D701C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xAA6];
#else
    /* 0x000 */ u8 unk0[0xBC6];
#endif
    /* 0xBC6 */ s16 unkBC6[10];
} Unk84350;

typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ u8 unk0[0x2];
#else
    /* 0x00 */ u8 unk0[0x32];
#endif
    /* 0x32 */ s16 unk32;
} Unk32;

extern Unk84350 D_80084350;
extern s8 D_80084F13;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 D_80092170[];
extern u8 D_8009225C;
extern s16 D_80092270;
extern s16 D_800972FC;
extern u8 D_8009FAB8[];
/* The initial values of two local tables. The function copies them to the
 * stack. They stay in asm rodata: retail has a pad word between them and the
 * jump table, and a local initializer cannot make that layout. */
typedef struct {
    u8 v[8];
} Off8;
typedef struct {
#ifdef VERSION_JP
    s16 (*v[8])[8];
#else
    s16 (*v[8])[10];
#endif
} Tbl8;
extern const Off8 D_8009FB50;
extern const Tbl8 D_8009FB58;
extern u8 D_80100BD0;
extern u8 D_80100BD1;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern s16 D_80100BDC;
extern s32 gBreedSpecies;
extern s8 gBreedNameSum;
extern s8 gBreedNameCategory;
extern u8 gDlgLineDone;
extern u8 D_80104050[];
extern Unk32 D_80106378;
extern Unk32 D_80106410;
extern void *D_80106540[];
extern void *D_8010655C[];
extern void *D_80106570[];
extern void *D_80106584[];
extern void *D_80106594[];
extern void *D_801065A8[];
extern void *D_801065C4[];
extern void *D_801065D8[];
extern void *D_801065F0[];
extern u8 D_80106604[];
extern u8 D_8010669C[];
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern s32 D_8010D144;
extern s16 gNameEntryText[];
extern u8 D_8010D398;
extern Unk24 D_8010D3A8;
/* D_8010D3AC is D_8010D3A8.unk4. One access uses this symbol of its own. */
extern s16 D_8010D3AC;
extern s32 D_8010D3CC;
extern u8 D_8010DAA0;
extern s32 gLabRoom;
extern s32 gBreedStep;
extern s32 gNurseryStep;
extern void *gDlgText;

/* JP compares 6 numbers where US compares 10. */
#ifdef VERSION_JP
#define CODE_LEN 6
#else
#define CODE_LEN 10
#endif

/* US 0x800CE924 */
void Breed_NameDragon(void) {
#ifdef VERSION_JP
    s16 n = 0;
    Off8 off = D_8009FB50;
    Tbl8 tbl = D_8009FB58;
    Unk24 spr;
#else
    Off8 off = D_8009FB50;
    Tbl8 tbl = D_8009FB58;
    Unk24 spr;
    s16 n = 0;
#endif
    s32 ok = 0;
    s16 i;
    s16 j;
    u8 r;

    if (gBreedStep < 0 && D_8008A756 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80104050;
        gDlgLineDone = 0;
        D_8010D3CC = 0;
        func_800BCD6C();
        D_8010D398 = 0;
        gBreedNameCategory = 0;
        D_80084F13 = off.v[gBreedSpecies & 7] + (gBreedSpecies & 7);
        func_800D6FCC(&D_8010D3A8, 0, 0x19, 0, 0xC8, 0x3A0, 0x1E2);
        D_8010D3A8.unk8 = 0x70;
        D_8010D3A8.unkA = 0x20;
        D_8010D3A8.unk4 = -0x14C;
        D_8010D3A8.unk6 = 8;
        D_80100BD4 = 0;
        D_80100BD0 = 0;
    }
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 && D_80092170[6].unk14 == 0x80) {
        if (D_8010D128[6] != 0) {
            if (D_8010D3CC == 3) {
                ok = Menu_DrawChoices(D_80100BD8, 0, 2);
            } else {
                goto check;
            }
        } else if (D_8010D128[7] != 0) {
        check:
#ifdef VERSION_JP
            if (D_8010D3CC == 2) {
#else
            if (D_8010D3CC == 2 || (D_8010D144 != 0 && D_8010D3CC == 4)) {
#endif
                Dlg_DrawNextIcon();
            }
        }
    }
    if (D_8010D3CC == 0 || (D_8010D3CC == 2 && D_80100BDC != 0x240)) {
        D_80100BD0 = 0;
    } else if (D_80100BD0 < 16) {
        D_80100BD0++;
    }
    if (D_8010D3CC == 1) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D701C(1, 1, D_80100BD0, 0);
    } else if (D_8010D3CC == 2) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D701C(0, 1, D_80100BD0, 0);
    }
    Breed_DrawStats();
    if (D_8010D398 != 0) {
#ifdef VERSION_JP
        for (i = 0; i < 5; i++) {
            func_800D6FCC(&spr, 0, 0x1C, 0xE0, 0x80, 0x380, 0x1E4);
            spr.unkA = 0x10;
            spr.unk8 = 0x10;
            spr.unk4 = i * 14 - 0x6C;
#else
        for (i = 0; i < 10; i++) {
            func_800D6FCC(&spr, 0, 0x1C, 0xE0, 0x80, 0x380, 0x1E4);
            spr.unk8 = 7;
            spr.unkA = 0x10;
            spr.unk4 = i * 8 - 0x7B;
#endif
            spr.unk6 = 0x12;
            func_80035610(&spr, D_8008A7B0[D_800972FC], 0);
        }
    }
    if (D_80092270 == 0x100) {
        if (D_8010D398 == 0) {
            if (D_80100BDC == 0x240) {
                D_8010DAA0 = 0;
            }
        } else if (D_8010D3AC == -0x88 && D_80100BDC == 0x140) {
            D_8010DAA0 = 0;
        }
        if (D_8009225C == 0x80 && D_8010DAA0 < 16) {
            D_8010DAA0++;
        }
        if (D_8010D3A8.unk4 < -0x88) {
            D_8010D3A8.unk4 = func_800D701C(0, 0, D_8010DAA0, -0x88);
        }
        D_80100BDC = func_800D701C(D_8010D398, 1, D_8010DAA0, 0x140);
    }
    func_80035610(&D_8010D3A8, D_8008A7D8[D_800972FC], 0);
    if (D_80100BDC == 0x140) {
        r = NameEntry_Update(1, 0xA0, 0x18, D_8010D3A8.unk4 + 0xAE, 0x88);
        D_8010D398 = r;
        if (r != 0) {
            D_80106378.unk32 = 0;
            for (i = 0; i < CODE_LEN; i++) {
                D_80084350.unkBC6[i] = gNameEntryText[i];
                if (gNameEntryText[i] != 0) {
                    D_80106410.unk32 = gNameEntryText[i];
                }
                if (D_80106378.unk32 == 0) {
                    D_80106378.unk32 = gNameEntryText[i];
                }
            }
        }
    } else {
        NameEntry_Update(0, D_80100BDC - 0xA0, 0x18, D_8010D3A8.unk4 + 0xAE, 0x88);
        if (D_8010D398 != 0 && D_8010D3CC == 1) {
            gBreedNameCategory = 0;
            for (j = 0; j < 8; j++) {
                for (i = 0; tbl.v[j][i][0] != 0; i++) {
                    if (gNameEntryText[0] != tbl.v[j][i][0]) {
                        continue;
                    }
                    for (n = 1; n < CODE_LEN; n++) {
                        if (gNameEntryText[n] != tbl.v[j][i][n]) {
                            goto next;
                        }
                    }
                    switch (j) {
                    case 0:
                        gDlgText = D_80106540[Rng_Range(7)];
                        break;
                    case 1:
                        gDlgText = D_8010655C[Rng_Range(5)];
                        break;
                    case 2:
                        gDlgText = D_80106570[Rng_Range(5)];
                        break;
                    case 3:
                        if (i < 9) {
                            gDlgText = D_80106584[Rng_Range(3)];
                        } else {
                            gDlgText = D_80106584[3];
                        }
                        break;
                    case 4:
                        gDlgText = D_80106594[Rng_Range(5)];
                        break;
                    case 5:
                        if (i < 10) {
                            gDlgText = D_801065A8[Rng_Range(2)];
                        } else {
                            gDlgText = D_801065A8[Rng_Range(5) + 2];
                        }
                        break;
                    case 6:
                        gDlgText = D_801065C4[Rng_Range(5)];
                        break;
                    case 7:
                        gDlgText = D_801065D8[Rng_Range(6)];
                        break;
                    }
                    D_8010D3CC = 2;
                    gBreedNameCategory = j + 1;
                    goto found;
                next:;
                }
            }
        found:
            if (D_8010D3CC == 1) {
                gDlgText = D_801065F0[Rng_Range(5)];
            }
            gDlgLineDone = 0;
            D_8010D3CC = 2;
            if (D_80100BDC == 0x240 && D_80092270 == 0xC4) {
                D_80100BD0 = 0;
            }
        }
    }
    func_800D49EC(0);
    if (D_8008A750[3] != 0) {
        return;
    }
    if (D_8008A750[0] != 0) {
        gLabRoom = 0x80000004;
        gNurseryStep = 0x80000004;
        return;
    }
#ifdef VERSION_JP
    /* JP has no close-button branch. OK and back both take the steps that
     * US gives to the close button. */
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D3CC == 0) {
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (ok && D_8010D3CC == 3) {
                if (D_80100BD8 == 0) {
                    gDlgText = D_8010669C;
                    gDlgLineDone = 0;
                    D_8010D3CC = 4;
                    for (i = 0; i < 6; i++) {
                        D_80084350.unkBC6[i] = gNameEntryText[i];
                        n += gNameEntryText[i];
                    }
                    gBreedNameSum = n % 6;
                } else {
                    func_800BCD6C();
                    D_8010D398 = 0;
                    D_80100BD0 = 0;
                    gDlgText = D_8009FAB8;
                    gDlgLineDone = 0;
                    D_8010D3CC = 1;
                }
                Snd_PlaySe(1);
                D_80100BD8 = 0;
                D_80100BD4 = 0;
                func_800BF980();
            } else if (D_8010D3CC == 4) {
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D3CC == 0) {
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (ok && D_8010D3CC == 3) {
                func_800BCD6C();
                D_8010D398 = 0;
                Snd_PlaySe(4);
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
                D_80100BD0 = 0;
                D_80100BD8 = 0;
                D_80100BD4 = 0;
            } else if (D_8010D3CC == 4) {
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            }
        }
#else
    if (gPadPressed & 0x40) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3CC != 0 &&
            D_8010D3CC != 2 && ok && D_8010D3CC == 3) {
            if (D_80100BD8 == 0) {
                gDlgText = D_8010669C;
                gDlgLineDone = 0;
                D_8010D3CC = 4;
                for (i = 0; i < 6; i++) {
                    D_80084350.unkBC6[i] = gNameEntryText[i];
                    n += gNameEntryText[i];
                }
                gBreedNameSum = n % 6;
            } else {
                func_800BCD6C();
                D_8010D398 = 0;
                D_80100BD0 = 0;
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            }
            Snd_PlaySe(1);
            D_80100BD8 = 0;
            D_80100BD4 = 0;
            func_800BF980();
        }
    } else if (gPadPressed & 0x10) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3CC != 0 &&
            D_8010D3CC != 2 && ok && D_8010D3CC == 3) {
            func_800BCD6C();
            D_8010D398 = 0;
            Snd_PlaySe(4);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D3CC = 1;
            D_80100BD0 = 0;
            D_80100BD8 = 0;
            D_80100BD4 = 0;
        }
    } else if (gPadPressed & 0x80) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D3CC == 0) {
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D3CC = 1;
            } else if (D_8010D3CC == 2) {
                Snd_PlaySe(3);
                gDlgText = D_80106604;
                gDlgLineDone = 0;
                D_8010D3CC = 3;
            } else if (D_8010D3CC == 4) {
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            }
        }
#endif
    } else if (gPadRepeat & 0x5000) {
        if (ok && D_8010D140 != 0 && D_8010D3CC == 3) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        }
    }
}
