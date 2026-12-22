#include "common.h"
#include "exe.h"

/* Retail reads x and y again and drops the value (a dead load in the
   page == 1 arm). Only volatile x and y reproduce that. */
#ifdef VERSION_JP
/* JP fills a branch delay slot with the store of rect.h, so only the
   accesses of x and y are volatile there. */
typedef struct {
    s16 x, y;
    s16 w, h;
} VRECT;
#define RV(f) (*(volatile s16 *)&rect.f)
#else
typedef struct {
    volatile s16 x, y;
    s16 w, h;
} VRECT;
#define RV(f) (rect.f)
#endif

typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw, ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u32 *clut;
} GsIMAGE;

void GsGetTimInfo(u32 *tim, GsIMAGE *im);
void LoadImage(RECT *rect, u32 *p);
/* REFACTOR(volatile): the same dead load of .x. */
#define TEX(i) (((volatile TexInfo *)gTextures)[i])

/* US 0x8001A098 */
void Tex_Load(u32 *tim, s32 page, s32 idx) {
    VRECT rect;
    GsIMAGE im;

    GsGetTimInfo(tim + 1, &im);
    TEX(idx).mode = im.pmode;
    RV(x) = im.px;
    TEX(idx).x = im.px;
    RV(y) = im.py;
    TEX(idx).y = im.py;
    rect.w = im.pw;
    rect.h = im.ph;
    if (page == 1) {
        RV(x);
        TEX(idx).x;
        RV(y) += 0x100;
        TEX(idx).y += 0x100;
    }
    LoadImage((RECT *)&rect, im.pixel);
    if ((im.pmode >> 3) & 1) {
        RV(x) = im.cx;
        TEX(idx).cx = im.cx;
        RV(y) = im.cy;
        TEX(idx).cy = im.cy;
        rect.w = im.cw;
        rect.h = im.ch;
        if (page == 1) {
            RV(x);
            TEX(idx).cx;
            RV(y) += 0x100;
            TEX(idx).cy += 0x100;
        }
        LoadImage((RECT *)&rect, im.clut);
    }
}
