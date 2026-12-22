#include "sm.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[10];
} Unk12;

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern u8 gShopGearKind;
extern u8 gDlgLineDone;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern s16 D_8010D32C;
extern u8 D_8010D328[];
extern Unk12 gJunkWeaponStats[];
extern Unk12 gJunkReflectorStats[];
extern void *gDlgText;
extern u8 D_800FF60C[];
extern u8 D_800FFC5C[];
extern u8 D_800FCEA4;
extern UnkDAE0 D_8010DAE0;
extern u8 gShopSlideStep;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;

/* US 0x800CA080 */
void JunkShop_SendHome(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        switch ((gShopGearKind >> 1) & 1) {
        case 0:
            switch (gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk239[D_8010D323] >= 200) {
                    gDlgText = D_800FF60C;
                    gSave[0].unk224 += gJunkWeaponStats[D_8010D323].unk0;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    gSave[0].unk239[D_8010D323]++;
                    gDlgText = D_800FFC5C;
                }
                break;
            case 1:
                if (gSave[0].unk29D[D_8010D323] >= 200) {
                    gDlgText = D_800FF60C;
                    gSave[0].unk224 += gJunkReflectorStats[D_8010D323].unk0;
                    if (gSave[0].unk224 > 99999999) {
                        gSave[0].unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    gSave[0].unk29D[D_8010D323]++;
                    gDlgText = D_800FFC5C;
                }
                break;
            }
            break;
        case 1:
            switch (gShopGearKind & 1) {
            case 0:
                if (gSave[0].unk239[gSave[0].unk320[0].unk6F[0].unk0] < 200) {
                    gSave[0].unk239[gSave[0].unk320[0].unk6F[0].unk0]++;
                    gDlgText = D_800FFC5C;
                    if (gSave[0].unk320[0].unk28[0] > D_8010D34C) {
                        gSave[0].unk320[0].unk6F[0].unk0 = D_8010D323;
                    }
                } else {
                    gDlgText = D_800FF60C;
                }
                break;
            case 1:
                if (gSave[0].unk29D[gSave[0].unk320[0].unk6F[1].unk0] >= 200) {
                    gDlgText = D_800FF60C;
                } else {
                    gSave[0].unk29D[gSave[0].unk320[0].unk6F[1].unk0]++;
                    gDlgText = D_800FFC5C;
                    if (gSave[0].unk320[0].unk28[0] > D_8010D34C) {
                        gSave[0].unk320[0].unk6F[1].unk0 = D_8010D323;
                    }
                }
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (D_8010D322 < 32) {
        D_8010D322++;
        D_8010DAE0.unkD = 0x32;
        D_8010DAE0.unkC = 0;
        D_8010DAE0.unkE = 0x96;
        if (gSave[0].unk320[0].unk28[0] > D_8010D34C) {
            D_8010D32C = D_8010DAE0.unk4 =
                (14 - D_8010D322) * (D_8010D322 - 14) - 0x70;
        } else {
            D_8010D32C = D_8010DAE0.unk4 =
                (16 - D_8010D322) * (D_8010D322 - 16) - 0x34;
        }
        D_8010DAE0.unk6 = -0x48;
        D_8010DAE0.unk8 = D_8010DAE0.unkA = 0x68;
        GsSortFastSprite(D_8010D328, &gOt2[D_800972FC], 1);
        GsSortBoxFill(&D_8010DAE0, &gOt2[D_800972FC], 1);
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && gSprites[7].x == 0 && gDlgTextDone != 0) {
        Dlg_DrawNextIcon();
    }
#else
    if (gDlgLineDone != 0 && gSprites[7].x == 0) {
        if (gDlgTextState[6] != 0 || (gDlgTextState[7] != 0 && gDlgText == D_800FF60C)) {
            Dlg_DrawNextIcon();
        }
    }
#endif
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        D_800FCEA4 = 0;
        gJunkShopStep = 0x80000004;
    }
}
