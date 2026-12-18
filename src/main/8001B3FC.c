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

extern GsSPRITE D_800937C8;
extern GsSPRITE D_800937F8;

/* US 0x8001B3FC */
void func_8001B3FC(void) {
    D_800937F8.attribute = 0;
    D_800937C8.attribute = 0;
    D_800937F8.x = 0xA0;
    D_800937C8.x = 0xA0;
    D_800937F8.y = 0x78;
    D_800937C8.y = 0x78;
    D_800937F8.w = 0x10;
    D_800937C8.w = 0x10;
    D_800937F8.h = 0xF;
    D_800937C8.h = 0xF;
    D_800937F8.scaley = 0x1000;
    D_800937C8.scaley = 0x1000;
    D_800937F8.scalex = 0x1000;
    D_800937C8.scalex = 0x1000;
    D_800937F8.b = 0x80;
    D_800937C8.b = 0x80;
    D_800937F8.g = 0x80;
    D_800937C8.g = 0x80;
    D_800937F8.r = 0x80;
    D_800937C8.r = 0x80;
    D_800937F8.my = 0;
    D_800937F8.mx = 0;
    D_800937C8.my = 0;
    D_800937C8.mx = 0;
    D_800937F8.rotate = 0;
    D_800937C8.rotate = 0;
}
