#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void Dlg_DrawNextIcon(void);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x10];
    /* 0x228 */ u8 unk238;
    /* 0x229 */ u8 unk239[0xE7];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x5E];
    /* 0x36F */ u8 unk38F;
    /* 0x370 */ u8 unk390[0x5];
    /* 0x375 */ u8 unk395;
    /* 0x376 */ u8 unk396[0x7A2];
    /* 0xB18 */ u16 unkC48;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x10];
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0xE7];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x6E];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
    /* 0x396 */ u8 unk396[0x8B2];
    /* 0xC48 */ u16 unkC48;
#endif
} Unk84350;

extern s32 gWeaponShopStep;
extern s16 D_8008A750[];
extern Unk84350 D_80084350;
extern void *gDlgText;
extern u8 D_800FB42C[];
extern void *D_800FB538[];
extern s16 D_8010D298;
extern u8 gDlgLineDone;
extern s16 D_80092270;
extern s32 D_8010D144;
extern s32 D_8010D140;
extern s32 gPadPressed;
extern s32 D_8008A778;

/* US 0x800C1744 */
void WeaponShop_Leave(void) {
    if (gWeaponShopStep < 0) {
        if (D_8008A750[3] != 0) {
            goto check;
        }
        gWeaponShopStep &= 0x7FFFFFFF;
        if (D_80084350.unk320 != 0) {
            if ((D_80084350.unk224 < 40 && D_80084350.unk38F == 100 &&
                 D_80084350.unk395 == 78) ||
                (D_80084350.unk224 < 10 && D_80084350.unk38F == 100) ||
                (D_80084350.unk224 < 30 && D_80084350.unk395 == 78)) {
                gDlgText = D_800FB42C;
            } else {
                D_8010D298 = Rng_Range((D_80084350.unkC48 >> 15) | 4);
                gDlgText = D_800FB538[D_8010D298];
                if (D_8010D298 == 4 && D_80084350.unk238 < 2) {
                    D_80084350.unk238 |= 1;
                } else {
                    D_80084350.unk238 &= 0xFE;
                }
            }
        } else {
            gDlgText = D_800FB538[0];
        }
        gDlgLineDone = 0;
    }
check:
#ifdef VERSION_JP
    if (D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if (gDlgLineDone != 0 && D_80092270 == 0 && D_8010D144 != 0) {
#else
    if (gDlgLineDone != 0 && D_8008A750[3] == 0) {
        if (D_8008A750[0] == 0) {
            if (D_80092270 == 0 && D_8010D144 != 0) {
#endif
                Dlg_DrawNextIcon();
            }
            if ((gPadPressed & SM_PAD_CLOSE) && D_8010D140 != 0) {
                func_80014A68(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
            }
        } else if (D_8010D140 != 0) {
            Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
            D_8008A778 = 0x10001;
        }
    }
}
