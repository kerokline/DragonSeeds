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

/* One texture: color mode, VRAM position and CLUT position. */
typedef struct {
    u16 mode;
    s16 x;
    s16 y;
    u16 cx;
    u16 cy;
} TexInfo;

extern TexInfo D_8008D830[];

/* US 0x8001E1E8 */
void func_8001E1E8(s32 idx, GsSPRITE *sp, s32 trans, s32 rate) {
    sp->attribute = ((D_8008D830[idx].mode & 3) << 24) | (trans << 30) | (rate << 28);
    sp->x = 0;
    sp->y = 0;
    sp->w = 0x100;
    sp->h = 0x100;
    sp->tpage = (D_8008D830[idx].x >> 6) + ((D_8008D830[idx].y >> 8) << 4);
    sp->u = D_8008D830[idx].x % 64;
    sp->v = D_8008D830[idx].y % 256;
    sp->cx = D_8008D830[idx].cx;
    sp->cy = D_8008D830[idx].cy;
    sp->r = 0x80;
    sp->g = 0x80;
    sp->b = 0x80;
    sp->mx = 0;
    sp->my = 0;
    sp->scalex = 0x1000;
    sp->scaley = 0x1000;
    sp->rotate = 0;
}
