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

/* US 0x8001AC08 */
void Tim_LoadAt(u32 *tim, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;

    GsGetTimInfo(tim + 1, &image);
    rect.x = x;
    rect.y = y;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = cx;
        rect.y = cy;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
}
