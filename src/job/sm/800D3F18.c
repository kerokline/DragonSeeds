#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void Breed_DrawNumber(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Breed_DrawSpecialCount(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6);

extern u8 gOt3[][20];
extern s16 D_800972FC;
extern const u8 gBreedPhraseStats[][9];
extern const s8 gBreedSpeciesStats[][9];
extern u8 D_80100BDE;
extern s32 gBreedSpecies;
extern s16 gBreedPhrase;
extern u8 D_801067A8[];
extern u8 D_80107150[];
extern u8 D_80107DA4[];
extern u8 gNurseryBoosts[2];
extern s32 gLabRoom;
extern void *gDlgText;
extern Unk24 D_8010DAF8;
/* D_8010DAFC and D_8010DAFE are D_8010DAF8.unk4 and .unk6, and D_8010DB4E
 * is D_8010DB48.unk6. Some accesses use these symbols of their own. */
extern s16 D_8010DAFC;
extern s16 D_8010DAFE;
extern Unk24 D_8010DB48;
extern s16 D_8010DB4E;

/* US 0x800D3F18 */
void Breed_DrawStats(void) {
#ifdef VERSION_JP
    u8 u[6] = {0x00, 0x40, 0x60, 0x20, 0x80, 0xB0};
#else
    u8 u[6] = {0x00, 0xF0, 0x50, 0x20, 0x80, 0xB0};
#endif
    s16 i;
    s16 n;

    func_800D6FCC(&D_8010DB48, 0x40000000, 0x1B, 0, 0x60, 0x380, 0x1E9);
    D_8010DB48.unkA = 0x10;
    for (i = 0; i < 6; i++) {
        D_8010DB48.unkE = u[i];
#ifdef VERSION_JP
        D_8010DB48.unk8 = (i / 4) * 16 + 0x20;
#else
        if (i < 2) {
            D_8010DB48.unk8 = 0x20 - i * 16;
        } else {
            D_8010DB48.unk8 = 0x30;
        }
#endif
        D_8010DB48.unk4 = D_8010DAF8.unk4 + (s16)((s16)(i / 3) * 0x38 + 8);
        if (gLabRoom == 4) {
            if ((D_80100BDE == i + 1 || gNurseryBoosts[0] == i + 1 || gNurseryBoosts[1] == i + 1) &&
                gDlgText != D_801067A8 && gDlgText != D_80107150 &&
                gDlgText != D_80107DA4) {
                D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
            } else {
                D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x40;
            }
            D_8010DB48.unk6 = (s16)(i % 3) * 0x18 - 0x30;
        } else {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
            D_8010DB48.unk6 = (s16)(i % 3) * 0x18 - 0x50;
        }
        GsSortSprite(&D_8010DB48, gOt3[D_800972FC], 0);
    }
    D_8010DB48.unkE = 0xE0;
    D_8010DB48.unk8 = 0x10;
    if (gLabRoom == 4) {
        if ((D_80100BDE == 1 && gDlgText != D_80107150) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        } else {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x40;
        }
        D_8010DB4E = -0x20;
    } else {
        D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        D_8010DB48.unk6 = -0x40;
    }
    D_8010DB48.unk18 = 0;
    D_8010DB48.unk1A = 0;
    D_8010DB48.unk4 = D_8010DAFC + 0x26;
    GsSortSprite(&D_8010DB48, gOt3[D_800972FC], 0);
    func_800D6FCC(&D_8010DB48, 0x40000000, 0x1C, 0, 0x70, 0x380, 0x1E4);
    D_8010DB48.unk8 = 8;
    D_8010DB48.unkA = 0x10;
    n = gBreedPhraseStats[gBreedPhrase][0] + gBreedSpeciesStats[gBreedSpecies & 7][0];
    if (gLabRoom == 4) {
        if ((D_80100BDE == 1 && gDlgText != D_80107150) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        } else {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x40;
        }
        D_8010DB4E = -0x28;
    } else {
        D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        D_8010DB48.unk6 = -0x48;
    }
    for (i = 0; i < 2; i++) {
        if (n % 10 < 5) {
            D_8010DB48.unkE = ((n % 10) << 3) - 0x28;
            D_8010DB48.unkF = 0;
        } else {
            D_8010DB48.unkE = ((n % 10) << 3) - 0x50;
            D_8010DB48.unkF = 0x10;
        }
        if (i == 0) {
            D_8010DB48.unk4 = D_8010DAF8.unk4 + 0x30;
        } else {
            D_8010DB48.unk4 = D_8010DAF8.unk4 - (s16)(i * 8 - 0x2C);
        }
        GsSortFastSprite(&D_8010DB48, gOt3[D_800972FC], 0);
        n /= 10;
    }
    D_8010DB48.unkE = 0xD8;
    D_8010DB48.unkF = 0x40;
    D_8010DB48.unk4 = D_8010DAFC + 0x38;
    if (gLabRoom == 4) {
        if ((D_80100BDE == 1 && gDlgText != D_80107150) || gNurseryBoosts[0] == 1 ||
            gNurseryBoosts[1] == 1) {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        } else {
            D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x40;
        }
        D_8010DB4E = -0x28;
    } else {
        D_8010DB48.unk14 = D_8010DB48.unk15 = D_8010DB48.unk16 = 0x80;
        D_8010DB48.unk6 = -0x48;
    }
    GsSortSprite(&D_8010DB48, gOt3[D_800972FC], 0);
    for (i = 1; i < 6; i++) {
        n = gBreedPhraseStats[gBreedPhrase][i] + gBreedSpeciesStats[gBreedSpecies & 7][i];
        if (gLabRoom == 4) {
            if ((D_80100BDE == i + 1 && gDlgText != D_80107150) ||
                gNurseryBoosts[0] == i + 1 || gNurseryBoosts[1] == i + 1) {
                Breed_DrawNumber(n, D_8010DAF8.unk4 + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                              (s16)(i % 3) * 0x18 - 0x28, 0x80);
                if (i == 5) {
                    Breed_DrawSpecialCount(-0x20, 8, -0x2E, 8, 0x80);
                }
            } else {
                Breed_DrawNumber(n, D_8010DAF8.unk4 + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                              (s16)(i % 3) * 0x18 - 0x28, 0x40);
                if (i == 5) {
                    Breed_DrawSpecialCount(-0x20, 8, -0x2E, 8, 0x40);
                }
            }
        } else {
            Breed_DrawNumber(n, D_8010DAF8.unk4 + ((s16)(i / 3) + 1) * 0x38 - (s16)(i / 5) * 0x14,
                          (s16)(i % 3) * 0x18 - 0x48, 0x80);
            if (i == 5) {
                Breed_DrawSpecialCount(D_8010DAF8.unk4 + 0x70, -0x18, D_8010DAF8.unk4 + 0x62, -0x18, 0x80);
            }
        }
    }
    if (gLabRoom == 4) {
        D_8010DAFE = -0x38;
    } else {
        D_8010DAFE = -0x58;
    }
    GsSortSprite(&D_8010DAF8, gOt3[D_800972FC], 0);
}
