#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);

u8 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void func_800D5E0C(void);
void Dlg_DrawNextIcon(void);
void func_800D70C4(s32 arg0);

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

extern s32 gPadPaused;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern u8 D_8008A7D8[][20];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern s16 gBreedWordsFirst[][12];
extern s16 gBreedWordLink[];
extern s16 gBreedWordsSecond[][10];
extern u8 D_80100BD1;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern u8 gBreedPhraseCursor;
extern s32 gBreedSpecies;
extern s16 gBreedPhrase;
extern s16 D_80100BE8;
extern u8 gDlgLineDone;
extern u8 D_80103484[];
extern u8 D_80103600[];
extern u16 D_8010ADF4[];
extern u16 D_8010ADFC[];
extern s16 D_8010AE08[];
extern s32 gDlgTextDone;
extern s32 D_8010D144;
extern s32 gBreedStep;
extern UnkDAE0 D_8010DAE0;
extern void *gDlgText;
extern Unk24 D_8010DB20;
extern s32 D_8010DB44;

/* US 0x800CD6C4 */
void Breed_PhraseSelect(void) {
    s16 i = 0;
    s32 ok = 0;
    s16 x;
    s16 k;
    u8 t;

    if (gBreedStep < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        gDlgText = D_80103484;
        gDlgLineDone = 0;
        gBreedPhraseCursor = 0;
        D_80100BE8 = 0;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (gDlgLineDone != 0 && gDlgTextDone != 0) {
        if (D_8010DB44 & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 40 - 0x38;
                D_8010DB20.unk4 = gBreedPhraseCursor * 60 - 0x70;
                if (!((D_80100BE8 >> 9) & 1)) {
                    func_80035610(&D_8010DB20, D_8008A7D8[D_800972FC], 1);
                }
            }
        }
        if (D_80100BD1 != 0 && !((D_80100BE8 >> 9) & 1)) {
            func_800D70C4(3);
        }
    }
    x = 0;
    k = (gBreedPhrase >> 8) & 0xF;
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; gBreedWordsFirst[k][i] != 0; i++) {
        Text_DrawGlyph(gBreedWordsFirst[k][i], x + 8, 0x50, 0);
        x += 8;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        Text_DrawGlyph(gBreedWordLink[i], i * 8 + 0x6C, 0x50, 0);
    }
    x = 0;
    k = gBreedPhrase & 0xF;
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; gBreedWordsSecond[k][i] != 0; i++) {
        Text_DrawGlyph(gBreedWordsSecond[k][i], x + 0x88, 0x50, 0);
        x += 8;
    }
    D_8010DAE0.unk0 = 0x40000000;
    for (i = 0; i < 3; i++) {
        if (gBreedPhraseCursor == i) {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = D_80100BE8;
        } else {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
        }
        switch (i) {
        case 0:
            D_8010DAE0.unk4 = -0x98;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x58;
            D_8010DAE0.unkA = 0x10;
            break;
        case 1:
            D_8010DAE0.unk4 = -0x34;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x10;
            D_8010DAE0.unkA = 0x10;
            break;
        case 2:
            D_8010DAE0.unk4 = -0x18;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x48;
            D_8010DAE0.unkA = 0x10;
            break;
        }
        func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    }
    if (gDlgLineDone != 0 && gDlgTextDone != 0 && !((D_80100BE8 >> 9) & 1)) {
        if (gPadPaused == 0) {
            if (!((D_80100BE8 >> 8) & 1)) {
                D_80100BE8 += 0x10;
                if ((D_80100BE8 & 0xFF) == 0xF0) {
                    D_80100BE8 += 0x100;
                }
            } else {
                D_80100BE8 -= 0x10;
                if (!(D_80100BE8 & 0xFF)) {
                    D_80100BE8 &= 0xE00;
                }
            }
        }
    } else {
        D_80100BE8 &= 0xF00;
    }
    func_800D5E0C();
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80 && gDlgTextDone != 0 &&
        ((D_80100BE8 >> 9) & 1)) {
        ok = Menu_DrawChoices(D_80100BD8, 0, 2);
    }
    if (gDlgText == D_80103484 && D_8010D144 != 0) {
        Dlg_DrawNextIcon();
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                Snd_PlaySe(1);
                gDlgText = D_80103600;
                gDlgLineDone = 0;
                D_80100BE8 |= 0x200;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(1);
                if (D_80100BD8 == 0) {
                    D_80100BE8 |= 0x400;
                } else {
                    gBreedStep = 0x80000003;
                }
            }
            if ((D_80100BE8 >> 10) & 1) {
                /* Retail keeps this loop, but nothing reads its result. */
                t = gBreedSpecies & 7;
                while (t >= 2) {
                    t -= 2;
                }
                gBreedStep = 0x80000004;
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                Snd_PlaySe(4);
                gBreedPhrase = 0;
                gBreedStep = 0x80000002;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(4);
                gBreedStep = 0x80000003;
            }
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if ((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) {
                    if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase -= D_8010ADF4[gBreedPhraseCursor];
                    }
                } else if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= D_8010ADFC[gBreedPhraseCursor];
                    gBreedPhrase |= D_8010ADFC[gBreedPhraseCursor + 3];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                D_80100BD8 ^= 1;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if (((gBreedPhrase >> (8 - gBreedPhraseCursor * 4)) & 0xF) !=
                    D_8010AE08[gBreedPhraseCursor]) {
                    if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                        Snd_PlaySe(0);
                        gBreedPhrase += D_8010ADF4[gBreedPhraseCursor];
                    }
                } else if (!((D_80100BE8 >> (11 - gBreedPhraseCursor)) & 1)) {
                    Snd_PlaySe(0);
                    gBreedPhrase &= D_8010ADFC[gBreedPhraseCursor];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                Snd_PlaySe(0);
                D_80100BD8 ^= 1;
            }
        }
    } else if (gPadRepeat & 0x8000) {
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            if (gBreedPhraseCursor != 0) {
                gBreedPhraseCursor = 0;
            } else {
                gBreedPhraseCursor = 2;
            }
        }
    } else if (gPadRepeat & 0x2000) {
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            Snd_PlaySe(0);
            if (gBreedPhraseCursor < 2) {
                gBreedPhraseCursor = 2;
            } else if (gBreedPhraseCursor == 2) {
                gBreedPhraseCursor = 0;
            }
        }
    }
}
