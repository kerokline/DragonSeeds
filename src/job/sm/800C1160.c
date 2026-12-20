#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xB16];
    /* 0xB16 */ u16 unkC46;
#else
    /* 0x000 */ u8 unk0[0xC46];
    /* 0xC46 */ u16 unkC46;
#endif
} Unk84350;

extern s32 gWeaponShopStep;
extern Unk84350 D_80084350;
extern void *gDlgText;
extern u8 D_800F9E6C[];
extern u8 D_800F89B4[];
extern u8 gDlgLineDone;
extern u8 D_8010D322;
extern u8 D_8010DAF4;
extern u8 D_8010D323;
extern u8 D_8010D34C;
extern u8 D_800F874D;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern s32 D_8010D140;
extern s32 D_8005ACA8;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_80092270;

/* US 0x800C1160 */
void WeaponShop_Menu(void) {
    s16 i;
    u8 sel;

    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        if (!(D_80084350.unkC46 >> 15)) {
            D_80084350.unkC46 |= 0x8000;
        }
        gDlgText = D_800F9E6C;
        gDlgLineDone = 0;
        D_8010D322 = 0;
        D_8010DAF4 = 0;
        D_8010D323 = 0;
        D_8010D34C = 0;
        D_800F874D = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
    }
    if (D_8010D140 != 0) {
        D_80100BD1 = func_800D360C(D_800F89B4, 3, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
        if (D_8010DAF4 < 12) {
            D_8010DAF4++;
        }
#else
        if (D_8010DAF4 < 12 && D_8005ACA8 == 0) {
            D_8010DAF4++;
        }
        if (D_80100BD1 != 0) {
            func_800D70C4(3);
        }
#endif
    }
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_80092270 == 0) {
            for (i = 0; i < 3; i++) {
                sel = D_80100BD2;
                if (sel == i) {
                    Snd_PlaySe(1);
                    gWeaponShopStep = sel + 0x80000003;
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            Snd_PlaySe(4);
            gWeaponShopStep = 0x80000004;
        }
    } else if (gPadRepeat & 0x1000) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            Snd_PlaySe(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
}
