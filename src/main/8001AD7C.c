#include "common.h"
#include "ps1_addr.h"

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
void GsGetTimInfo(u32 *tim, GsIMAGE *image);
void LoadImage(RECT *rect, u32 *data);
void DrawSync(s32 arg0);

/* US 0x8001AD7C */
void Tim_LoadEntryAt(s32 i, s32 x, s32 y, s32 cx, s32 cy) {
    RECT rect;
    GsIMAGE image;
    u8 *base = PS1_ADDR(0x80160000);

    Lzss_Decode(base + ((s32 *)(base + 4))[i], PS1_ADDR(0x80120000), 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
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
    DrawSync(0);
}
