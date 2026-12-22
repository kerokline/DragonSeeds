#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void WeaponShop_DrawStock(s32 arg0);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

#ifdef VERSION_JP
/* JP reads the two tables as byte pairs, and the struct is shorter. */
typedef struct {
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x10];
    /* 0x228 */ union {
        struct {
            u8 a;
            u8 b;
        } p[0x32];
        u8 c[0x64];
    } unk238;
    /* 0x28C */ union {
        struct {
            u8 a;
            u8 b;
        } p[0x42];
        u8 c[0x84];
    } unk29C;
    /* 0x310 */ u8 unk310[0x5F];
    /* 0x36F */ u8 unk38F;
    /* 0x370 */ u8 unk390[5];
    /* 0x375 */ u8 unk395;
} Unk84350;

#define UNK239_PAIR(i) gSave.unk238.p[i].b
#define UNK29D_PAIR(i) gSave.unk29C.p[i].b
#define UNK239_AT(i) gSave.unk238.c[(i) + 1]
#define UNK29D_AT(i) gSave.unk29C.c[(i) + 1]
#else
typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x11];
    /* 0x239 */ u8 unk239[0x64];
    /* 0x29D */ u8 unk29D[0xF2];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

#define UNK239_PAIR(i) gSave.unk239[(i) * 2]
#define UNK29D_PAIR(i) gSave.unk29D[(i) * 2]
#define UNK239_AT(i) gSave.unk239[i]
#define UNK29D_AT(i) gSave.unk29D[i]
#endif

extern s32 gWeaponShopStep;
extern u8 gShopGearKind;
extern Unk84350 gSave;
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
extern Unk24 gSprites[];
extern s16 D_80092270;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s32 gPadPressed;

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
                    gSave.unk224 +=
                        gShopWeaponStats[idx = (D_8009E0DC[D_8010D34C] +
                                          D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2][0];
                    if (gSave.unk224 > 99999999) {
                        gSave.unk224 = 99999999;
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
                    gSave.unk224 +=
                        gShopReflectorStats[idx = (D_8009E0E0[D_8010D34C] +
                                          D_800F8768[D_8010D34C][D_8010D323] - 5) * 2][0];
                    if (gSave.unk224 > 99999999) {
                        gSave.unk224 = 99999999;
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
                UNK239_AT(gSave.unk38F)++;
                gDlgText = D_800FA2E0;
                gSave.unk38F = (D_8009E0DC[D_8010D34C] +
                                     D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                break;
            case 1:
                UNK29D_AT(gSave.unk395)++;
                gDlgText = D_800FA2E0;
                gSave.unk395 = (D_8009E0E0[D_8010D34C] +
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
    } else if (gSprites[7].unk4 > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
            Shop_SlideDistance(0, gShopSlideStep);
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && D_80092270 == 0 && gDlgTextDone != 0) {
#else
    if (gDlgLineDone != 0 && D_80092270 == 0 && (gDlgTextState[6] != 0 || gDlgTextState[7] != 0)) {
#endif
        Dlg_DrawNextIcon();
    }
    if (gDlgTextDone != 0 && D_80092270 == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
