#include "sm.h"
#include "smooth.h"

void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

/* US 0x800B816C. Loop counters matter: the two nested loops share j, and
   each later loop has its own counter (global-alloc order). */
void Forest_DrawWildStatus(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 row;

    WIDE_ANCHOR(WIDE_RIGHT);
    SMOOTH_SLIDE(16, arg0, arg1);
#ifdef VERSION_JP
    /* JP glyphs are 16 pixels wide, and the rows are shorter. */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            Text_DrawGlyph(gStatusHeadLabels[i][j], arg0 + j * 16, arg1 + i * 16, 3);
        }
        Text_DrawGlyph(gStatusHeadUnits[i], arg0 + 0x78, arg1 + i * 16, 3);
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gStatusLabels[i][j], arg0 + j * 16, arg1 + 0x40 + i * 16, 3);
        }
        Text_DrawGlyph(STATUS_LABEL_JP(i), arg0 + 0x78, arg1 + 0x40 + i * 16, 3);
    }
    Text_DrawGlyph(8, arg0 + 0x68, arg1 + 0x10, 3);
    i = gForestWildCursor[0];
    for (k = 0; k < 6; k++) {
        Text_DrawGlyph(gRosterNames[gForestWildIds[i]][k], arg0 + 0x28 + k * 16, arg1, 3);
    }
    Text_DrawNumber(D_8010D230[3], arg0 + 0x60, arg1 + 0x20, 3);
    Text_DrawNumber(D_8010D230[4], arg0 + 0x60, arg1 + 0x30, 3);
    row = gWildDragonForms[gForestWildIds[i]].type;
    Text_DrawGlyph(gTypeNames[row][0], arg0 + 0x68, arg1 + 0x40, 3);
    Text_DrawGlyph(0x4AB, arg0 + 0x78, arg1 + 0x40, 3);
#else
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            Text_DrawGlyph(gStatusHeadLabels[i][j], arg0 + j * 8, arg1 + i * 16, 3);
        }
        Text_DrawGlyph(gStatusHeadUnits[i], arg0 + 0x78, arg1 + i * 16, 3);
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 7; j++) {
            Text_DrawGlyph(gStatusLabels[i][j], arg0 + j * 8, arg1 + 0x40 + i * 16, 3);
        }
        if (i != 0) {
            Text_DrawGlyph(0x54, arg0 + 0x78, arg1 + 0x40 + i * 16, 3);
        }
    }
    Text_DrawGlyph(8, arg0 + 0x68, arg1 + 0x10, 3);
    i = gForestWildCursor[0];
    for (k = 0; k < 10; k++) {
        Text_DrawGlyph(gRosterNames[gForestWildIds[i]][k], arg0 + 0x28 + k * 8, arg1, 3);
    }
    Text_DrawNumber(D_8010D230[3], arg0 + 0x60, arg1 + 0x20, 3);
    Text_DrawNumber(D_8010D230[4], arg0 + 0x60, arg1 + 0x30, 3);
    row = gWildDragonForms[gForestWildIds[i]].type;
    for (m = 0; m < 4; m++) {
        Text_DrawGlyph(gTypeNames[row][m], arg0 + 0x60 + m * 8, arg1 + 0x40, 3);
    }
#endif
    Text_DrawNumber(D_8010D230[5], arg0 + 0x60, arg1 + 0x50, 3);
    Text_DrawNumber(D_8010D230[6], arg0 + 0x68, arg1 + 0x60, 2);
    Text_DrawNumber(D_8010D230[7], arg0 + 0x60, arg1 + 0x70, 3);
    Text_DrawNumber(D_8010D230[8], arg0 + 0x60, arg1 + 0x80, 3);
    Box_Set(1, 0x60000000, arg0 - 0xA4, arg1 - 0x7C, 0x90, 0x98, 0x96, 0x32, 0);
    GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
    SMOOTH_SLIDE_END();
    WIDE_ANCHOR(WIDE_CENTER);
}
