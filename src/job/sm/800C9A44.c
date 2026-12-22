#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Dlg_DrawNextIcon(void);

/* The field names are the US offsets. JP has shorter name fields, so the
 * JP fields are lower (as in 800C3144.c). */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x110];
    /* 0x328 */ u8 unk348;
    /* 0x329 */ u8 unk349[0x46];
    /* 0x36F */ u8 unk38F[7];
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x120];
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349[0x46];
    /* 0x38F */ u8 unk38F[7];
#endif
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
 * glyphs. */
typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ s16 unk98[13];
#else
    /* 0x00 */ u8 unk0[0x98];
    /* 0x98 */ s16 unk98[19];
#endif
} UnkFFAB8;

extern s32 gJunkShopStep;
extern u8 gShopGearKind;
extern Unk84350 gSave;
extern s16 gJunkWeaponStats[][6];
extern s16 gJunkReflectorStats[][6];
extern u8 D_8010D34C;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern void *gDlgText;
extern UnkFFAB8 D_800FFAB8;
extern u8 D_800FFBC4[];
extern u8 gDlgLineDone;
extern u8 gChoiceCursor;
extern s32 gChoiceFrames;
extern s16 D_8010D36A;
extern s16 D_8010D36C;
extern s16 D_8010D364;
extern s16 D_8010D366;
extern s16 D_8010D368;
extern s8 D_800FCEA4;
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010D328;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s32 gPadPressed;
extern s32 gPadRepeat;

/* US 0x800C9A44 */
void JunkShop_OldGear(void) {
#ifdef VERSION_JP
    s16 tail[6] = {0x31, 0x6D, 0xA7, 0x62, 0x85, 0x15};
#else
    s16 tail[2] = {0x5C6, 0x5B0};
#endif
    s32 ok;
    s16 i;
    /* The temps keep fold() from moving the constants: retail adds -7, -4
       and -0x37 before the subtract. */
    s32 t;

    ok = 0;
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if (gSave.unk348 <= D_8010D34C) {
            D_8010D36A = 0;
            D_8010D36C = 1;
            gDlgText = D_800FFBC4;
            gDlgLineDone = 0;
        } else {
            D_8010D36A = 1;
            D_8010D36C = (gShopGearKind >> 1) & 1;
            if (D_8010D36C != 0) {
                switch (gShopGearKind & 1) {
                case 0:
                    D_8010D364 = gJunkWeaponStats[gSave.unk38F[0]][0] / 4;
                    break;
                case 1:
                    D_8010D364 = gJunkReflectorStats[gSave.unk38F[6]][0] / 4;
                    break;
                }
                D_8010D366 = 0;
                D_8010D368 = 1;
                for (;;) {
                    s16 t = D_8010D368;

                    if (D_8010D364 < t) {
                        break;
                    }
                    D_8010D368 = t * 10;
                    D_8010D366++;
                }
                D_8010D368 = D_8010D364;
#ifdef VERSION_JP
                for (i = 0; i < 13; i++) {
                    if (i < D_8010D366) {
                        D_800FFAB8.unk98[D_8010D366 - (i + 1)] = D_8010D368 % 10 + 0x21;
                        D_8010D368 /= 10;
                    } else if (i < D_8010D366 + 6) {
                        D_800FFAB8.unk98[i] = tail[i - D_8010D366];
                    } else {
                        D_800FFAB8.unk98[i] = 0;
                    }
                }
#else
                for (i = 4; i < 19; i++) {
                    if (i <= D_8010D366 + 3) {
                        s32 t = i - 7;

                        D_800FFAB8.unk98[D_8010D366 - t] = D_8010D368 % 10 + 0x5B6;
                        D_8010D368 /= 10;
                    } else if (D_8010D366 + 5 >= i) {
                        s32 t;

                        D_800FFAB8.unk98[i] = tail[(t = i - 4) - D_8010D366];
                    } else {
                        D_800FFAB8.unk98[i] = 0;
                    }
                }
#endif
                gDlgText = &D_800FFAB8;
                gDlgLineDone = 0;
                gChoiceCursor = 0;
                gChoiceFrames = 0;
                D_8010D322 = 0;
                Tim_LoadEntryAt((gSave.unk38F[(gShopGearKind & 1) * 6] >> 1) -
                                  (t = (gShopGearKind & 1) * 39 - 0x37),
                              0x280, 0, 0x2C0, 0x1F9);
            } else {
                gSave.unk38F[(gShopGearKind & 1) * 6] = D_8010D323;
                gJunkShopStep = 0x80000004;
                D_800FCEA4 = 0;
            }
        }
    }
    if (D_8010D36C != 0) {
        if (D_8010D36A != 0 && D_8010D322 < 14) {
            D_8010D322++;
        }
        D_8010DAE0.unkD = 0x32;
        D_8010DAE0.unkE = 0x96;
        D_8010DAE0.unk6 = -0x48;
        D_8010DAE0.unkC = 0;
        D_8010DAE0.unkA = 0x68;
        D_8010DAE0.unk8 = 0x68;
        D_8010D328.unk4 = D_8010DAE0.unk4 = (14 - D_8010D322) * (D_8010D322 - 14) - 0x70;
        GsSortFastSprite(&D_8010D328, gOt2[D_800972FC], 1);
        GsSortBoxFill(&D_8010DAE0, gOt2[D_800972FC], 1);
        if (D_8010D36A != 0) {
            if (gDlgTextDone != 0) {
                ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
            }
        } else if (gDlgTextDone != 0 && gDlgLineDone != 0) {
            Dlg_DrawNextIcon();
        }
        if (D_8010D36A != 0) {
#ifdef VERSION_JP
            if (gDlgTextDone != 0 && ok != 0) {
#else
            if (gDlgTextState[7] != 0) {
                Dlg_DrawNextIcon();
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                }
                return;
            }
            if (gDlgTextState[6] != 0 && ok != 0) {
#endif
                if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (gChoiceCursor == 0) {
                        gSave.unk38F[(gShopGearKind & 1) * 6] = D_8010D323;
                        gSave.unk224 += D_8010D364;
                        if (gSave.unk224 > 99999999) {
                            gSave.unk224 = 99999999;
                        }
                        Snd_PlaySe(9);
                        gJunkShopStep = 0x80000004;
                        D_800FCEA4 = 0;
                    } else {
                        gJunkShopStep = 0x8000000A;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gJunkShopStep = 0x8000000A;
                } else if (gPadRepeat & 0x5000) {
                    Snd_PlaySe(0);
                    gChoiceCursor ^= 1;
                }
                return;
            }
        }
        if (D_8010D36A == 0 && gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            Snd_PlaySe(3);
            gJunkShopStep = 0x8000000A;
        }
    }
}
