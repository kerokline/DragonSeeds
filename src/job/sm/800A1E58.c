#include "common.h"
#include "exe.h"

typedef struct {
    s16 x;
    s16 y;
} Pos;

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

extern s16 D_800E4E58[][4];
#ifdef VERSION_JP
extern s16 D_800E472C[][4];
extern s16 D_800E4DC8[][9];
extern Pos D_800E4858[];
extern s16 gTypeNames[][2];
/* JP-only: one glyph code for each row of the second list. */
extern s16 D_800E0350_jp[];
#else
extern s16 D_800E472C[][7];
extern s16 D_800E4DC8[][12];
extern Pos D_800E4858[];
extern s16 gTypeNames[][7];
#endif

/* US 0x800A1E58 */
void Dragon_DrawStatusPanel(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    SaveData *d;
    SaveData *r;

    if (gSave[0].unk320[arg0].unk0 != 0) {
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
        if (gSave[0].unk320[arg0].unk2A[1] == 5) {
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[5][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
        } else if (gSave[0].unk320[arg0].unk2A[0] == 0 && gSave[0].unk320[arg0].unk2A[1] == 0) {
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[4][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
        } else {
            i = gSave[0].unk320[arg0].unk2A[0];
            for (j = 0; j < 9; j++) {
                Text_DrawGlyph(D_800E4DC8[i][j], arg1 + 8 + j * 16, arg2 + 8, 3);
            }
            if (gSave[0].unk320[arg0].unk2A[0] == 0) {
                Text_DrawGlyph(gSave[0].unk320[arg0].unk2A[1] + 0x21, arg1 + 0x80, arg2 + 8, 3);
            } else {
                Text_DrawGlyph(gSave[0].unk320[arg0].unk2A[1] + 0x2B, arg1 + 0x58, arg2 + 8, 3);
            }
        }
        for (j = 1; j < 5; j++) {
            i = gSave[0].unk320[arg0].unk2C[j];
            if (i >= 10000) {
                i = 9999;
            }
            Text_DrawNumber(i, arg1 + D_800E4858[j].x, arg2 + D_800E4858[j].y, 4);
        }
        i = gSave[0].unk320[arg0].unk2;
        Text_DrawGlyph(gTypeNames[i][0], arg1 + 0x78, arg2 + 0x38, 3);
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
        if (gSave[0].unk320[arg0].unk2A[1] == 5) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[5][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
        } else if (gSave[0].unk320[arg0].unk2A[0] == 0 && gSave[0].unk320[arg0].unk2A[1] == 0) {
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[4][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
        } else {
            i = gSave[0].unk320[arg0].unk2A[0];
            for (j = 0; j < 12; j++) {
                Text_DrawGlyph(D_800E4DC8[i][j], arg1 + 8 + j * 8, arg2 + 8, 3);
            }
            if (gSave[0].unk320[arg0].unk2A[0] == 0) {
                Text_DrawGlyph(gSave[0].unk320[arg0].unk2A[1] + 0x21, arg1 + 0x48, arg2 + 8, 3);
            } else {
                Text_DrawGlyph(gSave[0].unk320[arg0].unk2A[1] + 0x2B, arg1 + 0x70, arg2 + 8, 3);
            }
        }
        for (j = 1; j < 5; j++) {
            i = gSave[0].unk320[arg0].unk2C[j];
            if (i >= 10000) {
                i = 9999;
            }
            Text_DrawNumber(i, arg1 + D_800E4858[j].x, arg2 + D_800E4858[j].y, 4);
        }
        i = gSave[0].unk320[arg0].unk2;
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gTypeNames[i][j], arg1 + 0x78 + j * 8, arg2 + 0x38, 3);
        }
#endif
        d = &gSave[0];
        r = (SaveData *)((DragonRec *)d + arg0);
        i = r->unk320[0].unk46;
        if (i >= 1000) {
            i = 999;
        }
        Text_DrawNumber(i, arg1 + 0x70, arg2 + 0x48, 3);
        i = r->unk320[0].unk60;
        if (i >= 100) {
            i = 99;
        }
        Text_DrawNumber(i, arg1 + 0x78, arg2 + 0x58, 2);
        i = r->unk320[0].unk42;
        if (i >= 1000) {
            i = 999;
        }
        Text_DrawNumber(i, arg1 + 0x70, arg2 + 0x68, 3);
        i = r->unk320[0].unk3E;
        if (i >= 1000) {
            i = 999;
        }
        Text_DrawNumber(i, arg1 + 0x70, arg2 + 0x78, 3);
        if (r->unk320[0].unk0 != 2) {
            i = r->unk320[0].unk5F;
            if (i >= 100) {
                i = 99;
            }
            Text_DrawNumber(i, arg1 + 0x78, arg2 + 0x88, 2);
        } else {
            Text_DrawGlyph(8, arg1 + 0x78, arg2 + 0x88, 3);
        }
        Box_Set(0, 0x60000000, arg1 - 0x9C, arg2 - 0x74, 0x98, 0x98, 0x96, 0x32, 0);
        GsSortBoxFill(gBoxes, &gOt0[D_800972FC], 4);
    }
}
