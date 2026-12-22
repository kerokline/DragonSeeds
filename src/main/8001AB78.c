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

void GsGetTimInfo(u32 *tim, GsIMAGE *image);
void LoadImage(RECT *rect, u32 *data);

/* US 0x8001AB78 */
void Tim_Load(u32 *tim) {
    RECT rect;
    GsIMAGE image;

    GsGetTimInfo(tim + 1, &image);
    rect.x = image.px;
    rect.y = image.py;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = image.cx;
        rect.y = image.cy;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
}
