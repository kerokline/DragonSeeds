#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[2];
    /* 0x313 */ u8 unk323;
    /* 0x314 */ u8 unk324[0x16];
    /* 0x32A */ volatile u8 unk34A;
    /* 0x32B */ u8 unk34B;
    /* 0x32C */ u8 unk34C[0x32];
    /* 0x35E */ u8 unk37E;
    /* 0x35F */ u8 unk37F[0x7B7];
    /* 0xB16 */ u16 unkC46;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
    /* 0x324 */ u8 unk324[0x26];
    /* 0x34A */ volatile u8 unk34A;
    /* 0x34B */ u8 unk34B;
    /* 0x34C */ u8 unk34C[0x32];
    /* 0x37E */ u8 unk37E;
    /* 0x37F */ u8 unk37F[0x8C7];
    /* 0xC46 */ u16 unkC46;
#endif
} Unk84350;

extern s32 gWeaponShopStep;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern Unk84350 D_80084350;
extern u8 D_80084670;
extern void *gDlgText;
extern u8 D_800F97FC[];
extern u8 D_800F89D4[];
extern u8 D_800F8B50[];
extern u8 D_800F8D40[];
extern void *D_800F9E60[];
extern void *D_800F97D4[];
extern u8 D_800F874C;
extern u8 gDlgLineDone;
extern u8 D_8010D292;
extern u8 D_80100BD0;
extern Unk24 D_80092170[];
extern s32 D_8010D128[];
extern s32 gPadPressed;
extern s32 D_8010D140;

/* US 0x800C0E80 */
void WeaponShop_Greet(void) {
    if (gWeaponShopStep < 0 && D_8008A756 == 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (D_80084350.unkC46 >> 15) {
            if (D_80084350.unk320 == 0) {
                gDlgText = D_800F97FC;
            } else if (D_80084350.unk34B == 0 && D_80084350.unk34A != 0 &&
                       (D_80084350.unk37E & 0x20)) {
                D_80084350.unk37E &= ~0x20;
                gDlgText = D_800F9E60[D_80084350.unk34A - 1];
                {
                    u8 t = D_80084350.unk34A;
                    if (t == 1) {
                        D_800F874C = t;
                    } else {
                        D_800F874C = 0;
                    }
                }
            } else {
#ifdef VERSION_JP
                gDlgText = D_800F97D4[Rng_Range(10)];
                D_800F874C = 0;
#else
                void **tbl = D_800F97D4;
                void **t = &tbl[Rng_Range(10)];
                D_800F874C = 0;
                gDlgText = *t;
#endif
            }
        } else {
            gDlgText = D_800F89D4;
        }
        gDlgLineDone = 0;
        D_8010D292 = 0;
    }
    if (D_80092170[7].unk4 > 0) {
        if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, D_80100BD0);
        }
    } else if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0) {
        if (D_8010D128[6] != 0 || D_8010D128[7] != 0) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && D_8010D140 != 0) {
            Snd_PlaySe(3);
            if (!(D_80084350.unkC46 >> 15)) {
                switch (D_8010D292) {
                case 0:
#ifdef VERSION_JP
                    /* JP tests only unk323, and reads unk320 through the struct. */
                    if (D_80084350.unk323 != 0) {
                        if (D_80084350.unk320 == 0) {
#else
                    if (D_80084350.unk320 == 0 || D_80084350.unk323 != 0) {
                        if (D_80084670 == 0) {
#endif
                            gDlgText = D_800F8B50;
                        } else {
                            gDlgText = D_800F8D40;
                        }
                        gDlgLineDone = 0;
                        D_8010D292 = 1;
                    } else {
                        gWeaponShopStep = 0x80000002;
                    }
                    break;
                case 1:
                    gWeaponShopStep = 0x80000002;
                    break;
                }
            } else {
                gWeaponShopStep = 0x80000002;
            }
        }
    }
}
