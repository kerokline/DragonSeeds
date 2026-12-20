#include "sm.h"

/* The field names are the US offsets. On JP, the fields are 0x10 lower up
 * to unk29D, and 0x20 lower from unk348 on. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x10];
    /* 0x228 */ u8 unk238;
    /* 0x229 */ u8 unk239[0x64];
    /* 0x28D */ u8 unk29D[0x9B];
    /* 0x328 */ u8 unk348;
    /* 0x329 */ u8 unk349[0x46];
    /* 0x36F */ u8 unk38F;
    /* 0x370 */ u8 unk390[5];
    /* 0x375 */ u8 unk395;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x10];
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0x64];
    /* 0x29D */ u8 unk29D[0xAB];
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349[0x46];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
#endif
} Unk84350;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[10];
} Unk12;

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

void func_800CA994(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern Unk84350 D_80084350;
extern u8 D_80084588;
extern u8 D_80084670;
extern u8 D_8010D362;
extern u8 D_8010D363;
extern u8 D_800F874D;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern Unk12 D_800FC634[];
extern Unk12 D_800FCAF0[];
extern void *gDlgText;
extern u8 D_8009FAB8[];
extern u8 D_800FEA10[];
extern u8 D_800FFA20[];
extern void *D_800FF5FC[];
extern u8 gDlgLineDone;
extern u8 D_80100BD0;
extern u8 D_80100BD8;
extern s32 D_80100BD4;
extern Unk24 D_80092170[];
extern s32 D_8010D140;
extern s32 D_8010D128[];
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C9444 */
void JunkShop_AskEquip(void) {
    s32 sel;
    s32 ok;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if ((D_80084350.unk238 >> 2) == 4) {
            D_8010D362 = 1;
            D_8010D363 = 1;
        } else {
            switch (sel = D_800F874D & 1) {
            case 0:
                if (D_80084350.unk224 >= D_800FC634[D_8010D323].unk0) {
                    D_80084350.unk224 -= D_800FC634[D_8010D323].unk0;
                    Snd_PlaySe(9);
                    D_8010D362 = 1;
                } else {
                    D_8010D362 = 0;
                }
                break;
            case 1:
                if (D_80084350.unk224 >= D_800FCAF0[D_8010D323].unk0) {
                    D_80084350.unk224 -= D_800FCAF0[D_8010D323].unk0;
                    Snd_PlaySe(9);
                    D_8010D362 = sel;
                } else {
                    D_8010D362 = 0;
                }
                break;
            }
            D_8010D363 = 0;
        }
        gDlgText = D_8009FAB8;
        gDlgLineDone = 0;
        D_80100BD0 = 0;
        D_8010D322 = 16;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
    }
    if (D_8010D322 < 32) {
        D_8010D322++;
        func_800CA994();
    } else if (D_80092170[7].unk4 > 0) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        if ((D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                 func_800D7080(0, D_80100BD0)) == 0) {
            switch (D_800F874D & 1) {
            case 0:
                ok = D_80084350.unk239[D_8010D323] < 200;
                break;
            case 1:
                ok = D_80084350.unk29D[D_8010D323] < 200;
                break;
            default:
                goto check;
            }
            if (!ok) {
                gJunkShopStep = 0x8000000A;
            }
        }
    } else {
        if (D_8010D363 == 0) {
            if (D_8010D362 == 0) {
                gDlgText = D_800FEA10;
                gDlgLineDone = 0;
                D_8010D363 = 2;
            } else {
                if (D_80084670 == 0) {
                    gJunkShopStep = 0x8000000A;
                } else {
                    gDlgText = D_800FF5FC[Rng_Range(4)];
                    gDlgLineDone = 0;
                }
                D_8010D363 = 1;
            }
        } else if (D_80084350.unk238 >= 2) {
            D_80084350.unk238 = 0;
        }
        if (D_8010D362 == 0 && D_8010D140 != 0) {
            Dlg_DrawNextIcon();
        }
    }
check:
    if (D_8010D362 != 0) {
        if (D_8010D128[6] != 0) {
            if (D_8010D363 == 1) {
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gDlgText = D_800FFA20;
                    gDlgLineDone = 0;
                    D_8010D363 = 2;
                } else if ((D_80084588 >> 2) == 4 && D_8010D322 >= 32) {
                    gDlgText = D_800FFA20;
                    gDlgLineDone = 0;
                    D_8010D363 = 2;
                }
                if ((D_80084588 >> 2) != 4) {
                    Dlg_DrawNextIcon();
                }
            } else if (D_8010D363 == 2) {
                if (Menu_DrawChoices(D_80100BD8, 0, 2) == 0) {
                    return;
                }
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_80100BD8 == 0) {
                        switch (D_800F874D & 1) {
                        case 0:
                            if (D_80084350.unk38F != 100 &&
                                D_80084350.unk348 > D_8010D34C) {
                                D_800F874D |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        case 1:
                            if (D_80084350.unk395 != 0x4E &&
                                D_80084350.unk348 > D_8010D34C) {
                                D_800F874D |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        }
                    } else {
                        gJunkShopStep = 0x8000000A;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gJunkShopStep = 0x8000000A;
                } else if ((gPadRepeat & 0x5000) && D_8010D128[6] != 0) {
                    Snd_PlaySe(0);
                    D_80100BD8 ^= 1;
                }
            }
            return;
        }
        if (D_8010D362 != 0) {
            return;
        }
    }
    if (D_8010D140 != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gJunkShopStep = 0x80000002;
    }
}
