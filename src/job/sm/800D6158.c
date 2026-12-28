#include "sm.h"
#include "smooth.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
u16 GetClut(s32 arg0, s32 arg1);
void SetSemiTrans(POLY_FT4 *arg0, s32 arg1);
void SetPolyFT4(POLY_FT4 *arg0);

/* US 0x800D6158, JP 0x800D3840 */
s32 Biobank_DrawRemake(void) {
    POLY_FT4 p;
    s16 j = 0;
    s16 side = 0;
    u8 col[12] = {0x40, 0, 0, 0, 0x40, 0, 0, 0, 0x40, 0x40, 0x30, 0};
    s16 i;
    s16 x;
    s16 y;
    s16 w;
    s32 r;
    s16 t;

    if (gRemakeReady == 0) {
        gRemakeReady = 1;
        Tim_LoadEntryAt(0x21, 0x280, 0x100, 0, 0x1F4);
        SetPolyFT4(&p);
        SetSemiTrans(&p, 0);
        for (i = 0; i < 120; i++) {
            r = Rng_Range(0x29);
            gRemakeGlyphs[i] = r + 0x45;
            if (gRemakeGlyphs[i] >= 100) {
                gRemakeGlyphs[i] = r + 2;
            } else if (gRemakeGlyphs[i] >= 0x5F) {
                gRemakeGlyphs[i] = 0;
            }
        }
        /* REFACTOR(weight): this test leaves no code. It keeps the first
         * `j = 0` alive, as in retail. */
        if (j != 0) {
            j = 0;
        }
        gRemakeLineStarts[0] = 0;
        for (i = 1; i < 10; i++) {
            gRemakeLineStarts[i] = gRemakeLineStarts[i - 1] + Rng_Range(6) + 10;
        }
        gRemakeGlyphCount = 0;
        gRemakeTextFrames = 0;
    }
#ifndef PSX
    /* The game sets the tag and the code of the local `p` only in the first
     * call. On the PS1, the stack keeps them for the later calls. */
    SetPolyFT4(&p);
    SetSemiTrans(&p, 0);
#endif
    if (gSprites[6].r > 0x20) {
        gSprites[6].r -= 8;
        gSprites[6].g -= 8;
        gSprites[6].b -= 8;
    }

    gRemakeTextFrames++;
    SMOOTH_PLACE(2045, 0, gRemakeTextFrames);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 24; j++) {
            p.r0 = col[i * 3];
            p.g0 = col[i * 3 + 1];
            p.b0 = col[i * 3 + 2];
            p.u1 = 0x10;
            p.v2 = 0x10;
            p.u3 = 0x10;
            p.v3 = 0x10;
            p.u0 = 0;
            p.v0 = 0;
            p.v1 = 0;
            p.u2 = 0;
            p.tpage = 0x1A;
            p.clut = GetClut(0, 0x1F4);
            x = i * 16 + (s16)(j * 24 + 0x60) + (s16)(gRemakeTextFrames - 0xA0);
            y = gRemakeTextFrames + ((s16)(j * 24 + 0x10) - i * 16) - 0xF8;
            for (;;) {
                if (x < -0x20) {
                    t = x + 0xA0;
                    x = 0x60 - t;
                    side = 1;
                } else if (x > 0x20) {
                    t = x + 0xA0;
                    x = 0xE0 - t;
                    side = 0;
                } else {
                    break;
                }
            }
            if (side == 0) {
                if (x > 0) {
                    w = (0x20 - x) / 8;
                } else {
                    w = (x + 0x20) / 8;
                }
            } else {
                if (x > 0) {
                    w = (x - 0x20) / 8;
                } else {
                    w = (-0x20 - x) / 8;
                }
            }
            p.x0 = x;
            p.y0 = y;
            p.x1 = w + (s16)(x + 0x10);
            p.y1 = y;
            p.x2 = x;
            p.y2 = w + (s16)(y + 0x10);
            p.x3 = w + (s16)(x + 0x10);
            p.y3 = w + (s16)(y + 0x10);
            SMOOTH_POLY(i * 24 + j, 0);
            GsSortPoly(&p, &gOt2[gActiveBuffer], side);
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < gRemakeGlyphCount; i++) {
        for (j = 0; j < 6; j++) {
            if (i >= gRemakeLineStarts[j] && i < gRemakeLineStarts[j + 1]) {
                Text_DrawGlyph(gRemakeGlyphs[i], (i - gRemakeLineStarts[j]) * 10 + 0x50, j * 32 + 0x20, 2);
            }
        }
    }
    if (j < 120) {
        gRemakeGlyphCount++;
        return 0;
    }
    return 1;
}
