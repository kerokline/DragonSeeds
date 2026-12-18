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

/* US 0x8001AB78 */
void func_8001AB78(u32 *tim) {
    RECT rect;
    GsIMAGE image;

    func_80037CF0(tim + 1, &image);
    rect.x = image.px;
    rect.y = image.py;
    rect.w = image.pw;
    rect.h = image.ph;
    func_80046F18(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = image.cx;
        rect.y = image.cy;
        rect.w = image.cw;
        rect.h = image.ch;
        func_80046F18(&rect, image.clut);
    }
}
