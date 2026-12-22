#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __gesf2 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void WeaponShop_DrawStock(s32 arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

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

extern Unk84350 gSave;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 gSprites[];
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 gDlgEmptyLine[];
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];
extern u8 gWeaponShopSale;
extern u8 gShopGearKind;
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[2][3];
extern u8 D_800F9F04[];
extern u8 D_800FA0CC[];
extern u8 D_800FA3EC[];
extern u8 gShopSlideStep;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern u8 gDlgLineDone;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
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
        if (gWeaponShopSale != 0) {
            D_8010D2B8 = 0.8f;
        } else {
            D_8010D2B8 = 1.0f;
        }
        switch (gShopGearKind & 1) {
        case 0:
            have = gSave.unk224;
            tv = gShopWeaponStats[idx = (D_800F8750[D_8010D34C][D_8010D323] +
                                   D_800F8920[0][D_8010D34C]) * 2][0];
            if (have >= tv * D_8010D2B8) {
                gSave.unk224 = have - tv * D_8010D2B8;
                Snd_PlaySe(9);
                D_8010D2B4 = 1;
                if (gSave.unk320 != 0) {
                    gDlgText = D_800FA0CC;
                }
            } else {
                D_8010D2B4 = 0;
                gDlgText = D_800F9F04;
            }
            Tim_LoadEntryAt(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            gDlgLineDone = 0;
            break;
        case 1:
            have = gSave.unk224;
#ifdef VERSION_JP
            /* JP folds the row offset into the address of D_800F8920. */
            tv = gShopReflectorStats[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                   *(D_800F8920[1] + D_8010D34C)) * 2][0];
#else
            tv = gShopReflectorStats[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                   D_800F8920[1][D_8010D34C]) * 2][0];
#endif
            if (have >= tv * D_8010D2B8) {
                gSave.unk224 = have - tv * D_8010D2B8;
                Snd_PlaySe(9);
                D_8010D2B4 = 1;
                if (gSave.unk320 != 0) {
                    gDlgText = D_800FA0CC;
                }
            } else {
                D_8010D2B4 = 0;
                gDlgText = D_800F9F04;
            }
            Tim_LoadEntryAt(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            gDlgLineDone = 0;
            break;
        default:
            gDlgLineDone = 0;
            break;
        }
        gChoiceCursor = 0;
        gChoiceFrames = 0;
    }
    if (D_8010DAE4 < 0x128 && D_8010D322 < 16) {
        D_8010D322++;
        WeaponShop_DrawStock(1);
    } else if (gSprites[7].unk4 > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        v = Shop_SlideDistance(0, gShopSlideStep);
        gSprites[9].unk4 = v;
        gSprites[8].unk4 = v;
        gSprites[7].unk4 = v;
        if (v == 0) {
            if ((gSave.unk320 == 0 ||
                 (gSave.unk323 == 0 && gSave.unk344 != 0)) &&
                D_8010D2B4 == 1) {
                gDlgText = gDlgEmptyLine;
                gWeaponShopStep = 0x80000009;
            }
            switch (gShopGearKind & 1) {
            case 0:
#ifdef VERSION_JP
                /* JP reads the table as pairs of bytes. */
                if (gSave.unk238[D_8009E0DC[D_8010D34C] +
                                      D_800F8750[D_8010D34C][D_8010D323] - 0x2C].b >= 200) {
#else
                if (gSave.unk239[(D_8009E0DC[D_8010D34C] +
                                       D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2] >= 200) {
#endif
                    gDlgText = D_800FA3EC;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            case 1:
#ifdef VERSION_JP
                if (gSave.unk29C[D_8009E0E0[D_8010D34C] +
                                      D_800F8768[D_8010D34C][D_8010D323] - 5].b >= 200) {
#else
                if (gSave.unk29D[(D_8009E0E0[D_8010D34C] +
                                       D_800F8768[D_8010D34C][D_8010D323] - 5) * 2] >= 200) {
#endif
                    gDlgText = D_800FA3EC;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            }
        }
    } else if (D_8010D2B4 == 0 && gDlgTextDone != 0) {
        Dlg_DrawNextIcon();
    }
    if (D_8010D2B4 != 0 && gDlgTextState[6] != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        if (gPadPressed & SM_PAD_OK) {
            if (ok != 0) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    Snd_PlaySe(10);
                    switch (gShopGearKind & 1) {
                    case 0:
                        if (gSave.unk38F != 100) {
                            gShopGearKind |= 2;
                        }
                        break;
                    case 1:
                        if (gSave.unk395 != 78) {
                            gShopGearKind |= 2;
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
        } else if ((gPadRepeat & 0x5000) && gDlgTextState[6] != 0 && ok != 0) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    } else if (D_8010D2B4 == 0 && gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
