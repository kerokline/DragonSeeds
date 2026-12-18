#include "common.h"

typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw, ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u32 *clut;
} GsIMAGE;

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

u8 func_80016AE0(u8 *src, u8 *dst, s32 arg2);
void func_80037CF0(u32 *tim, GsIMAGE *image);
void func_80046F18(RECT *rect, u32 *data);
void func_80046C6C(s32 arg0);

/* US 0x8001AD7C */
void func_8001AD7C(s32 i, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;
    u8 *base = (u8 *)0x80160000;

    func_80016AE0(base + ((s32 *)(base + 4))[i], (u8 *)0x80120000, 0);
    func_80037CF0((u32 *)0x80120004, &image);
    rect.x = x;
    rect.y = y;
    rect.w = image.pw;
    rect.h = image.ph;
    func_80046F18(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = cx;
        rect.y = cy;
        rect.w = image.cw;
        rect.h = image.ch;
        func_80046F18(&rect, image.clut);
    }
    func_80046C6C(0);
}
