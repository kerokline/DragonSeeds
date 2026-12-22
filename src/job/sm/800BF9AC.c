#include "common.h"

/* Functions in the US exe that are not named yet. */
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);

/* The width of one glyph in pixels. JP glyphs are wider. */
#ifdef VERSION_JP
#define GLYPH_W 12
#else
#define GLYPH_W 8
#endif

/* US 0x800BF9AC */
void Text_DrawLines(u16 *arg0, s16 arg1, s16 arg2) {
    s32 i;
    s32 c;
    s32 x = 0;
    s32 y = 0;
    s32 done = 0;

    i = 0;
    do {
        c = arg0[i] >> 12;
        switch (c) {
        case 1:
        case 7:
            done = 1;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            x = 0;
            y += 16;
            break;
        default:
            c = arg0[i] & 0xFFF;
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            Text_DrawGlyph(c, arg1 + x, arg2 + y, 3);
            x += GLYPH_W;
            break;
        }
        i++;
    } while (!done && i < 200);
}
