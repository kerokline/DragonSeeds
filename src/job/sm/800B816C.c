#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2[4];
} Unk2190;

void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);

#ifdef VERSION_JP
extern s16 D_800E4780[][2];
extern s16 D_800E47B0[];
extern s16 D_800E472C[][4];
extern s16 D_800DFD50[][6];
extern s16 D_800DDBA8[][2];
/* JP-only: one glyph code for each row of the second list. */
extern s16 D_800E0350_jp[];
#else
extern s16 D_800E4780[][6];
extern s16 D_800E47B0[];
extern s16 D_800E472C[][7];
extern s16 D_800DFD50[][10];
extern s16 D_800DDBA8[][7];
#endif
extern Unk2190 gWildDragonForms[];
extern s32 gForestWildIds[];
extern s32 D_8010D1E0;
extern s32 D_8010D230[];
extern u8 D_80093208[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800B816C. Loop counters matter: the two nested loops share j, and
   each later loop has its own counter (global-alloc order). */
void Forest_DrawWildStatus(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 row;

#ifdef VERSION_JP
    /* JP glyphs are 16 pixels wide, and the rows are shorter. */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            Text_DrawGlyph(D_800E4780[i][j], arg0 + j * 16, arg1 + i * 16, 3);
        }
        Text_DrawGlyph(D_800E47B0[i], arg0 + 0x78, arg1 + i * 16, 3);
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800E472C[i][j], arg0 + j * 16, arg1 + 0x40 + i * 16, 3);
        }
        Text_DrawGlyph(D_800E0350_jp[i], arg0 + 0x78, arg1 + 0x40 + i * 16, 3);
    }
    Text_DrawGlyph(8, arg0 + 0x68, arg1 + 0x10, 3);
    i = D_8010D1E0;
    for (k = 0; k < 6; k++) {
        Text_DrawGlyph(D_800DFD50[gForestWildIds[i]][k], arg0 + 0x28 + k * 16, arg1, 3);
    }
    func_800BF5CC(D_8010D230[3], arg0 + 0x60, arg1 + 0x20, 3);
    func_800BF5CC(D_8010D230[4], arg0 + 0x60, arg1 + 0x30, 3);
    row = gWildDragonForms[gForestWildIds[i]].unk1;
    Text_DrawGlyph(D_800DDBA8[row][0], arg0 + 0x68, arg1 + 0x40, 3);
    Text_DrawGlyph(0x4AB, arg0 + 0x78, arg1 + 0x40, 3);
#else
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            Text_DrawGlyph(D_800E4780[i][j], arg0 + j * 8, arg1 + i * 16, 3);
        }
        Text_DrawGlyph(D_800E47B0[i], arg0 + 0x78, arg1 + i * 16, 3);
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 7; j++) {
            Text_DrawGlyph(D_800E472C[i][j], arg0 + j * 8, arg1 + 0x40 + i * 16, 3);
        }
        if (i != 0) {
            Text_DrawGlyph(0x54, arg0 + 0x78, arg1 + 0x40 + i * 16, 3);
        }
    }
    Text_DrawGlyph(8, arg0 + 0x68, arg1 + 0x10, 3);
    i = D_8010D1E0;
    for (k = 0; k < 10; k++) {
        Text_DrawGlyph(D_800DFD50[gForestWildIds[i]][k], arg0 + 0x28 + k * 8, arg1, 3);
    }
    func_800BF5CC(D_8010D230[3], arg0 + 0x60, arg1 + 0x20, 3);
    func_800BF5CC(D_8010D230[4], arg0 + 0x60, arg1 + 0x30, 3);
    row = gWildDragonForms[gForestWildIds[i]].unk1;
    for (m = 0; m < 4; m++) {
        Text_DrawGlyph(D_800DDBA8[row][m], arg0 + 0x60 + m * 8, arg1 + 0x40, 3);
    }
#endif
    func_800BF5CC(D_8010D230[5], arg0 + 0x60, arg1 + 0x50, 3);
    func_800BF5CC(D_8010D230[6], arg0 + 0x68, arg1 + 0x60, 2);
    func_800BF5CC(D_8010D230[7], arg0 + 0x60, arg1 + 0x70, 3);
    func_800BF5CC(D_8010D230[8], arg0 + 0x60, arg1 + 0x80, 3);
    func_8001AF50(1, 0x60000000, arg0 - 0xA4, arg1 - 0x7C, 0x90, 0x98, 0x96, 0x32, 0);
    func_80035360(D_80093208, D_8005AC58[D_800972FC], 4);
}
