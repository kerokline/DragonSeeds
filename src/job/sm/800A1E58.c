#include "common.h"

/* The JP record is 0x72 bytes: the name fields are shorter. The field
 * names are the US offsets, and on JP each field after unk4 is 0x10 lower. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ s16 unk4[8];
    /* 0x14 */ u8 unk18[0x6];
#else
    /* 0x04 */ s16 unk4[10];
    /* 0x18 */ u8 unk18[0x12];
#endif
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ s16 unk2C[5];
    /* 0x36 */ u8 unk36[8];
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ u8 unk48[0x17];
    /* 0x5F */ u8 unk5F;
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61[0x21];
} Rec;

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
#else
    /* 0x000 */ u8 unk0[0x320];
#endif
    /* 0x320 */ Rec unk320[1];
} Unk84350;

typedef struct {
    s16 x;
    s16 y;
} Pos;

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);

extern Unk84350 D_80084350;
extern s16 D_800E4E58[][4];
#ifdef VERSION_JP
extern s16 D_800E472C[][4];
extern s16 D_800E4DC8[][9];
extern Pos D_800E4858[];
extern s16 D_800DDBA8[][2];
/* JP-only: one glyph code for each row of the second list. */
extern s16 D_800E0350_jp[];
#else
extern s16 D_800E472C[][7];
extern s16 D_800E4DC8[][12];
extern Pos D_800E4858[];
extern s16 D_800DDBA8[][7];
#endif
extern u8 D_800931F8[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800A1E58 */
void func_800A1E58(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    Unk84350 *d;
    Unk84350 *r;

    if (D_80084350.unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
        /* JP glyphs are 16 pixels wide, and the rows are shorter. */
        Text_DrawGlyph(0x20E, arg1 + 0x48, arg2 + 0x18, 3);
        Text_DrawGlyph(0x304, arg1 + 0x88, arg2 + 0x18, 3);
        Text_DrawGlyph(0x2BB, arg1 + 0x48, arg2 + 0x28, 3);
        Text_DrawGlyph(0x199, arg1 + 0x88, arg2 + 0x28, 3);
        for (j = 0; j < 6; j++) {
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(D_800E472C[j][i], arg1 + 0x18 + i * 16, arg2 + 0x38 + j * 16, 3);
            }
        }
        for (j = 1; j < 6; j++) {
            Text_DrawGlyph(D_800E0350_jp[j], arg1 + 0x88, arg2 + 0x38 + j * 16, 3);
        }
        if (D_80084350.unk320[arg0].unk2B == 5) {
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[5][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
        } else if (D_80084350.unk320[arg0].unk2A == 0 && D_80084350.unk320[arg0].unk2B == 0) {
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[4][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
        } else {
            i = D_80084350.unk320[arg0].unk2A;
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[i][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
            if (D_80084350.unk320[arg0].unk2A == 0) {
                Text_DrawGlyph(D_80084350.unk320[arg0].unk2B + 0x21, arg1 + 0x80, arg2 + 8, 3);
            } else {
                Text_DrawGlyph(D_80084350.unk320[arg0].unk2B + 0x2B, arg1 + 0x58, arg2 + 8, 3);
            }
        }
        for (j = 1; j < 5; j++) {
            i = D_80084350.unk320[arg0].unk2C[j];
            if (i >= 10000) {
                i = 9999;
            }
            func_800BF5CC(i, arg1 + D_800E4858[j].x, arg2 + D_800E4858[j].y, 4);
        }
        i = D_80084350.unk320[arg0].unk2;
        Text_DrawGlyph(D_800DDBA8[i][0], arg1 + 0x78, arg2 + 0x38, 3);
        Text_DrawGlyph(0x4AB, arg1 + 0x88, arg2 + 0x38, 3);
#else
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                Text_DrawGlyph(D_800E4E58[i][j], arg1 + 0x10 + j * 8 + (i & 1) * 0x48,
                              arg2 + 0x18 + ((i >> 1) & 1) * 16, 3);
            }
        }
        for (j = 0; j < 6; j++) {
            for (i = 0; i < 7; i++) {
                Text_DrawGlyph(D_800E472C[j][i], arg1 + 0x18 + i * 8, arg2 + 0x38 + j * 16, 3);
            }
        }
        for (j = 1; j < 6; j++) {
            Text_DrawGlyph(0x54, arg1 + 0x88, arg2 + 0x38 + j * 16, 3);
        }
        if (D_80084350.unk320[arg0].unk2B == 5) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[5][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
        } else if (D_80084350.unk320[arg0].unk2A == 0 && D_80084350.unk320[arg0].unk2B == 0) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[4][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
        } else {
            i = D_80084350.unk320[arg0].unk2A;
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[i][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
            if (D_80084350.unk320[arg0].unk2A == 0) {
                Text_DrawGlyph(D_80084350.unk320[arg0].unk2B + 0x21, arg1 + 0x48, arg2 + 8, 3);
            } else {
                Text_DrawGlyph(D_80084350.unk320[arg0].unk2B + 0x2B, arg1 + 0x70, arg2 + 8, 3);
            }
        }
        for (j = 1; j < 5; j++) {
            i = D_80084350.unk320[arg0].unk2C[j];
            if (i >= 10000) {
                i = 9999;
            }
            func_800BF5CC(i, arg1 + D_800E4858[j].x, arg2 + D_800E4858[j].y, 4);
        }
        i = D_80084350.unk320[arg0].unk2;
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800DDBA8[i][j], arg1 + 0x78 + j * 8, arg2 + 0x38, 3);
        }
#endif
        d = &D_80084350;
        r = (Unk84350 *)((Rec *)d + arg0);
        i = r->unk320[0].unk46;
        if (i >= 1000) {
            i = 999;
        }
        func_800BF5CC(i, arg1 + 0x70, arg2 + 0x48, 3);
        i = r->unk320[0].unk60;
        if (i >= 100) {
            i = 99;
        }
        func_800BF5CC(i, arg1 + 0x78, arg2 + 0x58, 2);
        i = r->unk320[0].unk42;
        if (i >= 1000) {
            i = 999;
        }
        func_800BF5CC(i, arg1 + 0x70, arg2 + 0x68, 3);
        i = r->unk320[0].unk3E;
        if (i >= 1000) {
            i = 999;
        }
        func_800BF5CC(i, arg1 + 0x70, arg2 + 0x78, 3);
        if (r->unk320[0].unk0 != 2) {
            i = r->unk320[0].unk5F;
            if (i >= 100) {
                i = 99;
            }
            func_800BF5CC(i, arg1 + 0x78, arg2 + 0x88, 2);
        } else {
            Text_DrawGlyph(8, arg1 + 0x78, arg2 + 0x88, 3);
        }
        func_8001AF50(0, 0x60000000, arg1 - 0x9C, arg2 - 0x74, 0x98, 0x98, 0x96, 0x32, 0);
        func_80035360(D_800931F8, D_8005AC58[D_800972FC], 4);
    }
}
