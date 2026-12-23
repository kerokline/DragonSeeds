#include "common.h"
#include "ps1_addr.h"

typedef struct {
    s16 x, y;
    s16 w, h;
} RECT;

typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw, ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u32 *clut;
} GsIMAGE;

void Lzss_Decode(u8 *src, u8 *dst, u8 *stop);
void GsGetTimInfo(u32 *tim, GsIMAGE *im);
void LoadImage(RECT *rect, u32 *p);
s32 DrawSync(s32 mode);

/* Sends the TIM at 0x80120000 to VRAM: the image to (x, y), and its
 * palette, if it has one, to (cx, cy). */
static inline void LoadTim(s16 x, s16 y, s16 cx, s16 cy) {
    RECT rect;
    GsIMAGE im;

    GsGetTimInfo(PS1_ADDR(0x80120004), &im);
    rect.x = x;
    rect.y = y;
    rect.w = im.pw;
    rect.h = im.ph;
    LoadImage(&rect, im.pixel);
    if ((im.pmode >> 3) & 1) {
        rect.x = cx;
        rect.y = cy;
        rect.w = im.cw;
        rect.h = im.ch;
        LoadImage(&rect, im.clut);
    }
    /* REFACTOR(weight): an empty loop. Its end note stops the first cse
     * pass here, so each load is a cse block of its own. */
    do {
    } while (0);
    DrawSync(0);
}

/* US 0x80019130 */
void Portrait_Load(s32 idx) {
    /* REFACTOR(count): two names for the archive base and two for the
     * entry pointer. Retail keeps a register for each. */
    s32 *arc = PS1_ADDR(0x80160000);
    s32 *first = arc + idx;
    u8 *base = (u8 *)arc;
    s32 *entry;

    Lzss_Decode(base + first[1], PS1_ADDR(0x80120000), 0);
    LoadTim(0x1C0, 0x100, 0x2C0, 0x1F2);
    entry = first;
    Lzss_Decode(base + entry[4], PS1_ADDR(0x80120000), 0);
    LoadTim(0x240, 0x100, 0x2C0, 0x1F2);
    Lzss_Decode(base + entry[2], PS1_ADDR(0x80120000), 0);
    LoadTim(0x240, 0x120, 0x2C0, 0x1F2);
    Lzss_Decode(base + entry[3], PS1_ADDR(0x80120000), 0);
    LoadTim(0x240, 0x148, 0x2C0, 0x1F2);
}
