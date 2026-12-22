#include "sm.h"

/* Functions in the US exe that are not named yet. */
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

extern s32 gWeaponShopStep;
extern u8 gShopGearKind;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];
extern u8 D_8010D34C;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern void *gDlgText;
extern u8 D_800FA2E0[];
extern u8 D_800FA3EC[];
extern u8 gDlgLineDone;
extern s16 D_8010DAE4;
extern u8 gShopSlideStep;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;

/* US 0x800C37BC */
void WeaponShop_SendHome(void) {
    s32 idx;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        switch ((gShopGearKind >> 1) & 1) {
        case 0:
            switch (gShopGearKind & 1) {
            case 0:
                if (UNK239_PAIR(D_8009E0DC[D_8010D34C] +
                            D_800F8750[D_8010D34C][D_8010D323] - 0x2C) >= 200) {
                    gDlgText = D_800FA3EC;
                    gSave[0].unk224 +=
                        gShopWeaponStats[idx = (D_8009E0DC[D_8010D34C] +
                                          D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2][0];
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    UNK239_PAIR(D_8009E0DC[D_8010D34C] +
                            D_800F8750[D_8010D34C][D_8010D323] - 0x2C)++;
                    gDlgText = D_800FA2E0;
                }
                break;
            case 1:
                if (UNK29D_PAIR(D_8009E0E0[D_8010D34C] +
                            D_800F8768[D_8010D34C][D_8010D323] - 5) >= 200) {
                    gDlgText = D_800FA3EC;
                    gSave[0].unk224 +=
                        gShopReflectorStats[idx = (D_8009E0E0[D_8010D34C] +
                                          D_800F8768[D_8010D34C][D_8010D323] - 5) * 2][0];
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    UNK29D_PAIR(D_8009E0E0[D_8010D34C] +
                            D_800F8768[D_8010D34C][D_8010D323] - 5)++;
                    gDlgText = D_800FA2E0;
                }
                break;
            }
            break;
        case 1:
            switch (gShopGearKind & 1) {
            case 0:
                UNK239_AT(gSave[0].unk320[0].unk6F[0].unk0)++;
                gDlgText = D_800FA2E0;
                gSave[0].unk320[0].unk6F[0].unk0 = (D_8009E0DC[D_8010D34C] +
                                     D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                break;
            case 1:
                UNK29D_AT(gSave[0].unk320[0].unk6F[1].unk0)++;
                gDlgText = D_800FA2E0;
                gSave[0].unk320[0].unk6F[1].unk0 = (D_8009E0E0[D_8010D34C] +
                                     D_800F8768[D_8010D34C][D_8010D323] - 5) * 2;
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (D_8010DAE4 < 0x128 && D_8010D322 < 16) {
        D_8010D322++;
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
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && (gDlgTextState[6] != 0 || gDlgTextState[7] != 0)) {
#endif
        Dlg_DrawNextIcon();
    }
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
