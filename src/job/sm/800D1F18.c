#include "sm.h"

/*
 * This function uses float and double arithmetic. Under -msoft-float the
 * compiler calls the libgcc helpers. The region map gives their US exe
 * addresses.
 */

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A760(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

void func_800BF980(void);
u8 Menu_DrawChoices(s32 sel, s32 row, s32 count);
void Breed_DrawStats(void);
void func_800D5E0C(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5, s16 arg6);
void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

/* The save block. The fields from 0xBC2 are the dragon record in slot 17
 * (0x320 + 17 * 0x82): the record offset is the field offset less 0xBC2.
 * On JP the record is in slot 17 at 0x310 + 17 * 0x72 = 0xAA2, and its name
 * field is 0x10 bytes. The offsets in the comments are the US ones. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xAA2];
#else
    /* 0x000 */ u8 unk0[0xBC2];
#endif
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3;
    /* 0xBC4 */ u8 unkBC4;
    /* 0xBC5 */ u8 unkBC5;
#ifdef VERSION_JP
    /* 0xBC6 */ u8 unkBC6[0x10];
#else
    /* 0xBC6 */ u8 unkBC6[0x20];
#endif
    /* 0xBE6 */ s16 unkBE6[2];
    /* 0xBEA */ u8 unkBEA[2];
    /* 0xBEC */ u8 unkBEC[2];
    /* 0xBEE */ s16 unkBEE[5];
    /* 0xBF8 */ s16 unkBF8;
    /* 0xBFA */ s16 unkBFA;
    /* 0xBFC */ s16 unkBFC;
    /* 0xBFE */ s16 unkBFE;
    /* 0xC00 */ s16 unkC00;
    /* 0xC02 */ s16 unkC02;
    /* 0xC04 */ s16 unkC04;
    /* 0xC06 */ s16 unkC06;
    /* 0xC08 */ s16 unkC08;
    /* 0xC0A */ s16 unkC0A;
    /* 0xC0C */ s16 unkC0C;
    /* 0xC0E */ s16 unkC0E;
    /* 0xC10 */ s16 unkC10;
    /* 0xC12 */ s16 unkC12;
    /* 0xC14 */ s16 unkC14;
    /* 0xC16 */ s16 unkC16;
    /* 0xC18 */ s16 unkC18;
    /* 0xC1A */ s16 unkC1A;
    /* 0xC1C */ s16 unkC1C;
    /* 0xC1E */ s16 unkC1E;
    /* 0xC20 */ u8 unkC20;
    /* 0xC21 */ s8 unkC21;
    /* 0xC22 */ u8 unkC22;
    /* 0xC23 */ u8 unkC23[5];
    /* 0xC28 */ u8 unkC28;
    /* 0xC29 */ u8 unkC29;
    /* 0xC2A */ u8 unkC2A;
    /* 0xC2B */ u8 unkC2B[2];
    /* 0xC2D */ u8 unkC2D[0x17];
    /* 0xC44 */ u16 unkC44;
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

/* The TYPE labels: four glyphs each for Fire, Aqua and Storm. On JP each
 * label is one glyph. */
typedef struct {
#ifdef VERSION_JP
    s16 v[3];
#else
    s16 v[3][4];
#endif
} TypeNames;

extern u8 D_8005188C;
extern Unk84350 D_80084350;
/* D_80084F14 and D_80084F94 are D_80084350.unkBC4 and .unkC44. Some
 * accesses use these symbols of their own. */
extern u8 D_80084F14;
extern u16 D_80084F94;
extern s16 D_8008A750[];
extern u8 D_8008A7D8[][20];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 D_80092170[];
/* D_80092270 is D_80092170[7].unk4. */
extern s16 D_80092270;
extern s16 D_800972FC;
extern const u8 D_8009E134[];
extern const u8 gBreedPhraseStats[][9];
extern const s8 gBreedSpeciesStats[][9];
extern const u8 D_8009ED48[][5];
extern u8 D_8009FAB8[];
extern const TypeNames D_8009FBA8;
extern const u8 D_8009FBC0[][5];
extern const s8 D_8009FBE8[][5];
extern u8 D_80100BD0;
extern u8 D_80100BD1;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern u8 D_80100BDE;
extern s32 gBreedSpecies;
extern u8 gBreedNameSum;
extern s16 gBreedPhrase;
extern u8 gBreedNameCategory;
extern u8 gDlgLineDone;
extern u8 D_801067A8[];
#ifdef VERSION_JP
extern s16 (*D_80107134[])[13];
#else
extern s16 (*D_80107134[])[19];
#endif
extern u8 D_80107150[];
extern u8 D_801072CC[];
extern u8 D_80107364[];
extern u8 D_80107DA4[];
extern u8 D_80107EB0[];
extern s32 D_8010D140;
extern s32 D_8010D144;
extern s16 gNameEntryText[];
extern s16 D_8010D412;
extern s16 D_8010D414;
extern u8 D_8010D416;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern u8 gNurseryBoosts[2];
extern s32 gNurseryStep;
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010DB48;
extern void *gDlgText;

/* US 0x800D1F18 */
#ifdef VERSION_JP
/* JP has a one-glyph TYPE label, six-glyph names, one page of help text
 * and no CLOSE button here. OK and BACK also open the help and leave. */
void Nursery_MakeDragon(void) {
    TypeNames t = D_8009FBA8;
    /* Nine values are written, but the array has eight. v[8] is in the
     * stack slot where this function saves $s0. */
    float v[8];
    s16 i;
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && D_8008A750[3] == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            /* REFACTOR(count): ok is 0 here. Retail passes the register of ok, not $zero. */
            func_80014A68(0x10000, 0x30, 0x60000000, ok);
        }
        func_8001A760(5);
        D_8005188C = 0;
        if ((D_80084F94 >> 12) & 1) {
            gDlgText = D_80107DA4;
        } else {
            gDlgText = D_801067A8;
        }
        gDlgLineDone = 0;
        D_8010D414 = 0;
        D_8010D412 = 1;
        D_80100BD4 = 0;
        D_80084350.unkBC2 = 1;
        for (i = 0; i < 2; i++) {
            D_80084350.unkBE6[i] = 0;
            D_80084350.unkBEA[i] = 0;
            D_80084350.unkBEC[i] = i * 2 + 3;
        }
        D_80084350.unkBC5 = 0;
        for (i = 0; i < 5; i++) {
            D_80084350.unkBEE[i] = 0;
        }
        D_80100BD0 = 0;
    }
    if (D_80100BD0 < 16 && D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        D_80100BD0++;
    }
    if (D_80092170[7].unk4 > 0) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 && D_80092170[6].unk14 == 0x80) {
        if (D_8010D140 != 0 && D_8010D414 == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(D_80100BD8, 0, 2);
        } else if (((D_8010D140 != 0 || D_8010D144 != 0) && D_8010D414 == 0) ||
                   (D_8010D144 != 0 && D_8010D414 == 3)) {
            Dlg_DrawNextIcon();
        }
    }
    func_800D6FCC(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
    D_8010DB48.unk8 = 8;
    D_8010DB48.unkA = 0x10;
    D_8010DB48.unk14 = 0xFF;
    D_8010DB48.unk15 = D_8010DB48.unk16 = 0x30;
    for (i = 0; gNurseryBoosts[i] != 0; i++) {
        if (i >= 2) {
            break;
        }
        D_8010DB48.unk4 = D_8009E134[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.unk6 = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        func_80035610(&D_8010DB48, D_8008A7D8[D_800972FC], 0);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    /* In cases 4 and 5 retail has the glyphs of t.v[1] and t.v[2] (0x457
     * and 0x492) as numbers. A local const array could give that, but its
     * rodata would not be at D_8009FBA8: two other tables are between it
     * and the jump tables. */
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        Text_DrawGlyph(t.v[gBreedNameSum / 2], 0x8A, 0x1C, 0x31);
        D_80084F14 = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2], 0x8A, 0x1C, 0x31);
        D_80084F14 = gBreedNameSum / 3 * 2;
        break;
    case 3:
        Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1], 0x8A, 0x1C, 0x31);
        D_80084F14 = gBreedNameSum / 3 + 1;
        break;
    case 4:
        Text_DrawGlyph(0x457, 0x8A, 0x1C, 0x31);
        D_80084F14 = 1;
        break;
    case 5:
        Text_DrawGlyph(0x492, 0x8A, 0x1C, 0x31);
        D_80084F14 = 2;
        break;
    case 6:
        Text_DrawGlyph(t.v[gBreedNameSum / 3], 0x8A, 0x1C, 0x31);
        D_80084F14 = gBreedNameSum / 3;
        break;
    }
    Text_DrawGlyph(0x4AB, 0x98, 0x1C, 0x31);
    /* REFACTOR(count): len is used again as the inner glyph counter. */
    len = 0;
    for (i = 0; i < 6; i++) {
        Text_DrawGlyph(gNameEntryText[i], i * 16 + 0xBA, 0x1C, 0x31);
        if (gNameEntryText[i] != 0) {
            len = i + 1;
        }
    }
    D_8010DAE0.unk0 = 0x40000000;
    D_8010DAE0.unk4 = -0x1A;
    D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = 0x28;
    D_8010DAE0.unkA = 0x18;
    func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    D_8010DAE0.unk4 = 0x16;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = len * 16 + 8;
    D_8010DAE0.unkA = 0x18;
    func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    func_800D5E0C();
    if (D_8010D414 == 1 && gDlgText == D_8009FAB8) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 12; len++) {
                Text_DrawGlyph(D_80107134[D_80100BDE][i][len], len * 12 + 8, i * 16 + 0xB0, 0);
            }
        }
    }
    if (D_8008A750[3] != 0) {
        return;
    }
    if (D_8008A750[0] != 0) {
        gLabRoom = 0x80000001;
        gReceptionStep = 0x80000002;
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (ok != 0 && D_8010D414 == 2) {
                if (D_80100BD8 == 0) {
                    if (((D_80084F94 >> 12) & 1) == 0) {
                        gDlgText = D_80107364;
                    } else {
                        gDlgText = D_80107EB0;
                    }
                    gDlgLineDone = 0;
                    D_8010D414 = 3;
                    D_8010D412 = 1;
                    for (i = 0; i < 9; i++) {
                        v[i] = gBreedPhraseStats[gBreedPhrase][i] +
                               gBreedSpeciesStats[gBreedSpecies & 7][i];
                        if (i == 0) {
                            v[0] = v[0] / 10;
                        }
                        if (i == gNurseryBoosts[0] - 1 || i == gNurseryBoosts[1] - 1) {
                            v[i] = v[i] * 1.2;
                        } else {
                            v[i] = v[i] * 1.1;
                        }
                    }
                    D_80084350.unkC21 = v[3];
                    switch (gBreedPhrase) {
                    case 0x20:
                    case 0x23:
                    case 0x24:
                    case 0x25:
                    case 0x2A:
                    case 0x2B:
                        D_80084350.unkC29 = 1;
                        D_80084350.unkC2A = 0;
                        break;
                    default:
                        D_80084350.unkC29 = 0;
                        D_80084350.unkC2A = 0;
                        break;
                    }
                    D_80084350.unkBF8 = v[0];
                    D_80084350.unkBFC = v[1];
                    D_80084350.unkC04 = v[2];
                    D_80084350.unkC00 = v[4];
                    D_80084350.unkC08 = v[5];
                    for (i = 0; i < 6; i++) {
                        v[i] = v[i] - (s16)v[i];
                    }
                    D_80084350.unkBFA = v[0] * 100;
                    D_80084350.unkBFE = v[1] * 100;
                    D_80084350.unkC06 = v[2] * 100;
                    D_80084350.unkC02 = v[4] * 100;
                    D_80084350.unkC0A = v[5] * 100;
                    D_80084350.unkC22 = v[6];
                    for (i = 0; i < 2; i++) {
                        D_80084350.unkC2B[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = D_8009ED48[gBreedPhrase][i];
                        if (D_8009FBC0[gBreedSpecies & 7][i] != 0) {
                            v[i] = D_8009FBC0[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        /* REFACTOR(volatile): with a plain read, the JP
                         * compiler keeps the %hi of gBreedNameCategory from
                         * the test in a saved register. Retail loads it again
                         * in each pass. */
                        for (i = 0; i < 5; i++) {
                            v[i] = D_8009FBE8[*(volatile u8 *)&gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + D_8009FBE8[gBreedNameCategory][i];
                        }
                    }
                    D_80084350.unkC0C = v[0] / 100;
                    D_80084350.unkC10 = v[1] / 100;
                    D_80084350.unkC18 = v[2] / 100;
                    D_80084350.unkC14 = v[3] / 100;
                    D_80084350.unkC1C = v[4] / 100;
                    for (i = 0; i < 6; i++) {
                        if (v[i] >= 100) {
                            v[i] = v[i] - 100;
                        }
                    }
                    D_80084350.unkC0E = v[0];
                    D_80084350.unkC12 = v[1];
                    D_80084350.unkC1A = v[2];
                    D_80084350.unkC16 = v[3];
                    D_80084350.unkC1E = v[4];
                    if (gNurseryBoosts[0] % 3 == 0) {
                        D_80084350.unkC28 = gNurseryBoosts[0] / 3 - 1;
                    } else if (gNurseryBoosts[1] % 3 == 0) {
                        D_80084350.unkC28 = gNurseryBoosts[1] / 3 - 1;
                    } else {
                        D_80084350.unkC28 = 2;
                    }
                } else {
                    gDlgText = D_80107150;
                    gDlgLineDone = 0;
                    D_8010D414 = 0;
                    D_8010D412 = 1;
                    gNurseryBoosts[1] = 0;
                    D_80100BDE = 1;
                    gNurseryBoosts[0] = 0;
                    D_80100BD8 = 0;
                    D_80100BD4 = 0;
                }
                Snd_PlaySe(1);
                D_80100BD8 = 0;
                func_800BF980();
            } else if (D_8010D414 == 3) {
                D_80084350.unkC44 |= 0x1000;
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            } else if (D_80092270 == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = D_80100BDE;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (D_80100BDE != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = D_80100BDE;
                        Snd_PlaySe(1);
                        gDlgText = D_801072CC;
                        gDlgLineDone = 0;
                        D_8010D414 = 2;
                        D_8010D412 = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_80092270 == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 3) {
                D_80084350.unkC44 |= 0x1000;
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            } else if (ok != 0 && D_8010D414 == 2) {
                Snd_PlaySe(4);
                gDlgText = D_80107150;
                gDlgLineDone = 0;
                D_8010D412 = 1;
                D_8010D414 = 0;
                gNurseryBoosts[1] = 0;
                D_80100BDE = 1;
                gNurseryBoosts[0] = 0;
                D_80100BD8 = 0;
                D_80100BD4 = 0;
            } else if (D_8010D414 == 1 && D_80100BDE == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && D_8010D140 != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        } else if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 1) {
                D_80100BDE = 3;
            } else if (D_80100BDE == 4) {
                D_80100BDE = 6;
            } else {
                D_80100BDE--;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && D_8010D140 != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        } else if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 3) {
                D_80100BDE = 1;
            } else if (D_80100BDE == 6) {
                D_80100BDE = 4;
            } else {
                D_80100BDE++;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE < 4) {
                D_80100BDE += 3;
            } else {
                D_80100BDE -= 3;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
        }
    }
}
#else
void Nursery_MakeDragon(void) {
    TypeNames t = D_8009FBA8;
    /* Nine values are written, but the array has eight. v[8] is in the
     * stack slot where this function saves $s0. */
    float v[8];
    s16 i;
    /* The length of the name, and later the glyph counter of the help
     * text. One variable for both gives the retail registers. */
    s16 len;
    s32 ok = 0;

    if (gNurseryStep < 0 && D_8008A750[3] == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            /* REFACTOR(count): ok is 0 here. Retail passes the register of ok, not $zero. */
            func_80014A68(0x10000, 0x30, 0x60000000, ok);
        }
        func_8001A760(5);
        D_8005188C = 0;
        if ((D_80084F94 >> 12) & 1) {
            gDlgText = D_80107DA4;
        } else {
            gDlgText = D_801067A8;
        }
        gDlgLineDone = 0;
        D_8010D414 = 0;
        D_8010D412 = 1;
        D_80100BD4 = 0;
        D_80084350.unkBC2 = 1;
        for (i = 0; i < 2; i++) {
            D_80084350.unkBE6[i] = 0;
            D_80084350.unkBEA[i] = 0;
            D_80084350.unkBEC[i] = i * 2 + 3;
        }
        D_80084350.unkBC5 = 0;
        for (i = 0; i < 5; i++) {
            D_80084350.unkBEE[i] = 0;
        }
        D_80100BD0 = 0;
        D_8010D416 = 0;
    }
    if (D_80100BD0 < 16 && D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        D_80100BD0++;
    }
    if (D_80092170[7].unk4 > 0) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 && D_80092170[6].unk14 == 0x80) {
        if (D_8010D140 != 0 && D_8010D414 == 2 && gNurseryBoosts[1] != 0) {
            ok = Menu_DrawChoices(D_80100BD8, 0, 2);
        } else if (((D_8010D140 != 0 || D_8010D144 != 0) && D_8010D414 == 0) ||
                   (D_8010D416 == 0 && D_8010D414 == 1) ||
                   (D_8010D144 != 0 &&
                    ((D_8010D414 == 2 && gNurseryBoosts[1] != 0) || D_8010D414 == 3))) {
            Dlg_DrawNextIcon();
        }
    }
    func_800D6FCC(&D_8010DB48, 0, 0x1C, 0xD8, 0x50, 0x380, 0x1E4);
    D_8010DB48.unk8 = 8;
    D_8010DB48.unkA = 0x10;
    D_8010DB48.unk14 = 0xFF;
    D_8010DB48.unk15 = D_8010DB48.unk16 = 0x30;
    /* When both boosts are set, the test reads gNurseryBoosts[2], the byte
     * after the array, before the bound test stops the loop. */
    for (i = 0; gNurseryBoosts[i] != 0; i++) {
        if (i >= 2) {
            break;
        }
        D_8010DB48.unk4 = D_8009E134[gNurseryBoosts[i] - 1] - 0x90;
        D_8010DB48.unk6 = ((gNurseryBoosts[i] - 1) % 3) * 24 - 0x30;
        func_80035610(&D_8010DB48, D_8008A7D8[D_800972FC], 0);
    }
    Breed_DrawStats();
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (gBreedSpecies & 7) {
    case 0:
    case 1:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = gBreedNameSum / 2;
        break;
    case 2:
    case 7:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 * 2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = gBreedNameSum / 3 * 2;
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3 + 1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = gBreedNameSum / 3 + 1;
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[1][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = 1;
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[2][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = 2;
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(t.v[gBreedNameSum / 3][i], i * 8 + 0x8A, 0x1C, 0x31);
        }
        D_80084F14 = gBreedNameSum / 3;
        break;
    }
    /* REFACTOR(count): len is used again as the inner glyph counter. */
    len = 0;
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(gNameEntryText[i], i * 8 + 0xBA, 0x1C, 0x31);
        if (gNameEntryText[i] != 0) {
            len = i + 1;
        }
    }
    D_8010DAE0.unk0 = 0x40000000;
    D_8010DAE0.unk4 = -0x1A;
    D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = 0x28;
    D_8010DAE0.unkA = 0x18;
    func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    D_8010DAE0.unk4 = 0x16;
    D_8010DAE0.unk6 = -0x60;
    D_8010DAE0.unk8 = len * 8 + 8;
    D_8010DAE0.unkA = 0x18;
    func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    func_800D5E0C();
    if (D_8010D414 == 1 && gDlgText == D_8009FAB8) {
        Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (len = 0; len < 18; len++) {
                Text_DrawGlyph(D_80107134[D_80100BDE][D_8010D416 * 3 + i][len], len * 8 + 8,
                               i * 16 + 0xB0, 0);
            }
        }
    }
    if (D_8008A750[3] != 0) {
        return;
    }
    if (D_8008A750[0] != 0) {
        gLabRoom = 0x80000001;
        gReceptionStep = 0x80000002;
        return;
    }
    if (gPadPressed & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (ok != 0 && D_8010D414 == 2) {
                if (D_80100BD8 == 0) {
                    if (((D_80084F94 >> 12) & 1) == 0) {
                        gDlgText = D_80107364;
                    } else {
                        gDlgText = D_80107EB0;
                    }
                    gDlgLineDone = 0;
                    D_8010D414 = 3;
                    D_8010D412 = 1;
                    for (i = 0; i < 9; i++) {
                        v[i] = gBreedPhraseStats[gBreedPhrase][i] +
                               gBreedSpeciesStats[gBreedSpecies & 7][i];
                        if (i == 0) {
                            v[0] = v[0] / 10;
                        }
                        if (i == gNurseryBoosts[0] - 1 || i == gNurseryBoosts[1] - 1) {
                            v[i] = v[i] * 1.2;
                        } else {
                            v[i] = v[i] * 1.1;
                        }
                    }
                    D_80084350.unkC21 = v[3];
                    switch (gBreedPhrase) {
                    case 0x20:
                    case 0x23:
                    case 0x24:
                    case 0x25:
                    case 0x2A:
                    case 0x2B:
                        D_80084350.unkC29 = 1;
                        D_80084350.unkC2A = 0;
                        break;
                    default:
                        D_80084350.unkC29 = 0;
                        D_80084350.unkC2A = 0;
                        break;
                    }
                    D_80084350.unkBF8 = v[0];
                    D_80084350.unkBFC = v[1];
                    D_80084350.unkC04 = v[2];
                    D_80084350.unkC00 = v[4];
                    D_80084350.unkC08 = v[5];
                    for (i = 0; i < 6; i++) {
                        v[i] = v[i] - (s16)v[i];
                    }
                    D_80084350.unkBFA = v[0] * 100;
                    D_80084350.unkBFE = v[1] * 100;
                    D_80084350.unkC06 = v[2] * 100;
                    D_80084350.unkC02 = v[4] * 100;
                    D_80084350.unkC0A = v[5] * 100;
                    D_80084350.unkC22 = v[6];
                    for (i = 0; i < 2; i++) {
                        D_80084350.unkC2B[i] = v[i + 7];
                    }
                    for (i = 0; i < 5; i++) {
                        v[i] = D_8009ED48[gBreedPhrase][i];
                        if (D_8009FBC0[gBreedSpecies & 7][i] != 0) {
                            v[i] = D_8009FBC0[gBreedSpecies & 7][i];
                        }
                    }
                    if (gBreedNameCategory == 1) {
                        for (i = 0; i < 5; i++) {
                            v[i] = D_8009FBE8[gBreedNameCategory][i];
                        }
                    } else {
                        for (i = 0; i < 5; i++) {
                            v[i] = v[i] + D_8009FBE8[gBreedNameCategory][i];
                        }
                    }
                    D_80084350.unkC0C = v[0] / 100;
                    D_80084350.unkC10 = v[1] / 100;
                    D_80084350.unkC18 = v[2] / 100;
                    D_80084350.unkC14 = v[3] / 100;
                    D_80084350.unkC1C = v[4] / 100;
                    for (i = 0; i < 6; i++) {
                        if (v[i] >= 100) {
                            v[i] = v[i] - 100;
                        }
                    }
                    D_80084350.unkC0E = v[0];
                    D_80084350.unkC12 = v[1];
                    D_80084350.unkC1A = v[2];
                    D_80084350.unkC16 = v[3];
                    D_80084350.unkC1E = v[4];
                    if (gNurseryBoosts[0] % 3 == 0) {
                        D_80084350.unkC28 = gNurseryBoosts[0] / 3 - 1;
                    } else if (gNurseryBoosts[1] % 3 == 0) {
                        D_80084350.unkC28 = gNurseryBoosts[1] / 3 - 1;
                    } else {
                        D_80084350.unkC28 = 2;
                    }
                } else {
                    gDlgText = D_80107150;
                    gDlgLineDone = 0;
                    D_8010D414 = 0;
                    D_8010D412 = 1;
                    gNurseryBoosts[1] = 0;
                    D_80100BDE = 1;
                    gNurseryBoosts[0] = 0;
                    D_80100BD4 = 0;
                    D_80100BD8 = 0;
                    D_8010D416 = 0;
                }
                Snd_PlaySe(1);
                D_80100BD8 = 0;
                func_800BF980();
            } else if (D_8010D414 != 3 && (D_80092270 != 0 || D_8010D414 != 0) &&
                       D_8010D414 == 1) {
                if (gNurseryBoosts[0] == 0) {
                    gNurseryBoosts[0] = D_80100BDE;
                    Snd_PlaySe(1);
                } else if (gNurseryBoosts[1] == 0) {
                    if (D_80100BDE != gNurseryBoosts[0]) {
                        gNurseryBoosts[1] = D_80100BDE;
                        Snd_PlaySe(1);
                        gDlgText = D_801072CC;
                        gDlgLineDone = 0;
                        D_8010D414 = 2;
                        D_8010D412 = 1;
                    } else {
                        Snd_PlaySe(4);
                        gNurseryBoosts[0] = 0;
                    }
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && (D_80092270 != 0 || D_8010D414 != 0) &&
            D_8010D414 != 3) {
            if (ok != 0 && D_8010D414 == 2) {
                Snd_PlaySe(4);
                gDlgText = D_80107150;
                gDlgLineDone = 0;
                D_8010D412 = 1;
                D_8010D414 = 0;
                gNurseryBoosts[1] = 0;
                D_80100BDE = 1;
                gNurseryBoosts[0] = 0;
                D_80100BD8 = 0;
                D_80100BD4 = 0;
                D_8010D416 = 0;
            } else if (D_8010D414 == 1 && D_80100BDE == gNurseryBoosts[0]) {
                Snd_PlaySe(4);
                gNurseryBoosts[0] = 0;
            }
        }
    } else if (gPadPressed & SM_PAD_CLOSE) {
        if (D_8010D140 != 0) {
            if (D_80092270 == 0 && D_8010D414 == 0) {
                Snd_PlaySe(3);
                gDlgText = D_8009FAB8;
                gDlgLineDone = 0;
                D_8010D414 = 1;
                D_8010D412 = 0;
                D_80100BDE = 1;
            } else if (D_8010D414 == 1 && D_8010D416 == 0) {
                Snd_PlaySe(3);
                D_8010D416 = 1;
            } else if (D_8010D414 == 3) {
                D_80084350.unkC44 |= 0x1000;
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (ok != 0 && D_8010D140 != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        } else if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 1) {
                D_80100BDE = 3;
            } else if (D_80100BDE == 4) {
                D_80100BDE = 6;
            } else {
                D_80100BDE--;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    } else if (gPadRepeat & 0x4000) {
        if (ok != 0 && D_8010D140 != 0 && D_8010D414 == 2) {
            Snd_PlaySe(0);
            D_80100BD8 ^= 1;
        } else if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE == 3) {
                D_80100BDE = 1;
            } else if (D_80100BDE == 6) {
                D_80100BDE = 4;
            } else {
                D_80100BDE++;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    } else if (gPadRepeat & 0xA000) {
        if (D_8010D140 != 0 && D_8010D414 == 0) {
            Snd_PlaySe(3);
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_80100BDE = 1;
        } else if (D_8010D414 == 1) {
            Snd_PlaySe(0);
            if (D_80100BDE < 4) {
                D_80100BDE += 3;
            } else {
                D_80100BDE -= 3;
            }
            gDlgText = D_8009FAB8;
            gDlgLineDone = 0;
            D_8010D414 = 1;
            D_8010D412 = 0;
            D_8010D416 = 0;
        }
    }
}
#endif
