#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __gesf2 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void WeaponShop_DrawStock(s32 arg0);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

#ifdef VERSION_JP
/* REFACTOR(view): JP adds the index to the base of the save block, and the
   table of byte pairs is a member at US 0x238 (JP 0x228). */
typedef struct {
    u8 a;
    u8 b;
} BytePair;

typedef struct {
    u8 unk0[0x228];
    BytePair unk238[0x32];
    BytePair unk29C[0x42];
} SavePairs;
#endif

extern u8 gShopGearKind;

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
            gWeaponEquipRate = 0.8f;
        } else {
            gWeaponEquipRate = 1.0f;
        }
        switch (gShopGearKind & 1) {
        case 0:
            have = gSave[0].unk224;
            tv = gShopWeaponStats[idx = (gShopWeaponStock[gShopStockList][gShopGearIndex] +
                                   gShopRowStarts[0][gShopStockList]) * 2].price;
            if (have >= tv * gWeaponEquipRate) {
                gSave[0].unk224 = have - tv * gWeaponEquipRate;
                Snd_PlaySe(9);
                gWeaponPaid = 1;
                if (gSave[0].unk320[0].kind != 0) {
                    gDlgText = gWeaponEquipText;
                }
            } else {
                gWeaponPaid = 0;
                gDlgText = gWeaponNoMoneyText;
            }
            Tim_LoadEntryAt(gShopWeaponPicBase[gShopStockList] + gShopWeaponStock[gShopStockList][gShopGearIndex], 0x280,
                          0, 0x2C0, 0x1F8);
            gDlgLineDone = 0;
            break;
        case 1:
            have = gSave[0].unk224;
#ifdef VERSION_JP
            /* JP folds the row offset into the address of gShopRowStarts. */
            tv = gShopReflectorStats[idx = (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                                   *(gShopRowStarts[1] + gShopStockList)) * 2].price;
#else
            tv = gShopReflectorStats[idx = (gShopReflectorStock[gShopStockList][gShopGearIndex] +
                                   gShopRowStarts[1][gShopStockList]) * 2].price;
#endif
            if (have >= tv * gWeaponEquipRate) {
                gSave[0].unk224 = have - tv * gWeaponEquipRate;
                Snd_PlaySe(9);
                gWeaponPaid = 1;
                if (gSave[0].unk320[0].kind != 0) {
                    gDlgText = gWeaponEquipText;
                }
            } else {
                gWeaponPaid = 0;
                gDlgText = gWeaponNoMoneyText;
            }
            Tim_LoadEntryAt(gShopReflectorPicBase[gShopStockList] + gShopReflectorStock[gShopStockList][gShopGearIndex], 0x280,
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
    if (gPanelBox.x < 0x128 && gShopSlideFrame < 16) {
        gShopSlideFrame++;
        WeaponShop_DrawStock(1);
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        v = Shop_SlideDistance(0, gShopSlideStep);
        gSprites[9].x = v;
        gSprites[8].x = v;
        gSprites[7].x = v;
        if (v == 0) {
            if ((gSave[0].unk320[0].kind == 0 ||
                 (gSave[0].unk320[0].awake == 0 && (u8 *)gSave[0].unk320[0].age != 0)) &&
                gWeaponPaid == 1) {
                gDlgText = gDlgEmptyLine;
                gWeaponShopStep = 0x80000009;
            }
            switch (gShopGearKind & 1) {
            case 0:
#ifdef VERSION_JP
                /* JP reads the table as pairs of bytes. */
                if (((SavePairs *)gSave)->unk238[gShopWeaponPicBase[gShopStockList] +
                                      gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C].b >= 200) {
#else
                if (gSave[0].unk239[(gShopWeaponPicBase[gShopStockList] +
                                       gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2] >= 200) {
#endif
                    gDlgText = gWeaponStorageFullText;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            case 1:
#ifdef VERSION_JP
                if (((SavePairs *)gSave)->unk29C[gShopReflectorPicBase[gShopStockList] +
                                      gShopReflectorStock[gShopStockList][gShopGearIndex] - 5].b >= 200) {
#else
                if (gSave[0].unk29D[(gShopReflectorPicBase[gShopStockList] +
                                       gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2] >= 200) {
#endif
                    gDlgText = gWeaponStorageFullText;
                    gDlgLineDone = 0;
                    gWeaponShopStep = 0x80000009;
                }
                break;
            }
        }
    } else if (gWeaponPaid == 0 && gDlgTextDone != 0) {
        Dlg_DrawNextIcon();
    }
    if (gWeaponPaid != 0 && gDlgTextDone != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        if (gPadPressed & SM_PAD_OK) {
            if (ok != 0) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    Snd_PlaySe(10);
                    switch (gShopGearKind & 1) {
                    case 0:
                        if (gSave[0].unk320[0].gear[0].unk0 != 100) {
                            gShopGearKind |= 2;
                        }
                        break;
                    case 1:
                        if (gSave[0].unk320[0].gear[1].unk0 != 78) {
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
        } else if ((gPadRepeat & 0x5000) && gDlgTextDone != 0 && ok != 0) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    } else if (gWeaponPaid == 0 && gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
