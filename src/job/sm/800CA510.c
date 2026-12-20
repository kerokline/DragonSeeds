#include "sm.h"

/* The field names are the US offsets. On JP, the fields are 0x10 lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x10];
    /* 0x228 */ u8 unk238;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x10];
    /* 0x238 */ u8 unk238;
#endif
} Unk84350;

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void func_800CA994(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern u8 D_80084588;
extern u8 D_8010D374;
extern void *gDlgText;
extern u8 D_800FE198[];
extern u8 D_800FE314[];
extern u8 D_800FE8E0[];
extern u8 D_800FE3AC[];
extern void *D_80100BC0[];
extern u8 gDlgLineDone;
extern s16 D_8010D370;
extern s16 D_8010D36E;
extern s16 D_8010D372;
extern u8 D_8010D322;
extern s32 D_80100BD4;
extern u8 D_80100BD0;
extern u8 D_80100BD8;
extern Unk24 D_80092170[];
extern s16 D_80092270;
extern s16 D_8008A750[];
extern s32 D_8010D144;
extern s32 D_8010D128[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk84350 D_80084350;

/* US 0x800CA510 */
void JunkShop_SellTrophy(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        D_8010D374 = D_80084588 >> 2;
        switch (D_8010D374) {
        case 0:
            gDlgText = D_800FE198;
            break;
        case 4:
            gDlgText = D_800FE8E0;
            break;
        default:
            gDlgText = D_800FE314;
            break;
        }
        gDlgLineDone = 0;
        D_8010D370 = 0;
        D_8010D36E = 0;
        D_8010D372 = 0;
        D_8010D322 = 0;
        D_80100BD4 = 0;
    }
    if (D_80092170[7].unk4 > 0) {
        if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, D_80100BD0);
        }
        if (D_80092270 == 0) {
            D_8010D36E = 1;
        }
    }
    if (D_8010D144 != 0 && D_8010D374 != 4) {
        Dlg_DrawNextIcon();
    }
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0 && D_8010D374 == 4) {
        if (D_8010D370 == 0) {
            if (D_8010D322 < 16) {
                D_8010D322++;
            }
        } else if (D_8010D322 != 0) {
            D_8010D322--;
        }
        func_800CA994();
    }
    if (D_8010D36E == 0 || D_8010D128[6] == 0) {
        return;
    }
    if (D_8010D374 == 4) {
        Dlg_DrawNextIcon();
        if (gPadPressed & SM_PAD_CLOSE) {
            Snd_PlaySe(3);
            gJunkShopStep = 0x80000008;
        }
    } else if (D_8010D370 == 0) {
        if (Menu_DrawChoices(D_80100BD8, 0, 2) == 0) {
            return;
        }
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (D_80100BD8 == 0) {
                gDlgText = D_800FE3AC;
                gDlgLineDone = 0;
                D_8010D372 = 1;
            } else {
                gDlgLineDone = 0;
                D_8010D372 = 0;
                gDlgText = D_80100BC0[D_8010D374];
            }
            D_8010D370 = 1;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gDlgLineDone = 0;
            D_8010D370 = 1;
            D_8010D372 = 0;
            gDlgText = D_80100BC0[D_8010D374];
        } else if (gPadRepeat & 0x5000) {
            if (D_8010D128[6] != 0) {
                Snd_PlaySe(0);
                D_80100BD8 ^= 1;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (D_8010D128[7] != 0) {
            Snd_PlaySe(0);
        }
        if (D_8010D372 != 0) {
            D_80084350.unk224 += 5000;
            if (D_80084350.unk224 > 99999999) {
                D_80084350.unk224 = 99999999;
            }
            Snd_PlaySe(9);
            D_80084350.unk238 = 0;
        } else {
            D_80084350.unk238 &= 3;
            D_80084350.unk238 |= ++D_8010D374 << 2;
        }
        gJunkShopStep = 0x80000014;
    }
}
