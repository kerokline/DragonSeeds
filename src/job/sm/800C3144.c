#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);
s16 Shop_SlidePos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* The field names are the US offsets. JP has shorter name fields, so the
 * JP fields are lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x157];
    /* 0x36F */ u8 unk38F;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x167];
    /* 0x38F */ u8 unk38F;
#endif
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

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

/* A text line of 2-byte glyphs. On JP it starts at 0x34 and has 13
 * glyphs: the first five are not written here. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x34];
    /* 0x034 */ s16 unk10A[13];
#else
    /* 0x000 */ u8 unk0[0x10A];
    /* 0x10A */ s16 unk10A[19];
#endif
} UnkFA164;

extern s32 gWeaponShopStep;
extern u8 gShopGearKind;
extern Unk84350 gSave;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];
extern u8 D_8010D34C;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern void *gDlgText;
extern UnkFA164 D_800FA164;
extern u8 gDlgLineDone;
extern u8 gChoiceCursor;
extern s32 gChoiceFrames;
extern s16 D_8010D2C2;
extern s16 D_8010D2BC;
extern s16 D_8010D2BE;
extern s16 D_8010D2C0;
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010D328;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C3144 */
void WeaponShop_OldGear(void) {
#ifdef VERSION_JP
    s16 tail[3] = {0x31, 0x69, 0x88};
#else
    s16 tail[2] = {0x5C6, 0x5B0};
#endif
    s32 ok;
    s16 i;

    ok = 0;
    if (gWeaponShopStep < 0) {
        gWeaponShopStep &= 0x7FFFFFFF;
        D_8010D2C2 = (gShopGearKind >> 1) & 1;
        if (D_8010D2C2 != 0) {
            switch (gShopGearKind & 1) {
            case 0:
                D_8010D2BC = gShopWeaponStats[gSave.unk38F][0] / 4;
                break;
            case 1:
                D_8010D2BC = gShopReflectorStats[gSave.unk395][0] / 4;
                break;
            }
            D_8010D2BE = 0;
            D_8010D2C0 = 1;
            for (;;) {
                s16 t = D_8010D2C0;

                if (D_8010D2BC < t) {
                    break;
                }
                D_8010D2C0 = t * 10;
                D_8010D2BE++;
            }
            D_8010D2C0 = D_8010D2BC;
#ifdef VERSION_JP
            for (i = 5; i < 13; i++) {
                if (i <= D_8010D2BE + 4) {
                    D_800FA164.unk10A[D_8010D2BE + 9 - i] = D_8010D2C0 % 10 + 0x21;
                    D_8010D2C0 /= 10;
                } else if (D_8010D2BE + 7 >= i) {
                    D_800FA164.unk10A[i] = tail[i - (D_8010D2BE + 5)];
                } else {
                    D_800FA164.unk10A[i] = 0;
                }
            }
#else
            for (i = 0; i < 19; i++) {
                if (i <= D_8010D2BE - 1) {
                    D_800FA164.unk10A[D_8010D2BE - 1 - i] = D_8010D2C0 % 10 + 0x5B6;
                    D_8010D2C0 /= 10;
                } else if (D_8010D2BE + 1 >= i) {
                    D_800FA164.unk10A[i] = tail[i - D_8010D2BE];
                } else {
                    D_800FA164.unk10A[i] = 0;
                }
            }
#endif
            gDlgText = &D_800FA164;
            gDlgLineDone = 0;
            gChoiceCursor = 0;
            gChoiceFrames = 0;
            D_8010D322 = 0;
            switch (gShopGearKind & 1) {
            case 0:
                Tim_LoadEntryAt((gSave.unk38F >> 1) + 0x2C, 0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                Tim_LoadEntryAt((gSave.unk395 >> 1) + 5, 0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else {
            switch (gShopGearKind & 1) {
            case 0:
                gSave.unk38F = (D_8009E0DC[D_8010D34C] +
                                     D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                break;
            case 1:
                gSave.unk395 = (D_8009E0E0[D_8010D34C] +
                                     D_800F8768[D_8010D34C][D_8010D323] - 5) * 2;
                break;
            }
            gWeaponShopStep = 0x80000002;
        }
    }
    if (D_8010D2C2 != 0) {
        if (D_8010D322 < 16) {
            D_8010D322++;
        }
        D_8010DAE0.unkD = 0x32;
        D_8010DAE0.unkC = 0;
        D_8010DAE0.unkE = 0x96;
        D_8010D328.unk4 = D_8010DAE0.unk4 = Shop_SlidePos(0, 0, D_8010D322, -0x70);
        D_8010DAE0.unk6 = -0x48;
        D_8010DAE0.unkA = 0x68;
        D_8010DAE0.unk8 = 0x68;
        GsSortFastSprite(&D_8010D328, gOt2[D_800972FC], 1);
        GsSortBoxFill(&D_8010DAE0, gOt2[D_800972FC], 1);
        if (gDlgTextState[6] != 0) {
            ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
        }
#ifndef VERSION_JP
        if (gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
            return;
        }
#endif
        if (gDlgTextState[6] != 0 && ok != 0 && D_8010D328.unk4 == -0x70) {
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (gChoiceCursor == 0) {
                    switch (gShopGearKind & 1) {
                    case 0:
                        gSave.unk38F = (D_8009E0DC[D_8010D34C] +
                                             D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                        break;
                    case 1:
                        gSave.unk395 = (D_8009E0E0[D_8010D34C] +
                                             D_800F8768[D_8010D34C][D_8010D323] - 5) * 2;
                        break;
                    }
                    gSave.unk224 += D_8010D2BC;
                    if (gSave.unk224 > 99999999) {
                        gSave.unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                    gWeaponShopStep = 0x80000002;
                } else {
                    gWeaponShopStep = 0x80000009;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gWeaponShopStep = 0x80000009;
            } else if (gPadRepeat & 0x5000) {
                Snd_PlaySe(0);
                gChoiceCursor ^= 1;
            }
        }
    }
}
