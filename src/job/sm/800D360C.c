#include "sm.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 pad1;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u16 pad2;
} POLY_FT4;

typedef struct {
    s16 x;
    s16 y;
} Pos;

/* Functions in the US exe that are not named yet. */
void func_80035440(void *arg0, void *arg1, s32 arg2);
u16 func_80049940(s32 arg0, s32 arg1);
void func_800499C0(POLY_FT4 *arg0, s32 arg1);
void func_800499F0(POLY_FT4 *arg0, s32 arg1);
void func_80049A20(POLY_FT4 *arg0);

/* JP draws the list 8 pixels lower. */
#ifdef VERSION_JP
#define LIST_DY 8
#else
#define LIST_DY 0
#endif

extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];

/* US 0x800D360C */
s32 func_800D360C(Pos *arg0, s32 count, s32 sel, s32 lim) {
    POLY_FT4 p;
    /* Not used. It makes the frame 0x68 bytes, as in the retail code. */
    s32 pad[2];
    s32 i;
    s32 d;
    s16 y;

    for (i = 0; i < count; i++) {
        func_80049A20(&p);
        func_800499C0(&p, 0);
        func_800499F0(&p, 1);
        p.r0 = 0x80;
        p.g0 = 0x80;
        p.b0 = 0x80;
        p.u0 = arg0[i].x;
        p.v0 = arg0[i].y;
        p.u1 = arg0[i].x + 0x48;
        p.v1 = arg0[i].y;
        p.u2 = arg0[i].x;
        p.v2 = arg0[i].y + 0x10;
        p.u3 = arg0[i].x + 0x48;
        p.v3 = arg0[i].y + 0x10;
        p.tpage = 0x1C;
        p.clut = func_80049940(0x380, 0x1E4);
        if (lim < i + 8) {
            if (i < lim) {
                p.x0 = -0x8C;
                y = i * 24 + (s16)(((16 - (lim - i) * 2) >> 1) - (0x5C - LIST_DY));
                p.y0 = y;
                p.x1 = -0x44;
                p.y1 = y;
                p.x2 = -0x8C;
                p.y2 = y + (lim - i) * 2;
                p.x3 = -0x44;
                p.y3 = y + (lim - i) * 2;
            } else {
                p.x0 = -0x8C;
                p.x1 = -0x44;
                p.x2 = -0x8C;
                p.y0 = i * 24 - (0x5C - LIST_DY);
                p.y1 = i * 24 - (0x5C - LIST_DY);
                p.y2 = i * 24 - (0x5C - LIST_DY);
                p.x3 = -0x44;
                p.y3 = i * 24 - (0x5C - LIST_DY);
            }
        } else {
            p.x0 = -0x8C;
            p.x1 = -0x44;
            p.x2 = -0x8C;
            p.y0 = i * 24 - (0x5C - LIST_DY);
            p.y1 = i * 24 - (0x5C - LIST_DY);
            p.y2 = i * 24 - (0x4C - LIST_DY);
            p.x3 = -0x44;
            p.y3 = i * 24 - (0x4C - LIST_DY);
        }
        func_80035440(&p, D_8008A7D8[D_800972FC], 0);
        p.u0 = 0;
        p.v0 = 0x20;
        p.u1 = 0x50;
        p.v1 = 0x20;
        p.u2 = 0;
        p.v2 = 0x38;
        p.u3 = 0x50;
        p.v3 = 0x38;
        p.tpage = 0x1E;
        if (lim < i + 8) {
            if (i < lim) {
                d = (lim - i) * 3;
                y = i * 24 + (s16)((24 - d) / 2 - (0x60 - LIST_DY));
                p.y0 = y;
                p.y1 = y;
                p.x0 = -0x90;
                p.x1 = -0x40;
                p.x2 = -0x90;
                p.y2 = y + d;
                p.x3 = -0x40;
                p.y3 = y + d;
            } else {
                p.x0 = -0x90;
                p.y0 = i * 24 - (0x60 - LIST_DY);
                p.x1 = -0x40;
                p.y1 = i * 24 - (0x60 - LIST_DY);
                p.x2 = -0x90;
                p.y2 = i * 24 - (0x60 - LIST_DY);
                p.x3 = -0x40;
                p.y3 = i * 24 - (0x60 - LIST_DY);
            }
        } else {
            p.x0 = -0x90;
            p.y0 = i * 24 - (0x60 - LIST_DY);
            p.x1 = -0x40;
            p.y1 = i * 24 - (0x60 - LIST_DY);
            p.x2 = -0x90;
            p.y2 = i * 24 - (0x48 - LIST_DY);
            p.x3 = -0x40;
            p.y3 = i * 24 - (0x48 - LIST_DY);
        }
        if (sel == i && p.y0 == p.y3 - 0x18) {
            p.clut = func_80049940(0x380, 0x1E7);
        } else {
            p.clut = func_80049940(0x380, 0x1E6);
        }
        func_80035440(&p, D_8008A7D8[D_800972FC], 0);
    }
    return p.y3 - p.y0 == 0x18;
}
