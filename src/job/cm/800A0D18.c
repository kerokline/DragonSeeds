#include "common.h"

/* JP (JP disc) draws 7 glyphs, 16 pixels wide, with other codes, and it does
   not test the pause. The pad mask is the one of 8009DF18.c. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define GLYPH_W 16
#define DIGIT_GLYPH 0x22
#define HEAD_LEN 7
#define HEAD_X 0x10
#else
#define PAD_OK 0x40
#define GLYPH_W 8
#define DIGIT_GLYPH 0x5B7
#define HEAD_LEN 15
#define HEAD_X 8
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A76C_t;

typedef struct {
    u8 unk0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17[0xD];
} Sprite;

typedef struct {
    u8 unk0[20];
} Ot;

extern D_8008A76C_t D_8008A76C;
extern s32 D_800A8518;
extern Pair D_800A8480;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 D_8009385C;
extern s8 D_800884C0;
extern s32 gMode;
extern s32 gDmModeState;
extern s32 D_800A8430;
extern s16 D_800A815C[][8];
extern Sprite D_80092170[];
extern s16 D_800972FC;
extern Ot D_8008A7B0[];
extern Ot D_8008A7D8[];
extern s32 gPadPaused;
extern s32 D_800A8458;
extern s16 D_800A80B0[];

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A09E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(Sprite *arg0, Ot *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A0D18 (JOB/CM.X) */
void func_800A0D18(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 y;
    s32 yy;

    if (D_8008A76C.unk2 != 0) {
        D_800A8518 = 0;
        D_800A8480.unk0 = 0;
        D_8008A76C.unk2 = 0;
    }
    switch (D_800A8480.unk0) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8480.unk0++;
        goto common;
    case 2:
        D_800A8480.unk0++;
    case 3:
        if ((gPadPressed & 0x5000) || (gPad2Pressed & 0x5000)) {
            Snd_PlaySe(0);
            D_800A8518 = (D_800A8518 + 1) & 1;
        } else if ((gPadPressed & PAD_OK) || (gPad2Pressed & PAD_OK)) {
            Snd_PlaySe(1);
            D_800A8480.unk0++;
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        if (D_800A8518 != 0) {
            func_8001A840(1, 0, 0x10E, 0x1E);
        }
        D_800A8480.unk0++;
    case 1:
    case 5:
    common:
        if (D_8008A756 == 0) {
            D_800A8480.unk0++;
        }
        break;
    default:
        if (D_800A8518 == 0) {
            *(s32 *)&D_8008A76C = 0x10001;
        } else {
            D_8009385C = 1;
            D_800884C0 = 1;
            gMode = 0x10002;
            gDmModeState = 0;
        }
        break;
    }
    switch (D_800A8430) {
    case 0:
        k = 7;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k][0], D_800A815C[k][1], D_800A815C[k][2],
                      D_800A815C[k][3], D_800A815C[k][4], D_800A815C[k][5], 0x3B0, 0x1E1);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k + 1][0] + 0xA0, D_800A815C[k + 1][1],
                      D_800A815C[k + 1][2], D_800A815C[k + 1][3], D_800A815C[k + 1][4],
                      D_800A815C[k + 1][5], 0x3B0, 0x1E2);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    case 1:
        k = 7;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k + 1][0], D_800A815C[k + 1][1],
                      D_800A815C[k + 1][2], D_800A815C[k + 1][3], D_800A815C[k + 1][4],
                      D_800A815C[k + 1][5], 0x3B0, 0x1E2);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k][0] + 0xA0, D_800A815C[k][1], D_800A815C[k][2],
                      D_800A815C[k][3], D_800A815C[k][4], D_800A815C[k][5], 0x3B0, 0x1E1);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    default:
        k = 9;
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[k][0], D_800A815C[k][1], D_800A815C[k][2],
                      D_800A815C[k][3], D_800A815C[k][4], D_800A815C[k][5], 0x3B0, 0x1E3);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        break;
    }
#ifndef VERSION_JP
    if (gPadPaused == 0)
#endif
    {
        D_800A8458++;
    }
    if (D_800A8458 >= 14) {
        D_800A8458 = 0;
    }
    for (i = 0; i < 2; i++) {
        if (i == D_800A8518) {
            func_800A09E0(1, D_800A815C[i + 4][0], D_800A815C[i + 4][1], D_800A815C[i + 4][6]);
        } else {
            func_800A09E0(0, D_800A815C[i + 4][0], D_800A815C[i + 4][1], D_800A815C[i + 4][6]);
        }
        func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[i + 4][0], D_800A815C[i + 4][1],
                      D_800A815C[i + 4][2], D_800A815C[i + 4][3], D_800A815C[i + 4][4],
                      D_800A815C[i + 4][5], 0x3B0, 0x1E0);
        if (i == D_800A8518) {
            D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0xA0;
        } else {
            D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x30;
        }
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x280, 0, 0, D_800A815C[i + 4][0], D_800A815C[i + 4][1],
                      D_800A815C[i + 4][2], D_800A815C[i + 4][3], D_800A815C[i + 4][4],
                      D_800A815C[i + 4][5], 0x3B0, 0x1E0);
        D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x40;
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    }
    y = 0x60;
    for (j = 0; j < 2; j++) {
        x = j * 0xA0 + 0x10;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        yy = 0x50;
        Text_DrawGlyph(j + DIGIT_GLYPH, x, yy, 3);
        yy = y - 0x10;
        for (i = 0; i < HEAD_LEN; i++) {
            Text_DrawGlyph(D_800A80B0[i], x + (s16)(i * GLYPH_W + HEAD_X), yy, 3);
        }
    }
    func_800A09E0(1, 0x20, 0x10, 1);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0, 0x3A0, 0x1E0);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_80092170[9], &D_8008A7D8[D_800972FC], 1);
}
