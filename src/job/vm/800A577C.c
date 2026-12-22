#include "common.h"

/* A JP name is 8 glyphs, each 12 pixels wide (JP disc). */
#ifdef VERSION_JP
#define NAME_LEN 8
#define GLYPH_W 12
#else
#define NAME_LEN 12
#define GLYPH_W 8
#endif

extern s16 gWeaponNames[][NAME_LEN];
extern s16 gReflectorNames[][NAME_LEN];

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumberWide(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* US 0x800A577C (JOB/VM.X) */
void Duel_DrawPrize(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;

    switch (arg0) {
    case 0:
        if (arg1 & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < NAME_LEN; i++) {
            Text_DrawGlyph(gWeaponNames[arg1][i], arg2 + 0x20 + i * GLYPH_W, 0xB0, 3);
        }
        break;
    case 1:
        if (arg1 & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < NAME_LEN; i++) {
            Text_DrawGlyph(gReflectorNames[arg1][i], arg2 + 0x20 + i * GLYPH_W, 0xB0, 3);
        }
        break;
    default:
        Text_DrawNumberWide(arg1, arg2 + 0x20, 0xB0, 5);
        Text_DrawGlyph(0x31, arg2 + 0x70, 0xB0, 3);
        break;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
}
