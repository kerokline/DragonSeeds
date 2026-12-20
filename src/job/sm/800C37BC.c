#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void func_800C4228(s32 arg0);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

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

#define UNK239_PAIR(i) D_80084350.unk238.p[i].b
#define UNK29D_PAIR(i) D_80084350.unk29C.p[i].b
#define UNK239_AT(i) D_80084350.unk238.c[(i) + 1]
#define UNK29D_AT(i) D_80084350.unk29C.c[(i) + 1]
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

#define UNK239_PAIR(i) D_80084350.unk239[(i) * 2]
#define UNK29D_PAIR(i) D_80084350.unk29D[(i) * 2]
#define UNK239_AT(i) D_80084350.unk239[i]
#define UNK29D_AT(i) D_80084350.unk29D[i]
#endif

extern s32 gWeaponShopStep;
extern u8 D_800F874D;
extern Unk84350 D_80084350;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];
extern u8 D_8010D34C;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern void *gDlgText;
extern u8 D_800FA2E0[];
extern u8 D_800FA3EC[];
extern u8 gDlgLineDone;
extern s16 D_8010DAE4;
extern u8 D_80100BD0;
extern Unk24 D_80092170[];
extern s16 D_80092270;
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern s32 gPadPressed;

/* US 0x800C37BC */
void WeaponShop_SendHome(void) {
    s32 idx;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        switch ((D_800F874D >> 1) & 1) {
        case 0:
            switch (D_800F874D & 1) {
            case 0:
                if (UNK239_PAIR(D_8009E0DC[D_8010D34C] +
                            D_800F8750[D_8010D34C][D_8010D323] - 0x2C) >= 200) {
                    gDlgText = D_800FA3EC;
                    D_80084350.unk224 +=
                        D_800F7EDC[idx = (D_8009E0DC[D_8010D34C] +
                                          D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2][0];
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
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
                    D_80084350.unk224 +=
                        D_800F8398[idx = (D_8009E0E0[D_8010D34C] +
                                          D_800F8768[D_8010D34C][D_8010D323] - 5) * 2][0];
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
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
            switch (D_800F874D & 1) {
            case 0:
                UNK239_AT(D_80084350.unk38F)++;
                gDlgText = D_800FA2E0;
                D_80084350.unk38F = (D_8009E0DC[D_8010D34C] +
                                     D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                break;
            case 1:
                UNK29D_AT(D_80084350.unk395)++;
                gDlgText = D_800FA2E0;
                D_80084350.unk395 = (D_8009E0E0[D_8010D34C] +
                                     D_800F8768[D_8010D34C][D_8010D323] - 5) * 2;
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (D_8010DAE4 < 0x128 && D_8010D322 < 16) {
        D_8010D322++;
        func_800C4228(1);
    } else if (D_80092170[7].unk4 > 0) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
        gDlgLineDone = 0;
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && D_80092270 == 0 && D_8010D140 != 0) {
#else
    if (gDlgLineDone != 0 && D_80092270 == 0 && (D_8010D128[6] != 0 || D_8010D128[7] != 0)) {
#endif
        Dlg_DrawNextIcon();
    }
    if (D_8010D140 != 0 && D_80092270 == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gWeaponShopStep = 0x80000002;
    }
}
