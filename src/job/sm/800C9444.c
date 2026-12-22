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

void JunkShop_DrawGearOffer(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern Unk84350 gSave;
extern u8 D_80084588;
extern u8 D_80084670;
extern u8 D_8010D362;
extern u8 D_8010D363;
extern u8 gShopGearKind;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern Unk12 gJunkWeaponStats[];
extern Unk12 gJunkReflectorStats[];
extern void *gDlgText;
extern u8 gDlgEmptyLine[];
extern u8 D_800FEA10[];
extern u8 D_800FFA20[];
extern void *D_800FF5FC[];
extern u8 gDlgLineDone;
extern u8 gShopSlideStep;
extern u8 gChoiceCursor;
extern s32 gChoiceFrames;
extern Unk24 gSprites[];
extern s32 gDlgTextDone;
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C9444 */
void JunkShop_AskEquip(void) {
    s32 sel;
    s32 ok;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if ((gSave.unk238 >> 2) == 4) {
            D_8010D362 = 1;
            D_8010D363 = 1;
        } else {
            switch (sel = gShopGearKind & 1) {
            case 0:
                if (gSave.unk224 >= gJunkWeaponStats[D_8010D323].unk0) {
                    gSave.unk224 -= gJunkWeaponStats[D_8010D323].unk0;
                    Snd_PlaySe(9);
                    D_8010D362 = 1;
                } else {
                    D_8010D362 = 0;
                }
                break;
            case 1:
                if (gSave.unk224 >= gJunkReflectorStats[D_8010D323].unk0) {
                    gSave.unk224 -= gJunkReflectorStats[D_8010D323].unk0;
                    Snd_PlaySe(9);
                    D_8010D362 = sel;
                } else {
                    D_8010D362 = 0;
                }
                break;
            }
            D_8010D363 = 0;
        }
        gDlgText = gDlgEmptyLine;
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        D_8010D322 = 16;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
    }
    if (D_8010D322 < 32) {
        D_8010D322++;
        JunkShop_DrawGearOffer();
    } else if (gSprites[7].unk4 > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        if ((gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                 Shop_SlideDistance(0, gShopSlideStep)) == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                ok = gSave.unk239[D_8010D323] < 200;
                break;
            case 1:
                ok = gSave.unk29D[D_8010D323] < 200;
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
        } else if (gSave.unk238 >= 2) {
            gSave.unk238 = 0;
        }
        if (D_8010D362 == 0 && gDlgTextDone != 0) {
            Dlg_DrawNextIcon();
        }
    }
check:
    if (D_8010D362 != 0) {
        if (gDlgTextState[6] != 0) {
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
                if (Menu_DrawChoices(gChoiceCursor, 0, 2) == 0) {
                    return;
                }
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (gChoiceCursor == 0) {
                        switch (gShopGearKind & 1) {
                        case 0:
                            if (gSave.unk38F != 100 &&
                                gSave.unk348 > D_8010D34C) {
                                gShopGearKind |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        case 1:
                            if (gSave.unk395 != 0x4E &&
                                gSave.unk348 > D_8010D34C) {
                                gShopGearKind |= 2;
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
                } else if ((gPadRepeat & 0x5000) && gDlgTextState[6] != 0) {
                    Snd_PlaySe(0);
                    gChoiceCursor ^= 1;
                }
            }
            return;
        }
        if (D_8010D362 != 0) {
            return;
        }
    }
    if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        gJunkShopStep = 0x80000002;
    }
}
