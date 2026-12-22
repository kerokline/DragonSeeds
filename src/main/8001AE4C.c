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
extern GsSPRITE gSprites[];

/* US 0x8001AE4C */
void Sprite_Set(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                   s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    gSprites[i].tpage = func_80049900(tp, 0, tx, ty);
    gSprites[i].r = 0x80;
    gSprites[i].g = 0x80;
    gSprites[i].b = 0x80;
    gSprites[i].mx = 0;
    gSprites[i].my = 0;
    gSprites[i].scalex = 0x1000;
    gSprites[i].scaley = 0x1000;
    gSprites[i].rotate = 0;
    gSprites[i].attribute = attribute;
    gSprites[i].x = x - 0xA0;
    gSprites[i].y = y - 0x78;
    gSprites[i].w = w;
    gSprites[i].h = h;
    gSprites[i].u = u;
    gSprites[i].v = v;
    gSprites[i].cx = cx;
    gSprites[i].cy = cy;
}
