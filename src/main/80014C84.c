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

u16 func_80049900(s32 tp, s32 abr, s32 x, s32 y);
extern GsSPRITE D_8008A800;

/* US 0x80014C84 */
void Pad_SetPauseSprite(s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    u16 t;

    t = func_80049900(tp, 0, tx, ty);
    D_8008A800.attribute = attribute;
    D_8008A800.tpage = t;
    D_8008A800.r = 0x80;
    D_8008A800.g = 0x80;
    D_8008A800.b = 0x80;
    D_8008A800.mx = 0;
    D_8008A800.my = 0;
    D_8008A800.scalex = 0x1000;
    D_8008A800.scaley = 0x1000;
    D_8008A800.rotate = 0;
    D_8008A800.x = x - 0xA0;
    D_8008A800.y = y - 0x78;
    D_8008A800.w = w;
    D_8008A800.h = h;
    D_8008A800.u = u;
    D_8008A800.v = v;
    D_8008A800.cx = cx;
    D_8008A800.cy = cy;
}
