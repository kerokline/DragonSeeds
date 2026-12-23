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

u8 Lzss_Decode(u8 *src, u8 *dst, u8 *stop);
void GsGetTimInfo(u32 *tim, GsIMAGE *image);
void LoadImage(RECT *rect, u32 *data);
void DrawSync(s32 arg0);

/* US 0x8001ACC4 */
void Tim_LoadBackground(s32 i) {
    RECT rect;
    GsIMAGE image;
    u8 *base = PS1_ADDR(0x80160000);

    Lzss_Decode(base + ((s32 *)(base + 4))[i], PS1_ADDR(0x80120000), 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
    rect.x = 0x1C0;
    rect.y = 0;
    rect.w = image.pw;
    rect.h = image.ph;
    LoadImage(&rect, image.pixel);
    if ((image.pmode >> 3) & 1) {
        rect.x = 0x2C0;
        rect.y = 0x1F0;
        rect.w = image.cw;
        rect.h = image.ch;
        LoadImage(&rect, image.clut);
    }
    DrawSync(0);
}
