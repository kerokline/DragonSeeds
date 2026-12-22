#include "common.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    u32 length;
    void *org;
    u32 offset;
    u32 point;
    void *tag;
} GsOT;

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u8 r, g, b;
} GsBOXF;

typedef struct {
    s32 state;
    s32 idx;
} AnimState;

typedef struct {
    s32 scale;
    s32 h;
} AnimFrame;

u16 func_80049900(s32 tp, s32 abr, s32 x, s32 y);
void func_80035610(GsSPRITE *sp, GsOT *ot, s32 pri);
void func_80035360(GsBOXF *box, GsOT *ot, s32 pri);
extern AnimState D_80092148;
extern s32 D_80092150;
extern AnimFrame D_800522AC[];
extern s16 D_8005228C[][4];
extern s32 gPadPaused;
extern GsSPRITE D_80092170[];
extern GsBOXF D_800931F8[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];

/* The body of func_8001AE4C, with the stores in the order of the struct. */
static inline void SetSprite(s32 i, s32 tp, s32 tx, s32 ty, s32 attribute, s32 x, s32 y,
                             s32 w, s32 h, s32 u, s32 v, s32 cx, s32 cy) {
    u16 tpage = func_80049900(tp, 0, tx, ty);

    D_80092170[i].attribute = attribute;
    D_80092170[i].x = x - 0xA0;
    D_80092170[i].y = y - 0x78;
    D_80092170[i].w = w;
    D_80092170[i].h = h;
    D_80092170[i].tpage = tpage;
    D_80092170[i].u = u;
    D_80092170[i].v = v;
    D_80092170[i].cx = cx;
    D_80092170[i].cy = cy;
    D_80092170[i].r = 0x80;
    D_80092170[i].g = 0x80;
    D_80092170[i].b = 0x80;
    D_80092170[i].mx = 0;
    D_80092170[i].my = 0;
    D_80092170[i].scalex = 0x1000;
    D_80092170[i].scaley = 0x1000;
    D_80092170[i].rotate = 0;
}

/* The body of func_8001AF50. */
static inline void SetBox(s32 i, s32 attribute, s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b) {
    D_800931F8[i].attribute = attribute;
    D_800931F8[i].x = x;
    D_800931F8[i].y = y;
    D_800931F8[i].w = w;
    D_800931F8[i].h = h;
    D_800931F8[i].r = r;
    D_800931F8[i].g = g;
    D_800931F8[i].b = b;
}

/* US 0x8001A1E4 */
s32 Menu_DrawChoiceBox(s32 sel, s32 set, s32 n) {
    s32 cur;
    s32 scale;
    s32 h;
    s32 yoff;
    s32 ret;
    s32 i;

    cur = -1;
    ret = 0;
    switch (D_80092148.state) {
    case 0:
        D_80092148.idx = 0;
        D_80092148.state = 1;
    case 1:
        scale = D_800522AC[D_80092148.idx].scale;
        h = D_800522AC[D_80092148.idx].h;
        yoff = 10 - (h - 4) / 2;
#ifndef VERSION_JP /* JP does not test gPadPaused. */
        if (gPadPaused == 0)
#endif
        {
            D_80092148.idx++;
        }
        if (D_80092148.idx >= 9) {
            D_80092148.state = 100;
        }
        break;
    default:
        ret = 1;
        scale = 0x1000;
        h = 0x18;
        yoff = 0;
        cur = sel;
        break;
    }
    for (i = 0; i < n; i++) {
        SetSprite(5, 0, 0x2C0, 0x100, 0, 0xC8, i * 24 + 0xB0, 0x40, 0x18, 0, 0x70, 0x380, 0x1E9);
        D_80092170[5].scaley = scale;
        D_80092170[5].my = 12;
        D_80092170[5].y += 12;
        func_80035610(&D_80092170[5], &D_8005AC58[D_800972FC], 1);
        SetSprite(5, 0, 0x300, 0x100, 0, 0xD0, i * 24 + 0xB4, 0x30, 0x10,
                  D_8005228C[set][i * 2], D_8005228C[set][i * 2 + 1], 0x380, 0x1E4);
        D_80092170[5].scaley = scale;
        D_80092170[5].my = 8;
        D_80092170[5].y += 8;
        func_80035610(&D_80092170[5], &D_8005AC58[D_800972FC], 1);
        if (cur == i) {
            SetBox(2, 0x40000000, -0xA0, -0x78, 0x3C, h - 4, 0xFF, 0, 0);
        } else {
            SetBox(2, 0x40000000, -0xA0, -0x78, 0x3C, h - 4, 0, 0, 0);
        }
        D_800931F8[2].x = 0x2A;
        D_800931F8[2].y = i * 24 + 0x3A + yoff;
        func_80035360(&D_800931F8[2], &D_8005AC58[D_800972FC], 1);
    }
    D_80092150 = ret;
    return ret;
}
