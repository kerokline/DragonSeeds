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

void func_80037CF0(u32 *tim, GsIMAGE *image);
void func_80046F18(RECT *rect, u32 *data);

/* US 0x8001AC08 */
void func_8001AC08(u32 *tim, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;

    func_80037CF0(tim + 1, &image);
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
}
