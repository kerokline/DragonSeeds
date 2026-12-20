#include "common.h"

/* JP (JP disc) draws other text: rows of 15 glyphs 12 pixels wide, and
   labels with glyphs 16 pixels wide and other positions and glyph codes.
   JP tests pad bit 0x40 where US tests 0x10. */
#ifdef VERSION_JP
#define ROW_LEN 15
#define ROW_GLYPH_W 12
#define LABEL_X 0x28
#define LABEL_GLYPH_W 16
#define MARK_GLYPH 0x22
#define MARK_X 0x68
#define PAD_BUTTON 0x40
#else
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#define LABEL_X 0x38
#define LABEL_GLYPH_W 8
#define MARK_GLYPH 0x5B7
#define MARK_X 0x60
#define PAD_BUTTON 0x10
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A77C_t;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0[4];
    s32 unk10;
    s32 unk14[7];
    s32 unk30;
} D_800A8B98_t;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A77C_t D_8008A77C;
extern s32 D_800A8AE0;
extern Pair D_800A8B40;
extern D_8008D770_t D_8008D770[];
extern s32 D_800A8B38;
extern Pair D_800A8B10;
extern D_800A8B98_t D_800A8B98;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 D_8008A93C;
extern s32 D_8009385C;
extern s8 D_800884C0;
extern s32 D_8008A780;
extern s32 D_8008A950;
extern s32 D_8005ACA8;
extern u8 D_80092248[];
extern u8 D_800922B4[];
extern s16 D_800972FC;
extern D_8008A7B0_t D_8008A7B0[];
extern D_8008A7B0_t D_8008A7D8[];
extern s16 D_800A8428[];
extern s16 D_800A8308[][ROW_LEN];
extern s16 D_800A8398[][ROW_LEN];

void func_800A6118(s32 arg0);
s32 func_8009E1E8(s32 arg0, s32 arg1);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A4B60(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009DB38 (JOB/TM.X) */
void func_8009DB38(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (D_8008A77C.unk2 != 0) {
        func_800A6118(0);
        func_800A6118(1);
        D_800A8AE0 = 0;
        D_800A8B40.unk0 = 0;
        D_800A8B40.unk4 = 0;
        D_8008D770[0].unk1C = 8;
        D_8008D770[1].unk1C = 8;
        D_800A8B38 = 0;
        D_800A8B10.unk4 = 0;
        D_8008A77C.unk2 = 0;
    }
    switch (D_800A8B10.unk4) {
    case 0:
        D_800A8B10.unk4++;
    case 1:
        func_8009E1E8(1, 0);
        func_8009E1E8(1, 1);
        if (D_800A8B98.unk10 != 0 && D_800A8B98.unk30 != 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 2:
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
        goto common;
    case 4:
        D_800A8B10.unk4++;
    case 5:
        res[0] = func_8009E1E8(0, 0);
        res[1] = func_8009E1E8(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            D_800A8B10.unk4++;
        } else {
            if (D_800A8B40.unk0 != 0 && (gPadPressed & PAD_BUTTON)) {
                if ((D_800A8B40.unk0 & 1) || ((D_800A8B40.unk0 & 2) && (D_800A8B40.unk4 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8B10.unk4 = 8;
                }
            }
            if (D_800A8B40.unk4 != 0 && (D_8008A93C & PAD_BUTTON)) {
                if ((D_800A8B40.unk4 & 1) || ((D_800A8B40.unk4 & 2) && (D_800A8B40.unk0 & 4))) {
                    Snd_PlaySe(4);
                    D_800A8B10.unk4 = 8;
                }
            }
        }
        break;
    case 6:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 7:
        func_8009E1E8(1, 0);
        func_8009E1E8(1, 1);
        if (D_8008A756 == 0) {
            D_800A8B10.unk4 = 100;
        }
        break;
    case 8:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        D_800A8B10.unk4++;
    case 3:
    case 9:
    common:
        func_8009E1E8(1, 0);
        func_8009E1E8(1, 1);
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 10:
        D_8009385C = 1;
        D_800884C0 = 1;
        D_8008A780 = 0x10002;
        D_8008A950 = 0;
        break;
    default:
        *(s32 *)&D_8008A77C = 0x10002;
        break;
    }
#ifdef VERSION_JP
    D_800A8B38++;
#else
    if (D_8005ACA8 == 0) {
        D_800A8B38++;
    }
#endif
    if (D_800A8B38 >= 14) {
        D_800A8B38 = 0;
    }
    func_800A4B60(1, 0x20, 0x28, 0);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, 0x50, 0x18, 0x50, 0x30, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800A8428[j], (s16)(i * 0xA0 + LABEL_X) + j * LABEL_GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(i + MARK_GLYPH, i * 0xA0 + MARK_X, 0x50, 3);
    }
    if (D_800A8AE0 == 0) {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(D_800A8308[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(D_800A8398[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x18, 3);
            }
        }
    }
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
