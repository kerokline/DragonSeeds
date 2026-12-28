#include "sm.h"
#include "smooth.h"

/* A name has NAME_LEN glyphs of GLYPH_W pixels. */
#ifdef VERSION_JP
#define NAME_LEN 6
#define GLYPH_W 16
#define NAME_X 0xA0
#else
#define NAME_LEN 10
#define GLYPH_W 8
#define NAME_X 0xA8
#endif

/* Functions in the US exe. */
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5,
                   s16 arg6, s16 arg7, s32 arg8);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
u16 GetTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u16 GetClut(s32 arg0, s32 arg1);
void SetSemiTrans(POLY_FT4 *arg0, s32 arg1);
void SetShadeTex(POLY_FT4 *arg0, s32 arg1);
void SetPolyFT4(POLY_FT4 *arg0);

void Ending_DrawNumber(s32 arg0, s32 arg1, s32 arg2);

/* US 0x800C5CC8 */
void Ending_DrawPoster(s32 arg0) {
    POLY_FT4 p;
    s16 i;
    s16 j;
    s16 n = NAME_LEN;

    SetPolyFT4(&p);
    SetSemiTrans(&p, 0);
    SetShadeTex(&p, 0);
    p.r0 = 0x80;
    p.g0 = 0x80;
    p.b0 = 0x80;
    p.u0 = 0;
    p.v0 = 0;
    p.u1 = 0x90;
    p.v1 = 0;
    p.u2 = 0;
    p.v2 = 0x80;
    p.u3 = 0x90;
    p.v3 = 0x80;
    p.tpage = GetTPage(1, 0, 0x240, 0x100);
    p.clut = GetClut(0x2C0, 0x1F8);
    p.x0 = -0x48 - gEndingPosterZoom / 2;
    p.y0 = -0x40 - gEndingPosterZoom / 2;
    p.x1 = (s16)((gEndingPosterZoom + 0x80) * 0x90 / 128 - 0x48) - gEndingPosterZoom / 2;
    p.y1 = -0x40 - gEndingPosterZoom / 2;
    p.x2 = -0x48 - gEndingPosterZoom / 2;
    p.y2 = (s16)(gEndingPosterZoom + 0x40) - gEndingPosterZoom / 2;
    p.x3 = (s16)((gEndingPosterZoom + 0x80) * 0x90 / 128 - 0x48) - gEndingPosterZoom / 2;
    p.y3 = (s16)(gEndingPosterZoom + 0x40) - gEndingPosterZoom / 2;
    SMOOTH_PLACE(2047, 0, -gEndingPosterZoom);
    SMOOTH_POLY(0, 0);
    GsSortPoly(&p, &gOt3[gActiveBuffer], 0);
    if (gEndingPosterZoom != 0) {
        return;
    }
    while (gSave[0].unk320[0].name[n] == 0) {
        n--;
    }
    Text_SetGlyphStyle(0, 0x1E, 0x60, 0x1E, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < NAME_LEN; i++) {
        if (i >= (s32)((u32)(arg0 & 0xFF) >> 3)) {
            break;
        }
        Text_DrawGlyph(gSave[0].unk320[0].name[i], (s16)(p.x0 + (s16)(i * GLYPH_W + 0x40) - n * (GLYPH_W / 2) + NAME_X),
                      (s16)(p.y0 + 0x90), 1);
    }
    Text_SetGlyphStyle(0, gEndingStripBright[0], gEndingStripBright[0], gEndingStripBright[0], 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        if (i >= ((s32)((u32)(arg0 & 0xFF) >> 3)) - (NAME_LEN + 2)) {
            break;
        }
        for (j = 0; j < 2; j++) {
#ifdef VERSION_JP
            Ending_DrawNumber(gSave[0].unk320[0].unk2C[i * 2 + j + 1], (s16)(p.x0 + (s16)(j * 64 + 0x20) + 0xA0),
#else
            Ending_DrawNumber(gSave[0].unk320[0].unk2C[i * 2 + j + 1], (s16)(p.x0 + j * 68 + 0xD8),
#endif
                          (s16)(p.y0 + (s16)(i * 20 + 0x28) + 0x78));
        }
    }
    for (n = NAME_LEN; gSave[0].unk200[n] == 0; n--) {
    }
    Text_SetGlyphStyle(0, 0x60, 0x1E, 0x1E, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < NAME_LEN; i++) {
        if (i >= ((s32)((u32)(arg0 & 0xFF) >> 3)) - (NAME_LEN + 6)) {
            break;
        }
        Text_DrawGlyph(gSave[0].unk200[i], (s16)(p.x0 + (s16)(i * GLYPH_W + 0x40) - n * (GLYPH_W / 2) + NAME_X),
                      (s16)(p.y0 + 0xE0), 1);
    }
}
