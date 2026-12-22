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

u8 Lzss_Decode(u8 *src, u8 *dst, s32 arg2);
void func_80037CF0(u32 *tim, GsIMAGE *image);
void func_80046F18(RECT *rect, u32 *data);
void func_80046C6C(s32 arg0);

/* US 0x8001ACC4 */
void Tim_LoadBackground(s32 i) {
    RECT rect;
    GsIMAGE image;
    u8 *base = (u8 *)0x80160000;

    Lzss_Decode(base + ((s32 *)(base + 4))[i], (u8 *)0x80120000, 0);
    func_80037CF0((u32 *)0x80120004, &image);
    rect.x = 0x1C0;
    rect.y = 0;
    rect.w = image.pw;
    rect.h = image.ph;
    func_80046F18(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = 0x2C0;
        rect.y = 0x1F0;
        rect.w = image.cw;
        rect.h = image.ch;
        func_80046F18(&rect, image.clut);
    }
    func_80046C6C(0);
}
