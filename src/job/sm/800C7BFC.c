#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers (__floatsidf, __addsf3 and others).
 * The region map gives their US exe addresses.
 */

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Item_RaiseStat(s16 *p, s16 a, s16 b);
void JunkShop_DrawItems(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
/* JP keeps the text at offset 0 of each record. */
#ifdef VERSION_JP
    /* 0x00 */ s16 unk4C[19];
#else
    /* 0x00 */ u8 unk0[0x4C];
    /* 0x4C */ s16 unk4C[19];
#endif
} Unk95C;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4[8];
} Unk12;

extern Unk12 gJunkWeaponStats[];
extern Unk12 gJunkReflectorStats[];
extern u8 D_800FCEA4;
extern s16 gJunkItemPrices[];
extern u8 D_800FEA10[];
extern Unk95C D_8010082C;
extern Unk95C D_801008C4;
extern Unk95C *D_8010095C[];
extern u8 D_80100984[];
extern u8 D_80100A1C[];
extern u8 gShopSlideStep;
extern u8 gDlgLineDone;
extern s32 gDlgTextDone;
extern u8 D_8010D322;
extern s32 gJunkDayItems[];
extern s16 D_8010D380;
extern s32 gJunkShopStep;
extern s16 D_8010DAE4;
extern void *gDlgText;
extern Unk24 D_8010DB20;

#ifdef VERSION_JP
/* JP-only: five glyphs after a number. JP 0x800C6144 (US 0x800C8AEC)
 * copies it too, so it is a file-scope object, not a local initializer. */
typedef struct {
    s16 v[5];
} Tail5;
const Tail5 D_8009C784_jp = {{0x042C, 0x006A, 0x0081, 0x007D, 0x007A}};
#endif

/* JP digit glyphs start at 0x21, US digit glyphs at 0x5B6. Case 7 writes
 * its digit to text[3] on JP and to text[0] on US. */
#ifdef VERSION_JP
#define DIGIT_0 0x21
#define DIGIT_0F 33.0f
#define C7 3
#else
#define DIGIT_0 0x5B6
#define DIGIT_0F 1462.0f
#define C7 0
#endif

/* US 0x800C7BFC */
void JunkShop_UseItem(void) {
    float f;
    s16 t;
    s16 q;
    s16 i;
#ifdef VERSION_JP
    Tail5 b1 = D_8009C784_jp;
    s16 b2[4] = {0x00B3, 0x00D4, 0x00E8, 0x007E};
#endif

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        if (gSave[0].unk224 >= gJunkItemPrices[gJunkDayItems[D_8010D380]]) {
            if ((gJunkDayItems[D_8010D380] == 8 &&
                 (gSave[0].unk320[0].unk6F[0].unk0 == 100 || gSave[0].unk320[0].unk6F[0].unk0 % 2)) ||
                (gJunkDayItems[D_8010D380] == 9 &&
                 (gSave[0].unk320[0].unk6F[1].unk0 == 0x4E || gSave[0].unk320[0].unk6F[1].unk0 % 2))) {
            } else if (D_800FCEA4 == 3) {
                D_800FCEA4 = 2 - D_8010D380;
            } else {
                D_800FCEA4 = 0;
            }
            switch (gJunkDayItems[D_8010D380]) {
            case 0:
            case 1:
            case 2:
                if (gJunkDayItems[D_8010D380] == gSave[0].unk320[0].unk2) {
                    f = ((gSave[0].unk320[0].unk46 + gSave[0].unk320[0].unk48 * 0.01) * 0.04) *
                        (gSave[0].unk320[0].unk5A + gSave[0].unk320[0].unk5C * 0.01);
                    t = f;
                    gSave[0].unk320[0].unk46 += t;
                    gSave[0].unk320[0].unk48 += (s16)(f - t) * 100;
                    if (gSave[0].unk320[0].unk46 >= 1000) {
                        f = f - (gSave[0].unk320[0].unk46 - 999);
                        gSave[0].unk320[0].unk46 = 999;
                        gSave[0].unk320[0].unk48 = 99;
                    }
                    if (f >= 1.0f) {
                        Snd_PlaySe(11);
                    }
                    t = f;
                    q = t / 10;
#ifdef VERSION_JP
                    if (q == 0) {
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[6] = t + 0x21;
                        for (i = 7; i < 11; i++) {
                            *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = b2[i - 7];
                        }
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[11] = 0;
                    } else {
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[6] = q + 0x21;
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[7] =
                            t - (s16)(f / 10.0f) * 10 + 0x21;
                        for (i = 8; i < 12; i++) {
                            *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = b2[i - 8];
                        }
                    }
                } else {
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[6] = 0x21;
                    for (i = 7; i < 11; i++) {
                        *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = b2[i - 7];
                    }
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[11] = 0;
                }
#else
                    if (q == 0) {
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[0] = t + 0x5B6;
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = 0;
                        }
                    } else {
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[0] = q + 0x5B6;
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[1] =
                            t - (s16)(f / 10.0f) * 10 + 0x5B6;
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = 0;
                        }
                    }
                } else {
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[0] = 0x5B6;
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[1] = 0x5B0;
                    for (i = 2; i < 18; i++) {
                        *(D_8010095C[gJunkDayItems[D_8010D380]]->unk4C + i) = 0;
                    }
                }
#endif
                gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                Snd_PlaySe(9);
                break;
            case 3:
            case 4:
            case 5:
                switch (gJunkDayItems[D_8010D380]) {
                case 3:
                    Item_RaiseStat(&gSave[0].unk320[0].unk42, gSave[0].unk320[0].unk56,
                                  gSave[0].unk320[0].unk58);
                    break;
                case 4:
                    Item_RaiseStat(&gSave[0].unk320[0].unk3A, gSave[0].unk320[0].unk4E,
                                  gSave[0].unk320[0].unk50);
                    break;
                case 5:
                    Item_RaiseStat(&gSave[0].unk320[0].unk3E, gSave[0].unk320[0].unk52,
                                  gSave[0].unk320[0].unk54);
                    break;
                }
                gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                Snd_PlaySe(9);
                break;
            case 6:
                if (gSave[0].unk320[0].unk60 >= 99 || gSave[0].unk320[0].unk0 == 2) {
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[3] = DIGIT_0;
                } else {
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].unk60++;
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[3] = DIGIT_0 + 1;
                }
                gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                Snd_PlaySe(9);
                break;
            case 7:

                if (gSave[0].unk320[0].unk0 < 2) {
                    if (gSave[0].unk320[0].unk5F >= 0x5F) {
                        f = 99 - gSave[0].unk320[0].unk5F;
                        gSave[0].unk320[0].unk5F = 99;
                        if (f >= 0.0f) {
                            D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[C7] = f + DIGIT_0F;
                        } else {
                            D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[C7] = DIGIT_0;
                        }
                        if (f != 0.0f) {
                            Snd_PlaySe(11);
                        }
                    } else {
                        Snd_PlaySe(11);
                        gSave[0].unk320[0].unk5F += 5;
                        D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[C7] = DIGIT_0 + 5;
                    }
                } else {
                    D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[C7] = DIGIT_0;
                }
#ifndef VERSION_JP
                D_8010095C[gJunkDayItems[D_8010D380]]->unk4C[1] = 0x5B0;
#endif
                gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                Snd_PlaySe(9);
                break;
            case 8:
                if (gSave[0].unk320[0].unk6F[0].unk0 == 100) {
                    gDlgText = D_80100984;
                    break;
                }
                switch (gSave[0].unk320[0].unk6F[0].unk0 & 1) {
                case 0:
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].unk6F[0].unk0++;
                    gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                    Snd_PlaySe(9);
                    f = gJunkWeaponStats[gSave[0].unk320[0].unk6F[0].unk0].unk2 -
                        gJunkWeaponStats[gSave[0].unk320[0].unk6F[0].unk0 - 1].unk2;
                    q = f / 10.0f;
#ifdef VERSION_JP
                    if (q == 0) {
                        D_8010082C.unk4C[6] = f + 33.0f;
                        for (i = 7; i < 11; i++) {
                            D_8010082C.unk4C[i] = b2[i - 7];
                        }
                        D_8010082C.unk4C[11] = 0;
                    } else {
                        D_8010082C.unk4C[6] = q + 0x21;
                        D_8010082C.unk4C[7] = (f - q * 10) + 33.0f;
                        for (i = 8; i < 12; i++) {
                            D_8010082C.unk4C[i] = b2[i - 8];
                        }
                    }
#else
                    if (q == 0) {
                        D_8010082C.unk4C[0] = f + 1462.0f;
                        D_8010082C.unk4C[1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            D_8010082C.unk4C[i] = 0;
                        }
                    } else {
                        D_8010082C.unk4C[0] = q + 0x5B6;
                        D_8010082C.unk4C[1] = (f - q * 10) + 1462.0f;
                        D_8010082C.unk4C[2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            D_8010082C.unk4C[i] = 0;
                        }
                    }
#endif
                    gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                    break;
                case 1:
                    gDlgText = D_80100A1C;
                    break;
                }
                break;
            case 9:
                if (gSave[0].unk320[0].unk6F[1].unk0 == 0x4E) {
                    gDlgText = D_80100984;
                    break;
                }
                switch (gSave[0].unk320[0].unk6F[1].unk0 & 1) {
                case 0:
                    Snd_PlaySe(11);
                    gSave[0].unk320[0].unk6F[1].unk0++;
                    gSave[0].unk224 -= gJunkItemPrices[gJunkDayItems[D_8010D380]];
                    Snd_PlaySe(9);
                    f = gJunkReflectorStats[gSave[0].unk320[0].unk6F[1].unk0].unk2 -
                        gJunkReflectorStats[gSave[0].unk320[0].unk6F[1].unk0 - 1].unk2;
                    q = f / 10.0f;
#ifdef VERSION_JP
                    if (q == 0) {
                        D_801008C4.unk4C[4] = f + 33.0f;
                        for (i = 5; i < 10; i++) {
                            D_801008C4.unk4C[i] = b1.v[i - 5];
                        }
                        D_801008C4.unk4C[10] = 0;
                    } else {
                        D_801008C4.unk4C[4] = q + 0x21;
                        D_801008C4.unk4C[5] = (f - q * 10) + 33.0f;
                        for (i = 6; i < 11; i++) {
                            D_801008C4.unk4C[i] = b1.v[i - 6];
                        }
                    }
#else
                    if (q == 0) {
                        D_801008C4.unk4C[0] = f + 1462.0f;
                        D_801008C4.unk4C[1] = 0x5B0;
                        for (i = 2; i < 18; i++) {
                            D_801008C4.unk4C[i] = 0;
                        }
                    } else {
                        D_801008C4.unk4C[0] = q + 0x5B6;
                        D_801008C4.unk4C[1] = (f - q * 10) + 1462.0f;
                        D_801008C4.unk4C[2] = 0x5B0;
                        for (i = 3; i < 19; i++) {
                            D_801008C4.unk4C[i] = 0;
                        }
                    }
#endif
                    gDlgText = D_8010095C[gJunkDayItems[D_8010D380]];
                    break;
                case 1:
                    gDlgText = D_80100A1C;
                    break;
                }
                break;
            }
        } else {
            gDlgText = D_800FEA10;
        }
        gDlgLineDone = 0;
        gShopSlideStep = 0;
        D_8010D322 = 14;
        D_8010DB20.w = 0x10;
        D_8010DB20.h = 0x10;
        D_8010DB20.v = 0x90;
        D_8010DB20.x = -8;
        D_8010DB20.y = 0x58;
    }
    if (D_8010DAE4 < 0xDC && D_8010D322 < 0x20) {
        D_8010D322++;
        JunkShop_DrawItems();
    } else if (gSprites[7].x > 0) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    } else if (gDlgTextDone != 0) {
        D_8010DB20.u = (gFrameCount * 2 & 0x10) - 0x20;
        GsSortSprite(&D_8010DB20, &gOt2[D_800972FC], 1);
    } else {
        return;
    }
#ifdef VERSION_JP
    if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
#else
    if (gDlgTextDone != 0 && gSprites[7].x == 0 && (gPadPressed & SM_PAD_CLOSE)) {
#endif
        Snd_PlaySe(3);
        if (D_800FCEA4 == 0) {
            gJunkShopStep = 0x80000004;
        } else {
            gJunkShopStep = 0x80000002;
        }
    }
}
