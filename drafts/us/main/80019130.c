// 37 differences, first: global alloc (retail keeps copies: base in s7 and s3, entry pointer in s1 and s0; frame 0x60, ours 0x58). Not changed in round 4.
#include "common.h"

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

void func_80016AE0(u8 *src, u8 *dst, s32 arg2);
void func_80037CF0(u32 *tim, GsIMAGE *im);
void func_80046F18(RECT *rect, u32 *p);
s32 func_80046C6C(s32 mode);

/* US 0x80019130 */
void func_80019130(s32 idx) {
    RECT rect;
    GsIMAGE im;
    u8 *base = (u8 *)0x80160000;
    s16 y = 0x100;
    s16 cx = 0x2C0;
    s16 cy = 0x1F2;
    s16 x = 0x240;

#define LOAD(off, X, Y)                                                   \
    func_80016AE0(base + ((s32 *)(base + off))[idx], (u8 *)0x80120000, 0); \
    func_80037CF0((u32 *)0x80120004, &im);                                 \
    rect.x = X;                                                            \
    rect.y = Y;                                                            \
    rect.w = im.pw;                                                        \
    rect.h = im.ph;                                                        \
    func_80046F18(&rect, im.pixel);                                        \
    if ((im.pmode >> 3) & 1) {                                             \
        rect.x = cx;                                                       \
        rect.y = cy;                                                       \
        rect.w = im.cw;                                                    \
        rect.h = im.ch;                                                    \
        func_80046F18(&rect, im.clut);                                     \
    }                                                                      \
    func_80046C6C(0);

    LOAD(4, 0x1C0, y)
    LOAD(0x10, x, y)
    LOAD(8, x, 0x120)
    LOAD(0xC, x, 0x148)
}
