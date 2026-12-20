#include "common.h"

/* JP (JP disc) has another layout of D_80084350: 0xD80 bytes for each
   element, 0x72 for each entry (the entry count is a guess). JP also
   draws other text: 6 glyphs 16 pixels wide, 5 glyphs from the first
   table, and one glyph from the second, with no length table. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4[6];
    u8 unk10[0x62];
} D_80084350_entry_t;

typedef struct {
    u8 unk0[0x310];
    D_80084350_entry_t unk310[23];
    u8 unkD4E[0x32];
} D_80084350_t;

extern D_80084350_t D_80084350[];
extern s16 D_800A7B6C[][8];
extern s16 D_800A6214[][2];
#else
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4[10];
    u8 unk18[0x6A];
} D_80084350_entry_t;

typedef struct {
    u8 unk0[0x320];
    D_80084350_entry_t unk320[25];
    u8 unkFD2[0x2E];
} D_80084350_t;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_800A81C4_t;

extern D_80084350_t D_80084350[];
extern D_800A81C4_t D_800A81C4[];
extern s16 D_800A7B6C[][12];
extern s16 D_800A6214[][7];
#endif

void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#ifdef VERSION_JP
/* US 0x800A58EC (JOB/TM.X) */
void func_800A58EC(s32 arg0, s32 arg1) {
    s32 i;
    s32 n;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 6; i++) {
        Text_DrawGlyph(D_80084350[arg0].unk310[arg1].unk4[i], i * 16 + 0x20 + arg0 * 160, 0x60, 3);
    }
    n = D_80084350[arg0].unk310[arg1].unk1;
    if (n >= 10) {
        n -= 10;
    }
    n *= 3;
    for (i = 0; i < 5; i++) {
        Text_DrawGlyph(D_800A7B6C[n][i], 0x10 + i * 16 + arg0 * 160, 0x70, 3);
    }
    Text_DrawGlyph(0x5A7, arg0 * 160 + 0x60, 0x70, 3);
    n = D_80084350[arg0].unk310[arg1].unk2;
    Text_DrawGlyph(D_800A6214[n][0], arg0 * 160 + 0x70, 0x70, 3);
    Text_DrawGlyph(0x4AB, arg0 * 160 + 0x80, 0x70, 3);
}
#else
/* US 0x800A58EC (JOB/TM.X) */
void func_800A58EC(s32 arg0, s32 arg1) {
    s32 i;
    s32 n;
    s32 v;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(D_80084350[arg0].unk320[arg1].unk4[i], i * 8 + 0x28 + arg0 * 160, 0x60, 3);
    }
    n = D_80084350[arg0].unk320[arg1].unk1;
    if (n >= 10) {
        n -= 10;
    }
    n *= 3;
    for (i = 0; i < D_800A81C4[n].unk2; i++) {
        Text_DrawGlyph(D_800A7B6C[n][i], D_800A81C4[n].unk0 + 0x10 + i * 8 + arg0 * 160, 0x70, 3);
    }
    Text_DrawGlyph(0x5A7, D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + arg0 * 160, 0x70, 3);
    v = D_80084350[arg0].unk320[arg1].unk2;
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(D_800A6214[v][i], D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + (s16)(i * 8 + 8) + arg0 * 160, 0x70, 3);
    }
}
#endif
