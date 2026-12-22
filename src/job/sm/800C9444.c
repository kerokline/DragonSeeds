#include "sm.h"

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
extern s32 gDlgTextDone;
extern s32 gDlgTextState[];

/* US 0x800C9444 */
void JunkShop_AskEquip(void) {
    s32 sel;
    s32 ok;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if ((gSave[0].unk238 >> 2) == 4) {
            D_8010D362 = 1;
            D_8010D363 = 1;
        } else {
            switch (sel = gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk224 >= gJunkWeaponStats[D_8010D323].unk0) {
                    gSave[0].unk224 -= gJunkWeaponStats[D_8010D323].unk0;
                    Snd_PlaySe(9);
                    D_8010D362 = 1;
                } else {
                    D_8010D362 = 0;
                }
                break;
            case 1:
                if (gSave[0].unk224 >= gJunkReflectorStats[D_8010D323].unk0) {
                    gSave[0].unk224 -= gJunkReflectorStats[D_8010D323].unk0;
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
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        if ((gSprites[7].x = gSprites[8].x = gSprites[9].x =
                 Shop_SlideDistance(0, gShopSlideStep)) == 0) {
            switch (gShopGearKind & 1) {
            case 0:
                ok = gSave[0].unk239[D_8010D323] < 200;
                break;
            case 1:
                ok = gSave[0].unk29D[D_8010D323] < 200;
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
                if (gSave[0].unk320[0].unk0 == 0) {
                    gJunkShopStep = 0x8000000A;
                } else {
                    gDlgText = D_800FF5FC[Rng_Range(4)];
                    gDlgLineDone = 0;
                }
                D_8010D363 = 1;
            }
        } else if (gSave[0].unk238 >= 2) {
            gSave[0].unk238 = 0;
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
                } else if ((gSave[0].unk238 >> 2) == 4 && D_8010D322 >= 32) {
                    gDlgText = D_800FFA20;
                    gDlgLineDone = 0;
                    D_8010D363 = 2;
                }
                if ((gSave[0].unk238 >> 2) != 4) {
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
                            if (gSave[0].unk320[0].unk6F[0].unk0 != 100 &&
                                gSave[0].unk320[0].unk28[0] > D_8010D34C) {
                                gShopGearKind |= 2;
                            }
                            gJunkShopStep = 0x80000009;
                            break;
                        case 1:
                            if (gSave[0].unk320[0].unk6F[1].unk0 != 0x4E &&
                                gSave[0].unk320[0].unk28[0] > D_8010D34C) {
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
