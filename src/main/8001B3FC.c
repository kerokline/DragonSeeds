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

extern GsSPRITE gTextSpriteOt2;
extern GsSPRITE gTextSprite;

/* US 0x8001B3FC */
void func_8001B3FC(void) {
    gTextSprite.attribute = 0;
    gTextSpriteOt2.attribute = 0;
    gTextSprite.x = 0xA0;
    gTextSpriteOt2.x = 0xA0;
    gTextSprite.y = 0x78;
    gTextSpriteOt2.y = 0x78;
    gTextSprite.w = 0x10;
    gTextSpriteOt2.w = 0x10;
    gTextSprite.h = 0xF;
    gTextSpriteOt2.h = 0xF;
    gTextSprite.scaley = 0x1000;
    gTextSpriteOt2.scaley = 0x1000;
    gTextSprite.scalex = 0x1000;
    gTextSpriteOt2.scalex = 0x1000;
    gTextSprite.b = 0x80;
    gTextSpriteOt2.b = 0x80;
    gTextSprite.g = 0x80;
    gTextSpriteOt2.g = 0x80;
    gTextSprite.r = 0x80;
    gTextSpriteOt2.r = 0x80;
    gTextSprite.my = 0;
    gTextSprite.mx = 0;
    gTextSpriteOt2.my = 0;
    gTextSpriteOt2.mx = 0;
    gTextSprite.rotate = 0;
    gTextSpriteOt2.rotate = 0;
}
