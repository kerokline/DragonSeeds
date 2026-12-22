#include "sm.h"

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Dlg_DrawNextIcon(void);
void Mem_Clear(void *arg0, s32 arg1);
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count);
s32 Rng_Range(s32 arg0);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawGlyphOt2(s16 arg0, s16 arg1, s16 arg2);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Dragon_DrawSummary(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawStatusPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_DrawGearPanel(s32 arg0, s32 arg1, s32 arg2);
void Dragon_CalcDamageEvasion(s32 arg0, s32 arg1);
void Biobank_DrawRemake(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1[2];
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ s16 unk4[6]; /* JP names are shorter: the fields after this
                                are 0x10 lower, and the record is 0x72 */
    /* 0x10 */ u8 unk18[0x4F];
#else
    /* 0x04 */ s16 unk4[10];
    /* 0x18 */ u8 unk18[0x57];
#endif
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
} Rec;

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ Rec unk320[18];
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ Rec unk320[18];
#endif
} Save;

typedef struct {
    /* 0x00 */ s32 unk0[6];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
} DlgState;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
} Cell;

extern s32 gBiobankStep;
extern s16 D_8008A756;
extern Save gSave;
extern u8 D_80084670[];
extern void *gDlgText;
extern u8 gDlgLineDone;
extern s32 gDlgTextDone;
extern DlgState gDlgTextState;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextHasMore;
extern u8 D_8009225C;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern u8 gOt3[][20];
extern Unk24 gSprites[];
extern Cell D_8010DAB8;
extern u8 gShopMenuOpen;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern s8 D_80100BE5;
extern u8 gBiobankCursor;
extern u8 gBiobankAction;
extern u8 gRemakePhase;
extern u8 gRemakeFrames;
extern u8 gRemakeResult;
extern u8 D_8010D3D9;
extern u8 D_8010D3DA;
extern u8 D_8010D3DB;
extern u8 gBiobankLastCell;
extern u8 D_8010A618[];
extern u8 D_8010A794[];
extern u8 D_8010A8A0[];
extern u8 D_8010A9AC[];
extern u8 D_8010AA44[];
extern u8 D_8010AADC[];
extern void *D_8010AD18[];
extern u8 D_8010AD20[];
#ifdef VERSION_JP
extern s16 D_8010ADB8[3][13];
#else
extern s16 D_8010ADB8[3][10];
#endif
extern u8 gDlgEmptyLine[];

/* The grid has other places, name lengths and glyphs on JP. The status
 * button is triangle (0x10) on JP and circle (0x20) on US. */
#ifdef VERSION_JP
#define BC_CELL_X0 (-0x90)
#define BC_CELL_X1 (-0x38)
#define BC_NUM_GLYPH 0x2B
#define BC_NUM_X 0xE
#define BC_NAME_X 0x1E
#define BC_NAME_LEN 6
#define BC_GLYPH_W 12
#define BC_HELP_LEN 8
#define BC_HELP_V(col) ((col) * 0x10 - 0x50)
#define BC_HELP_Y 0x38
#define BC_PAD_STATUS 0x10
#else
#define BC_CELL_X0 (-0x98)
#define BC_CELL_X1 (-0x3C)
#define BC_NUM_GLYPH 0x5C0
#define BC_NUM_X 8
#define BC_NAME_X 0x14
#define BC_NAME_LEN 10
#define BC_GLYPH_W 8
#define BC_HELP_LEN 10
#define BC_HELP_V(col) (-0x30 - (col) * 0x10)
#define BC_HELP_Y 0x3A
#define BC_PAD_STATUS 0x20
#endif

/* US 0x800CFCA4 */
void Biobank_Cells(void) {
    u8 buf[sizeof(Rec)];
    Unk24 sp;
    s16 col;
    s16 row;
    s16 j;
    s32 k;

    if (gBiobankStep < 0) {
        if (D_8008A756 != 0) {
            goto idle;
        }
        gBiobankStep &= 0x7FFFFFFF;
        gDlgText = D_8010A618;
        gDlgLineDone = 0;
        D_8010D3D9 = 0;
        gBiobankCursor = 0;
        gBiobankAction = 0;
        gRemakePhase = 0;
        gRemakeFrames = 0;
        gRemakeResult = 0;
        gChoiceFrames = 0;
#ifndef VERSION_JP
        D_8010D3DB = 0;
        D_8010D3DA = 0;
#endif
    }
    if (D_8008A756 != 0) {
        goto idle;
    }
    if (gDlgText == D_8010A618 && D_8010D3D9 != 0 && gDlgLineDone == 1) {
#ifdef VERSION_JP
        if (gDlgTextState.unk0[4] > 0 || gDlgTextState.unk18 != 0) {
            func_800D6FCC(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            sp.unk8 = 0x10;
            sp.unkA = 0x10;
            sp.unk4 = -0x98;
            sp.unk6 = 0x48;
            func_80035610(&sp, gOt2[D_800972FC], 1);
        }
        if (gDlgTextState.unk0[4] >= 2 || gDlgTextState.unk18 != 0) {
            sp.unkF = 0xC0;
            sp.unk6 = 0x58;
            func_80035610(&sp, gOt2[D_800972FC], 1);
        }
#else
        if (D_8010D3DA == 0 && gDlgTextHasMore == 0) {
            D_8010D3DB++;
        } else {
            D_8010D3DB = 0;
        }
        if (D_8010D3DB >= 0x39 || (D_8010D3DA == 0 && gDlgTextHasMore != 0)) {
            func_800D6FCC(&sp, 0, 0x1C, 0xF0, 0xD0, 0x380, 0x1E4);
            sp.unk8 = 0x10;
            sp.unkA = 0x10;
            sp.unk4 = -0x48;
            sp.unk6 = 0x4A;
            func_80035610(&sp, gOt2[D_800972FC], 1);
        } else if (D_8010D3DA == 2 || gDlgTextDone != 0) {
            func_800D6FCC(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
            sp.unk8 = 0x10;
            sp.unkA = 0x10;
            sp.unk4 = -0x98;
            sp.unk6 = 0x3A;
            func_80035610(&sp, gOt2[D_800972FC], 1);
        }
#endif
    }
    if (D_8010D3D9 == 0) {
        D_8010D3D9 = 1;
    }
    if (gDlgLineDone != 2) {
        if (D_8009225C == 0x80) {
            for (col = 0; col < 2; col++) {
                for (row = 0; row < 8; row++) {
                    D_8010DAB8.unk8 = col * 0x60 + BC_CELL_X0;
                    D_8010DAB8.unkA = row * 0x12 - 0x60;
                    D_8010DAB8.unk10 = col * 0x60 + BC_CELL_X1;
                    D_8010DAB8.unk12 = row * 0x12 - 0x60;
                    D_8010DAB8.unk18 = col * 0x60 + BC_CELL_X0;
                    D_8010DAB8.unk1A = row * 0x12 - 0x50;
                    D_8010DAB8.unk20 = col * 0x60 + BC_CELL_X1;
                    D_8010DAB8.unk22 = row * 0x12 - 0x50;
                    Text_DrawGlyphOt2(row + col * 8 + BC_NUM_GLYPH, col * 0x60 + BC_NUM_X, row * 0x12 + 0x18);
                    if (gSave.unk320[col * 8 + row + 1].unk0 != 0) {
                        for (j = 0; j < BC_NAME_LEN; j++) {
                            if (gSave.unk320[col * 8 + row + 1].unk4[j] != 0) {
                                Text_DrawGlyphOt2(gSave.unk320[col * 8 + row + 1].unk4[j],
                                                  col * 0x60 + BC_NAME_X + j * BC_GLYPH_W,
                                                  row * 0x12 + 0x18);
                            }
                        }
                    }
                    if (col * 8 + row == gBiobankCursor) {
                        D_8010DAB8.unk4 = 0;
                        D_8010DAB8.unk5 = 0xF0;
                        D_8010DAB8.unk6 = 0xF0;
                        D_8010DAB8.unkC = 0;
                        D_8010DAB8.unkD = 0xF0;
                        D_8010DAB8.unkE = 0xF0;
                        D_8010DAB8.unk14 = 0;
                        D_8010DAB8.unk15 = 0xF0;
                        D_8010DAB8.unk16 = 0xF0;
                        D_8010DAB8.unk1C = 0;
                        D_8010DAB8.unk1D = 0xF0;
                        D_8010DAB8.unk1E = 0xF0;
                    } else {
                        D_8010DAB8.unk4 = 0;
                        D_8010DAB8.unk5 = 0xA0;
                        D_8010DAB8.unk6 = 0xA0;
                        D_8010DAB8.unkC = 0;
                        D_8010DAB8.unkD = 0xA0;
                        D_8010DAB8.unkE = 0xA0;
                        D_8010DAB8.unk14 = 0;
                        D_8010DAB8.unk15 = 0;
                        D_8010DAB8.unk16 = 0;
                        D_8010DAB8.unk1C = 0;
                        D_8010DAB8.unk1D = 0;
                        D_8010DAB8.unk1E = 0;
                    }
                    func_80035440(&D_8010DAB8, gOt3[D_800972FC], 1);
                }
            }
            if (gDlgText == gDlgEmptyLine && gRemakePhase == 0) {
                Text_SetGlyphStyle(0, 0xFF, 0xFF, 0xFF, 0, 0, 0x1000, 0x1000, 0);
                for (col = 0; col < 3; col++) {
                    for (row = 0; row < BC_HELP_LEN; row++) {
                        Text_DrawGlyph(D_8010ADB8[col][row], row * BC_GLYPH_W + 0x2C, col * 0x10 + 0xB0, 0);
                    }
                }
                func_800D6FCC(&sp, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
                sp.unk8 = 0x10;
                sp.unkA = 0x10;
                sp.unk4 = -0x80;
                for (col = 0; col < 3; col++) {
                    sp.unkF = BC_HELP_V(col);
                    sp.unk6 = col * 0x10 + BC_HELP_Y;
                    func_80035610(&sp, gOt2[D_800972FC], 1);
                }
                gChoiceFrames = 0;
            }
        }
    }
    if (gDlgLineDone == 2) {
        Dragon_DrawSummary(gBiobankCursor + 1, 0, 0xB8);
        Dragon_DrawStatusPanel(gBiobankCursor + 1, -4, 0x10);
        Dragon_DrawGearPanel(gBiobankCursor + 1, 0xA4, 0x10);
    }
    if (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0) {
        if (gDlgText != gDlgEmptyLine) {
            if (gBiobankAction == 4) {
                if (gDlgText != D_8010AADC) {
                    if (gRemakePhase == 0 || gRemakePhase == 3) {
                        Dlg_DrawNextIcon();
                    }
                }
            }
        }
#ifndef VERSION_JP
        if (gDlgTextHasMore != 0) {
            if (gDlgLineDone != 2) {
                Dlg_DrawNextIcon();
            }
        }
#endif
    }
    if (gBiobankAction == 0) {
        if (gPadPressed & SM_PAD_OK) {
#ifndef VERSION_JP
            if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
                D_8010D3DA++;
            } else {
#endif
                if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 2) {
                    if (gSave.unk320[0].unk0 == 0) {
                        if (gSave.unk320[gBiobankCursor + 1].unk0 == 0) {
                            if (gBiobankLastCell == gBiobankCursor + 1) {
                                Snd_PlaySe(1);
                                gDlgText = D_8010AADC;
                                gBiobankAction = 4;
                            } else {
                                Snd_PlaySe(4);
                                gDlgText = D_8010AA44;
                            }
                        } else {
                            Snd_PlaySe(1);
                            gDlgText = D_8010A9AC;
                            gBiobankAction = 1;
                        }
                    } else {
                        switch (gSave.unk320[0].unk3) {
                        case 0:
                            Snd_PlaySe(4);
                            gDlgText = D_8010AD20;
                            break;
                        case 1:
                            Snd_PlaySe(1);
                            if (gSave.unk320[gBiobankCursor + 1].unk0 == 0) {
                                gDlgText = D_8010A8A0;
                                gBiobankAction = 2;
                            } else {
                                gDlgText = D_8010A794;
                                gBiobankAction = 3;
                            }
                            break;
                        }
                    }
                    gDlgLineDone = 0;
                    gChoiceCursor = 0;
                }
#ifndef VERSION_JP
            }
#endif
        } else if (gPadPressed & SM_PAD_BACK) {
#ifndef VERSION_JP
            if (gDlgTextHasMore != 0 && (gPadPressed & 0x80)) {
                D_8010D3DA++;
            } else
#endif
            if (gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 2) {
                Snd_PlaySe(4);
                gBiobankCursor = 0;
                gBiobankStep = 0x80000001;
            } else if (gDlgLineDone == 2) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        } else {
            if (gPadPressed & BC_PAD_STATUS) {
                if (gSave.unk320[gBiobankCursor + 1].unk0 != 0) {
                    if (gDlgLineDone == 2) {
                        gDlgText = gDlgEmptyLine;
                        gDlgLineDone = 0;
                        return;
                    }
                    Snd_PlaySe(1);
                    Dragon_CalcDamageEvasion(0, gBiobankCursor + 1);
                    gDlgLineDone = 2;
                    return;
                }
                Snd_PlaySe(4);
                return;
            }
#ifndef VERSION_JP
            if (gPadPressed & 0x80) {
                if (gDlgTextHasMore != 0) {
                    D_8010D3DA++;
                }
            } else
#endif
            if (gPadRepeat & 0x1000) {
                if (gDlgLineDone != 2) {
                    u32 v;
                    Snd_PlaySe(0);
                    v = gBiobankCursor;
                    if (v == 0 || v == 8) {
                        gBiobankCursor = v + 7;
                    } else {
                        gBiobankCursor = v - 1;
                    }
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if (gPadRepeat & 0x4000) {
                if (gDlgLineDone != 2) {
                    u32 v;
                    Snd_PlaySe(0);
                    v = gBiobankCursor;
                    if (v == 7 || v == 0xF) {
                        gBiobankCursor = v - 7;
                    } else {
                        gBiobankCursor = v + 1;
                    }
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if ((gPadRepeat & 0xA000) && gDlgLineDone != 2) {
                Snd_PlaySe(0);
                if (gBiobankCursor >= 8) {
                    gBiobankCursor = gBiobankCursor - 8;
                } else {
                    gBiobankCursor = gBiobankCursor + 8;
                }
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        }
    } else if (gBiobankAction != 4) {
        if (gDlgTextDone != 0) {
            s32 ok = Menu_DrawChoices(gChoiceCursor, 0, 2) & 0xFF;
            if (gPadPressed & SM_PAD_OK) {
                if (ok != 0) {
                    if (gChoiceCursor == 0) {
                        switch (gBiobankAction) {
                        case 1:
#ifndef VERSION_JP
                            if (gSave.unk320[gBiobankCursor + 1].unk0 == gBiobankAction) {
                                gBiobankLastCell = gBiobankCursor + 1;
                            } else {
                                gBiobankLastCell = 0;
                            }
#endif
                            gSave.unk320[0] = gSave.unk320[gBiobankCursor + 1];
                            gSave.unk320[gBiobankCursor + 1].unk0 = 0;
                            gSave.unk320[gBiobankCursor + 1].unk6F = 0x64;
                            gSave.unk320[gBiobankCursor + 1].unk75 = 0x4E;
#ifdef VERSION_JP
                            gBiobankLastCell = gBiobankCursor + 1;
#endif
                            break;
                        case 2:
                            gSave.unk320[gBiobankCursor + 1] = gSave.unk320[0];
                            Mem_Clear(D_80084670, sizeof(Rec));
                            ((Save *)(D_80084670 - sizeof(gSave.unk0)))->unk320[0].unk6F = 0x64;
                            ((Save *)(D_80084670 - sizeof(gSave.unk0)))->unk320[0].unk75 = 0x4E;
                            gBiobankLastCell = 0;
                            break;
                        case 3:
                            *(Rec *)buf = gSave.unk320[0];
                            gSave.unk320[0] = gSave.unk320[gBiobankCursor + 1];
                            gSave.unk320[gBiobankCursor + 1] = *(Rec *)buf;
                            gBiobankLastCell = 0;
                            break;
                        }
                    }
                    Snd_PlaySe(1);
                    gBiobankAction = 0;
                    gDlgText = gDlgEmptyLine;
                    gDlgLineDone = 0;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                if (ok != 0) {
                    Snd_PlaySe(4);
                    gDlgText = gDlgEmptyLine;
                    gBiobankAction = 0;
                    gDlgLineDone = 0;
                }
            } else if ((gPadRepeat & 0x5000) && ok != 0) {
                Snd_PlaySe(0);
                if (gChoiceCursor == 0) {
                    gChoiceCursor = 1;
                } else {
                    gChoiceCursor = 0;
                }
            }
        }
    } else if (gDlgTextDone != 0) {
        if (gRemakePhase == 1) {
            Biobank_DrawRemake();
            gRemakeFrames++;
            if (gRemakeFrames >= 0x41) {
                gRemakePhase = 2;
                gRemakeResult = Rng_Range(2);
                switch (gRemakeResult) {
                case 0:
                    Fade_Start(0x10001, 0x20, 0x50000000, 0);
                    gSave.unk320[gBiobankLastCell].unk0 = 1;
                    break;
                case 1:
                    Fade_Start(0x10001, 0x20, 0x60000000, 0);
                    break;
                }
            }
        } else if (gRemakePhase == 2) {
            s16 v;
            switch (gRemakeResult) {
            case 0:
                Fade_Start(0x10000, 0x20, 0x50000000, 0);
                break;
            case 1:
                Fade_Start(0x10000, 0x20, 0x60000000, 0);
                break;
            }
            v = Shop_SlideDistance(0, 0x10);
            gSprites[9].unk4 = v;
            gSprites[8].unk4 = v;
            gSprites[7].unk4 = v;
            gSprites[6].unk16 = 0x80;
            gSprites[6].unk15 = 0x80;
            gSprites[6].unk14 = 0x80;
            gDlgLineDone = 0;
            k = gRemakeResult;
            gRemakePhase = 3;
            gRemakeResult = 0;
            gDlgText = D_8010AD18[k];
        }
#ifdef VERSION_JP
        if (gPadPressed & SM_PAD_OK) {
            if (gRemakePhase == 0) {
                gRemakePhase = 1;
                D_80100BE5 = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            } else if (gDlgTextDone != 0 && gRemakePhase == 3 && D_8009225C == 0x80) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBiobankAction = 0;
                gRemakePhase = 0;
                gBiobankLastCell = 0;
            }
        } else if ((gPadPressed & SM_PAD_BACK) && gDlgTextDone != 0) {
            if (gRemakePhase == 0) {
                Snd_PlaySe(1);
                gBiobankCursor = 0;
                gBiobankStep = 0x80000001;
            } else if (gRemakePhase == 3 && D_8009225C == 0x80) {
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
                gBiobankAction = 0;
                gRemakePhase = 0;
                gBiobankLastCell = 0;
            }
        }
#else
        if (gPadPressed & SM_PAD_OK) {
            if (gRemakePhase == 0) {
                gRemakePhase = 1;
                D_80100BE5 = 0;
                gDlgText = gDlgEmptyLine;
                gDlgLineDone = 0;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            if (gDlgTextDone != 0) {
                if (gRemakePhase == 0) {
                    Snd_PlaySe(1);
                    gBiobankCursor = 0;
                    gBiobankStep = 0x80000001;
                }
            }
        } else if ((gPadPressed & 0x80) && gDlgTextDone != 0 && gRemakePhase == 3 &&
                   D_8009225C == 0x80) {
            Snd_PlaySe(3);
            gDlgText = gDlgEmptyLine;
            gDlgLineDone = 0;
            gBiobankAction = 0;
            gRemakePhase = 0;
            gBiobankLastCell = 0;
        }
#endif
    }
    return;
idle:
    if (gBiobankAction == 4 && gDlgTextDone != 0 && gRemakePhase == 2) {
        Biobank_DrawRemake();
    }
}
