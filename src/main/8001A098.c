#include "common.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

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

typedef struct {
    u16 mode;
    s16 x;
    s16 y;
    u16 cx;
    u16 cy;
} TexInfo;

void func_80037CF0(u32 *tim, GsIMAGE *im);
void func_80046F18(RECT *rect, u32 *p);
/* Volatile for the same dead load of .x. */
extern volatile TexInfo D_8008D830[];

/* US 0x8001A098 */
void func_8001A098(u32 *tim, s32 page, s32 idx) {
    VRECT rect;
    GsIMAGE im;

    func_80037CF0(tim + 1, &im);
    D_8008D830[idx].mode = im.pmode;
    RV(x) = im.px;
    D_8008D830[idx].x = im.px;
    RV(y) = im.py;
    D_8008D830[idx].y = im.py;
    rect.w = im.pw;
    rect.h = im.ph;
    if (page == 1) {
        RV(x);
        D_8008D830[idx].x;
        RV(y) += 0x100;
        D_8008D830[idx].y += 0x100;
    }
    func_80046F18((RECT *)&rect, im.pixel);
    if ((im.pmode >> 3) & 1) {
        RV(x) = im.cx;
        D_8008D830[idx].cx = im.cx;
        RV(y) = im.cy;
        D_8008D830[idx].cy = im.cy;
        rect.w = im.cw;
        rect.h = im.ch;
        if (page == 1) {
            RV(x);
            D_8008D830[idx].cx;
            RV(y) += 0x100;
            D_8008D830[idx].cy += 0x100;
        }
        func_80046F18((RECT *)&rect, im.clut);
    }
}
