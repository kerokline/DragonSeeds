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
extern GsSPRITE D_80092170[];

/* US 0x8001AE4C */
void func_8001AE4C(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    D_80092170[i].tpage = func_80049900(tp, 0, tx, ty);
    D_80092170[i].r = 0x80;
    D_80092170[i].g = 0x80;
    D_80092170[i].b = 0x80;
    D_80092170[i].mx = 0;
    D_80092170[i].my = 0;
    D_80092170[i].scalex = 0x1000;
    D_80092170[i].scaley = 0x1000;
    D_80092170[i].rotate = 0;
    D_80092170[i].attribute = attribute;
    D_80092170[i].x = x - 0xA0;
    D_80092170[i].y = y - 0x78;
    D_80092170[i].w = w;
    D_80092170[i].h = h;
    D_80092170[i].u = u;
    D_80092170[i].v = v;
    D_80092170[i].cx = cx;
    D_80092170[i].cy = cy;
}
