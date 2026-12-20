#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __gesf2 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_800C4228(s32 arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x10];
    /* 0x228 */ struct {
        u8 a;
        u8 b;
    } unk238[0x32];
    /* 0x28C */ struct {
        u8 a;
        u8 b;
    } unk29C[0x42];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[2];
    /* 0x313 */ u8 unk323;
    /* 0x314 */ u8 unk324[0x10];
    /* 0x324 */ u8 unk344[0x4B];
    /* 0x36F */ u8 unk38F;
    /* 0x370 */ u8 unk390[5];
    /* 0x375 */ u8 unk395;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x10];
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0x63];
    /* 0x29C */ u8 unk29C;
    /* 0x29D */ u8 unk29D[0x83];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
    /* 0x324 */ u8 unk324[0x20];
    /* 0x344 */ u8 unk344[0x4B];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
#endif
} Unk84350;

extern Unk84350 D_80084350;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 D_80092170[];
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 D_8009FAB8[];
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];
extern u8 D_800F874C;
extern u8 D_800F874D;
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[2][3];
extern u8 D_800F9F04[];
extern u8 D_800FA0CC[];
extern u8 D_800FA3EC[];
extern u8 D_80100BD0;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern u8 gDlgLineDone;
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern u8 D_8010D2B4;
extern float D_8010D2B8;
extern s32 gWeaponShopStep;
extern u8 D_8010D322;
extern u8 D_8010D323;
extern u8 D_8010D34C;
extern s16 D_8010DAE4;
extern void *gDlgText;

/* US 0x800C2A50 */
void WeaponShop_AskEquip(void) {
    float have;
    s16 v;
    s32 ok;
    s32 idx;
    s32 tv;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (D_800F874C != 0) {
            D_8010D2B8 = 0.8f;
        } else {
            D_8010D2B8 = 1.0f;
        }
        switch (D_800F874D & 1) {
        case 0:
            have = D_80084350.unk224;
            tv = D_800F7EDC[idx = (D_800F8750[D_8010D34C][D_8010D323] +
                                   D_800F8920[0][D_8010D34C]) * 2][0];
            if (have >= tv * D_8010D2B8) {
                D_80084350.unk224 = have - tv * D_8010D2B8;
                Snd_PlaySe(9);
                D_8010D2B4 = 1;
                if (D_80084350.unk320 != 0) {
                    gDlgText = D_800FA0CC;
                }
            } else {
                D_8010D2B4 = 0;
                gDlgText = D_800F9F04;
            }
            func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            gDlgLineDone = 0;
            break;
        case 1:
            have = D_80084350.unk224;
#ifdef VERSION_JP
            /* JP folds the row offset into the address of D_800F8920. */
            tv = D_800F8398[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                   *(D_800F8920[1] + D_8010D34C)) * 2][0];
#else
            tv = D_800F8398[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                   D_800F8920[1][D_8010D34C]) * 2][0];
#endif
            if (have >= tv * D_8010D2B8) {
                D_80084350.unk224 = have - tv * D_8010D2B8;
                Snd_PlaySe(9);
                D_8010D2B4 = 1;
                if (D_80084350.unk320 != 0) {
                    gDlgText = D_800FA0CC;
                }
            } else {
                D_8010D2B4 = 0;
                gDlgText = D_800F9F04;
            }
            func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            gDlgLineDone = 0;
            break;
        default:
            gDlgLineDone = 0;
            break;
        }
        D_80100BD8 = 0;
        D_80100BD4 = 0;
    }
    if (D_8010DAE4 < 0x128 && D_8010D322 < 16) {
        D_8010D322++;
        func_800C4228(1);
    } else if (D_80092170[7].unk4 > 0) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        v = func_800D7080(0, D_80100BD0);
        D_80092170[9].unk4 = v;
        D_80092170[8].unk4 = v;
        D_80092170[7].unk4 = v;
        if (v == 0) {
            if ((D_80084350.unk320 == 0 ||
                 (D_80084350.unk323 == 0 && D_80084350.unk344 != 0)) &&
                D_8010D2B4 == 1) {
                gDlgText = D_8009FAB8;
                gWeaponShopStep = 0x80000009;
            }
            switch (D_800F874D & 1) {
            case 0:
#ifdef VERSION_JP
                /* JP reads the table as pairs of bytes. */
                if (D_80084350.unk238[D_8009E0DC[D_8010D34C] +
                                      D_800F8750[D_8010D34C][D_8010D323] - 0x2C].b >= 200) {
#else
                if (D_80084350.unk239[(D_8009E0DC[D_8010D34C] +
                                       D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2] >= 200) {
#endif
                    gDlgText = D_800FA3EC;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            case 1:
#ifdef VERSION_JP
                if (D_80084350.unk29C[D_8009E0E0[D_8010D34C] +
                                      D_800F8768[D_8010D34C][D_8010D323] - 5].b >= 200) {
#else
                if (D_80084350.unk29D[(D_8009E0E0[D_8010D34C] +
                                       D_800F8768[D_8010D34C][D_8010D323] - 5) * 2] >= 200) {
#endif
                    gDlgText = D_800FA3EC;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            }
        }
    } else if (D_8010D2B4 == 0 && D_8010D140 != 0) {
        Dlg_DrawNextIcon();
    }
    if (D_8010D2B4 != 0 && D_8010D128[6] != 0) {
        ok = Menu_DrawChoices(D_80100BD8, 0, 2);
        if (gPadPressed & SM_PAD_OK) {
            if (ok != 0) {
                Snd_PlaySe(1);
                if (D_80100BD8 == 0) {
                    Snd_PlaySe(10);
                    switch (D_800F874D & 1) {
                    case 0:
                        if (D_80084350.unk38F != 100) {
                            D_800F874D |= 2;
                        }
                        break;
                    case 1:
                        if (D_80084350.unk395 != 78) {
                            D_800F874D |= 2;
                        }
                        break;
                    }
                    gWeaponShopStep = 0x80000008;
                } else {
                    gWeaponShopStep = 0x80000009;
                }
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            if (ok != 0) {
                Snd_PlaySe(4);
                gWeaponShopStep = 0x80000009;
            }
        } else if ((gPadRepeat & 0x5000) && D_8010D128[6] != 0 && ok != 0) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        }
    } else if (D_8010D2B4 == 0 && D_8010D140 != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
