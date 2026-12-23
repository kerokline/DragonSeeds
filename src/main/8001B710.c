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

void Text_LoadFontPage(u8 *arg0, s16 arg1, s16 arg2);
void GsGetTimInfo(u32 *tim, GsIMAGE *image);
void LoadImage(RECT *rect, u32 *data);
void DrawSync(s32 arg0);

/* US 0x8001B710 */
void Text_LoadFont(void) {
    GsIMAGE image;
    RECT rect;

    Text_LoadFontPage(PS1_ADDR(0x80120000), 0x3C0, 0);
    Text_LoadFontPage(PS1_ADDR(0x80128100), 0x3C0, 0x100);
    Text_LoadFontPage(PS1_ADDR(0x80130200), 0x380, 0);
    GsGetTimInfo(PS1_ADDR(0x80120004), &image);
    rect.x = 0x380;
    rect.y = 0x1E0;
    rect.w = 0x20;
    rect.h = 1;
    LoadImage(&rect, image.clut);
    DrawSync(0);
}
