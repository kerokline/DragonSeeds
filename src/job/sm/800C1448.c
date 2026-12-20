#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void WeaponShop_DrawStock(s32 arg0);
u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gWeaponShopStep;
extern void *gDlgText;
extern u8 D_800F9F9C[];
extern u8 D_800F89C4[];
extern u8 gDlgLineDone;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern u8 D_80100BD0;
extern u8 D_8010DAF4;
extern u8 D_8010D322;
extern s32 D_8010D294;
extern s16 D_80092270;
extern Unk24 D_80092170[];
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern u8 D_800F874D;

/* US also tests gDlgLineDone before it reads the pad. JP does not. */
#ifdef VERSION_JP
#define TEXT_DONE 1
#else
#define TEXT_DONE (gDlgLineDone != 0)
#endif

/* US 0x800C1448 */
void WeaponShop_Browse(void) {
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        gDlgText = D_800F9F9C;
        gDlgLineDone = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_8010DAF4 = 0;
        if (D_80092270 == 0) {
            D_8010D294 = 0;
        } else {
            D_8010D294 = 1;
            D_8010D322 = 0;
        }
    }
    if (D_8010D294 != 0) {
        if (D_8010D322 < 16) {
            D_8010D322++;
            WeaponShop_DrawStock(1);
        } else if (D_80092170[7].unk4 > 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, D_80100BD0);
        }
    }
    if (D_80092270 != 0x100 && gDlgTextDone != 0) {
        D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
        if (D_8010DAF4 < 12) {
            D_8010DAF4++;
        }
#else
        if (D_8010DAF4 < 12 && gPadPaused == 0) {
            D_8010DAF4++;
        }
        if (D_80100BD1 != 0) {
            func_800D70C4(3);
        }
#endif
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            Snd_PlaySe(1);
            gWeaponShopStep = 0x80000006;
            D_800F874D = D_80100BD2;
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            Snd_PlaySe(4);
            D_80100BD2 = 0;
            gWeaponShopStep = 0x80000002;
        }
    } else if (gPadRepeat & 0x5000) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            Snd_PlaySe(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
}
