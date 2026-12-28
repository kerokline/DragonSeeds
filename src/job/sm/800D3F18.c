#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void Breed_DrawNumber(PS1_PARAM(s16, s32) arg0, s16 arg1, s16 arg2, s32 arg3);
void Breed_DrawSpecialCount(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6);

/* US 0x800D3F18 */
void Breed_DrawStats(void) {
#ifdef VERSION_JP
    u8 u[6] = {0x00, 0x40, 0x60, 0x20, 0x80, 0xB0};
#else
    u8 u[6] = {0x00, 0xF0, 0x50, 0x20, 0x80, 0xB0};
#endif
    s16 i;
    s16 n;

    Sprite_Init(&D_8010DB48, 0x40000000, 0x1B, 0, 0x60, 0x380, 0x1E9);
    D_8010DB48.h = 0x10;
    WIDE_ANCHOR(WIDE_LEFT);
    SMOOTH_SLIDE(8, D_8010DAF8.x, 0);
    for (i = 0; i < 6; i++) {
        D_8010DB48.u = u[i];
#ifdef VERSION_JP
        D_8010DB48.w = (i / 4) * 16 + 0x20;
#else
        if (i < 2) {
            D_8010DB48.w = 0x20 - i * 16;
        } else {
            D_8010DB48.w = 0x30;
        }
#endif
        D_8010DB48.x = D_8010DAF8.x + (s16)((s16)(i / 3) * 0x38 + 8);
        if (gLabRoom == 4) {
            if ((gNurseryBoostCursor == i + 1 || gNurseryBoosts[0] == i + 1 || gNurseryBoosts[1] == i + 1) &&
                gDlgText != gNurseryMakeFirstText && gDlgText != gNurseryMakeAgainText &&
                gDlgText != gNurseryMakeText) {
                D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
            } else {
                D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x40;
            }
            D_8010DB48.y = (s16)(i % 3) * 0x18 - 0x30;
        } else {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
            D_8010DB48.y = (s16)(i % 3) * 0x18 - 0x50;
        }
        GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
    }
    D_8010DB48.u = 0xE0;
    D_8010DB48.w = 0x10;
    if (gLabRoom == 4) {
        if ((gNurseryBoostCursor == 1 && gDlgText != gNurseryMakeAgainText) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        } else {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x40;
        }
        D_8010DB48.y = -0x20;
    } else {
        D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        D_8010DB48.y = -0x40;
    }
    D_8010DB48.mx = 0;
    D_8010DB48.my = 0;
    D_8010DB48.x = D_8010DAF8.x + 0x26;
    GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
    Sprite_Init(&D_8010DB48, 0x40000000, 0x1C, 0, 0x70, 0x380, 0x1E4);
    D_8010DB48.w = 8;
    D_8010DB48.h = 0x10;
    n = gBreedPhraseStats[gBreedPhrase][0] + gBreedSpeciesStats[gBreedSpecies & 7][0];
    if (gLabRoom == 4) {
        if ((gNurseryBoostCursor == 1 && gDlgText != gNurseryMakeAgainText) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        } else {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x40;
        }
        D_8010DB48.y = -0x28;
    } else {
        D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        D_8010DB48.y = -0x48;
    }
    for (i = 0; i < 2; i++) {
        if (n % 10 < 5) {
            D_8010DB48.u = ((n % 10) << 3) - 0x28;
            D_8010DB48.v = 0;
        } else {
            D_8010DB48.u = ((n % 10) << 3) - 0x50;
            D_8010DB48.v = 0x10;
        }
        if (i == 0) {
            D_8010DB48.x = D_8010DAF8.x + 0x30;
        } else {
            D_8010DB48.x = D_8010DAF8.x - (s16)(i * 8 - 0x2C);
        }
        GsSortFastSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
        n /= 10;
    }
    D_8010DB48.u = 0xD8;
    D_8010DB48.v = 0x40;
    D_8010DB48.x = D_8010DAF8.x + 0x38;
    if (gLabRoom == 4) {
        if ((gNurseryBoostCursor == 1 && gDlgText != gNurseryMakeAgainText) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        } else {
            D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x40;
        }
        D_8010DB48.y = -0x28;
    } else {
        D_8010DB48.r = D_8010DB48.g = D_8010DB48.b = 0x80;
        D_8010DB48.y = -0x48;
    }
    GsSortSprite(&D_8010DB48, &gOt3[gActiveBuffer], 0);
    for (i = 1; i < 6; i++) {
        n = gBreedPhraseStats[gBreedPhrase][i] + gBreedSpeciesStats[gBreedSpecies & 7][i];
        if (gLabRoom == 4) {
            if ((gNurseryBoostCursor == i + 1 && gDlgText != gNurseryMakeAgainText) ||
                gNurseryBoosts[0] == i + 1 || gNurseryBoosts[1] == i + 1) {
                Breed_DrawNumber(n, D_8010DAF8.x + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                              (s16)(i % 3) * 0x18 - 0x28, 0x80);
                if (i == 5) {
                    Breed_DrawSpecialCount(-0x20, 8, -0x2E, 8, 0x80);
                }
            } else {
                Breed_DrawNumber(n, D_8010DAF8.x + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                              (s16)(i % 3) * 0x18 - 0x28, 0x40);
                if (i == 5) {
                    Breed_DrawSpecialCount(-0x20, 8, -0x2E, 8, 0x40);
                }
            }
        } else {
            Breed_DrawNumber(n, D_8010DAF8.x + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                          (s16)(i % 3) * 0x18 - 0x48, 0x80);
            if (i == 5) {
                Breed_DrawSpecialCount(D_8010DAF8.x + 0x70, -0x18, D_8010DAF8.x + 0x62, -0x18, 0x80);
            }
        }
    }
    if (gLabRoom == 4) {
        D_8010DAF8.y = -0x38;
    } else {
        D_8010DAF8.y = -0x58;
    }
    GsSortSprite(&D_8010DAF8, &gOt3[gActiveBuffer], 0);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
}
