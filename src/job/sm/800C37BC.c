#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

void WeaponShop_DrawStock(s32 arg0);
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

#define UNK239_PAIR(i) ((SavePairs *)gSave)->unk238[i].b
#define UNK29D_PAIR(i) ((SavePairs *)gSave)->unk29C[i].b
#define UNK239_AT(i) gSave[0].unk239[i]
#define UNK29D_AT(i) gSave[0].unk29D[i]
#else

#define UNK239_PAIR(i) gSave[0].unk239[(i) * 2]
#define UNK29D_PAIR(i) gSave[0].unk29D[(i) * 2]
#define UNK239_AT(i) gSave[0].unk239[i]
#define UNK29D_AT(i) gSave[0].unk29D[i]
#endif

extern u8 gShopGearKind;

/* US 0x800C37BC */
void WeaponShop_SendHome(void) {
    s32 idx;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        switch ((gShopGearKind >> 1) & 1) {
        case 0:
            switch (gShopGearKind & 1) {
            case 0:
                if (UNK239_PAIR(gShopWeaponPicBase[gShopStockList] +
                            gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) >= 200) {
                    gDlgText = gWeaponStorageFullText;
                    gSave[0].unk224 +=
                        gShopWeaponStats[idx = (gShopWeaponPicBase[gShopStockList] +
                                          gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2].price;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    UNK239_PAIR(gShopWeaponPicBase[gShopStockList] +
                            gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C)++;
                    gDlgText = gWeaponSentHomeText;
                }
                break;
            case 1:
                if (UNK29D_PAIR(gShopReflectorPicBase[gShopStockList] +
                            gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) >= 200) {
                    gDlgText = gWeaponStorageFullText;
                    gSave[0].unk224 +=
                        gShopReflectorStats[idx = (gShopReflectorPicBase[gShopStockList] +
                                          gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2].price;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    UNK29D_PAIR(gShopReflectorPicBase[gShopStockList] +
                            gShopReflectorStock[gShopStockList][gShopGearIndex] - 5)++;
                    gDlgText = gWeaponSentHomeText;
                }
                break;
            }
            break;
        case 1:
            switch (gShopGearKind & 1) {
            case 0:
                UNK239_AT(gSave[0].unk320[0].unk6F[0].unk0)++;
                gDlgText = gWeaponSentHomeText;
                gSave[0].unk320[0].unk6F[0].unk0 = (gShopWeaponPicBase[gShopStockList] +
                                     gShopWeaponStock[gShopStockList][gShopGearIndex] - 0x2C) * 2;
                break;
            case 1:
                UNK29D_AT(gSave[0].unk320[0].unk6F[1].unk0)++;
                gDlgText = gWeaponSentHomeText;
                gSave[0].unk320[0].unk6F[1].unk0 = (gShopReflectorPicBase[gShopStockList] +
                                     gShopReflectorStock[gShopStockList][gShopGearIndex] - 5) * 2;
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (gPanelBox.x < 0x128 && gShopSlideFrame < 16) {
        gShopSlideFrame++;
        WeaponShop_DrawStock(1);
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gDlgTextDone != 0) {
#else
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && (gDlgTextDone != 0 || gDlgTextHasMore != 0)) {
#endif
        Dlg_DrawNextIcon();
    }
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
