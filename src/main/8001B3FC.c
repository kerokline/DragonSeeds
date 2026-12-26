#include "common.h"
#include "exe.h"

/* One source file of the game: the text. The functions are in the order of the
 * source file, which is the order on JP. On US, -O3 puts the small functions at
 * the end (docs/exe-files.md). Do not change the order. */

void Text_Init(void);
void Text_DrawGlyph(s16 id, s16 x, s16 y, u32 mode);
void Text_SetGlyphSprite(s16 ch, s16 x, s16 y, GsSPRITE *sp);
void Text_LoadFontPage(u8 *arg0, s16 arg1, s16 arg2);
void Text_LoadFont(void);
void Text_DrawGlyphOt2(s16 arg0, s32 arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);

void DrawSync(s32 arg0);
void GsGetTimInfo(u32 *tim, GsIMAGE *image);
void GsSortSprite(GsSPRITE *sp, GsOT *ot, s32 pri);
void LoadImage(RECT *rect, u32 *data);

/* US 0x8001B710 */
void Text_LoadFont(void) {
    GsIMAGE image;
    RECT rect;

    Text_LoadFontPage(PS1_ADDR(0x80120000), 0x3C0, 0);
    Text_LoadFontPage(PS1_ADDR(0x80128100), 0x3C0, 0x100);
    Text_LoadFontPage(PS1_ADDR(0x80130200), 0x380, 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
    rect.x = 0x380;
    rect.y = 0x1E0;
    rect.w = 0x20;
    rect.h = 1;
    LoadImage(&rect, image.clut);
    DrawSync(0);
}

/* US 0x8001B6AC */
void Text_LoadFontPage(u8 *arg0, s16 arg1, s16 arg2) {
    GsIMAGE info;
    RECT rect;

    GsGetTimInfo((u32 *)(arg0 + 4), &info);
    rect.x = arg1;
    rect.y = arg2;
    rect.w = info.pw;
    rect.h = info.ph;
    LoadImage(&rect, info.pixel);
    DrawSync(0);
}

/* US 0x8001B3FC */
void Text_Init(void) {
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

/* US 0x8001B7A4 */
void Text_DrawGlyphOt2(s16 arg0, s32 arg1, s32 arg2) {
#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    Text_SetGlyphSprite(arg0, arg1, arg2, &gTextSpriteOt2);
    GsSortSprite(&gTextSpriteOt2, &gOt2[gActiveBuffer], 0);
#else
    if (arg0 != 0xFA0) {
        if (arg0 < 0x5AD) {
            Text_SetGlyphSprite(arg0, arg1, arg2, &gTextSpriteOt2);
        } else {
            Text_SetGlyphSprite(arg0, arg1, arg2 + 2, &gTextSpriteOt2);
        }
        GsSortSprite(&gTextSpriteOt2, &gOt2[gActiveBuffer], 0);
    }
#endif
}

/* US 0x8001B490 */
void Text_DrawGlyph(s16 id, s16 x, s16 y, u32 mode) {
    s32 pri;
    u32 sel;

#ifdef VERSION_JP
    /* JP draws every glyph id, at the same y. */
    Text_SetGlyphSprite(id, x, y, &gTextSprite);
#else
    if (id == 0xFA0) {
        return;
    }
    if (id < 0x5AD) {
        Text_SetGlyphSprite(id, x, y, &gTextSprite);
    } else {
        Text_SetGlyphSprite(id, x, y + 2, &gTextSprite);
    }
#endif
    sel = mode >> 16;
    pri = mode & 0xF;
    switch (sel) {
    case 0:
        GsSortSprite(&gTextSprite, &gOt0[gActiveBuffer], pri);
        break;
    case 1:
        GsSortSprite(&gTextSprite, &gOt1[gActiveBuffer], pri);
        break;
    case 2:
        GsSortSprite(&gTextSprite, &gOt2[gActiveBuffer], pri);
        break;
    case 3:
        GsSortSprite(&gTextSprite, &gOt3[gActiveBuffer], pri);
        break;
    }
}

/* US 0x8001B5A4 */
void Text_SetGlyphSprite(s16 ch, s16 x, s16 y, GsSPRITE *sp) {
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

/* US 0x8001B834 */
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8) {
    gTextSprite.attribute = arg0;
    gTextSprite.r = arg1;
    gTextSprite.g = arg2;
    gTextSprite.b = arg3;
    gTextSprite.mx = arg4;
    gTextSprite.my = arg5;
    gTextSprite.scalex = arg6;
    gTextSprite.scaley = arg7;
    gTextSprite.rotate = arg8;
}
