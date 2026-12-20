#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

/* US 0x8001B5A4 */
void Text_SetGlyphSprite(s16 ch, s32 x, s32 y, GsSPRITE *sp) {
    u8 tpage[3] = { 0x0F, 0x1F, 0x0E };
    s16 k;
    s32 low;

    sp->x = x - 160;
    sp->y = y - 120;
    sp->tpage = tpage[ch / 512];
    sp->cx = (((s16)(ch / 256) % 2) << 4) + 0x380;
    sp->cy = 0x1E0;
    low = ch - (ch & 0xFF00);
    k = ch / 1280;
    sp->u = (low & (k * 16 + 15)) << (4 - k);
    sp->v = (low >> (k + 4)) << 4;
    sp->w = 16 - k * 8;
}
