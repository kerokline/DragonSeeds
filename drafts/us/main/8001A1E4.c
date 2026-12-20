// 179 differences, first: register allocation (t3 vs t2, D_800931F8 base hoisted in ours). Not changed in round 4.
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

/* US 0x8001A1E4 */
s32 Menu_DrawChoiceBox(s32 sel, s32 set, s32 n) {
    s32 cur;
    s32 scale;
    s32 h;
    s32 yoff;
    s32 ret;
    s32 i;
    u16 tp;
    s32 u, v;
    GsSPRITE *sp;

    cur = -1;
    ret = 0;
    switch (D_80092148.state) {
    case 0:
        D_80092148.idx = 0;
        D_80092148.state = 1;
    case 1:
        h = D_800522AC[D_80092148.idx].h;
        scale = D_800522AC[D_80092148.idx].scale;
        yoff = 10 - (h - 4) / 2;
        if (gPadPaused == 0) {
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
        sp = &D_80092170[5];
        tp = func_80049900(0, 0, 0x2C0, 0x100);
        D_80092170[5].attribute = 0;
        sp->w = 0x40;
        sp->h = 0x18;
        sp->v = 0x70;
        sp->cx = 0x380;
        sp->cy = 0x1E9;
        sp->x = 0x28;
        sp->y = i * 24 + 0x38;
        sp->tpage = tp;
        sp->u = 0;
        sp->r = 0x80;
        sp->g = 0x80;
        sp->b = 0x80;
        sp->mx = 0;
        sp->my = 0;
        sp->scalex = 0x1000;
        sp->scaley = 0x1000;
        sp->rotate = 0;
        D_80092170[5].my = 12;
        D_80092170[5].scaley = scale;
        D_80092170[5].y += 12;
        func_80035610(sp, &D_8005AC58[D_800972FC], 1);
        u = D_8005228C[set][i * 2];
        v = D_8005228C[set][i * 2 + 1];
        tp = func_80049900(0, 0, 0x300, 0x100);
        D_80092170[5].attribute = 0;
        sp->x = 0x30;
        sp->w = 0x30;
        sp->tpage = tp;
        sp->cy = 0x1E4;
        sp->h = 0x10;
        sp->r = 0x80;
        sp->g = 0x80;
        sp->b = 0x80;
        sp->mx = 0;
        sp->my = 0;
        sp->scalex = 0x1000;
        sp->scaley = 0x1000;
        sp->rotate = 0;
        sp->y = i * 24 + 0x3C;
        sp->cx = 0x380;
        D_80092170[5].my = 8;
        D_80092170[5].scaley = scale;
        sp->u = u;
        sp->v = v;
        D_80092170[5].y += 8;
        func_80035610(sp, &D_8005AC58[D_800972FC], 1);
        if (cur == i) {
            D_800931F8[2].attribute = 0x40000000;
            D_800931F8[2].x = -0xA0;
            D_800931F8[2].y = -0x78;
            D_800931F8[2].w = 0x3C;
            D_800931F8[2].h = h - 4;
            D_800931F8[2].r = 0xFF;
            D_800931F8[2].g = 0;
            D_800931F8[2].b = 0;
        } else {
            D_800931F8[2].attribute = 0x40000000;
            D_800931F8[2].x = -0xA0;
            D_800931F8[2].y = -0x78;
            D_800931F8[2].w = 0x3C;
            D_800931F8[2].h = h - 4;
            D_800931F8[2].r = 0;
            D_800931F8[2].g = 0;
            D_800931F8[2].b = 0;
        }
        D_800931F8[2].x = 0x2A;
        D_800931F8[2].y = i * 24 + (yoff + 0x3A);
        func_80035360(&D_800931F8[2], &D_8005AC58[D_800972FC], 1);
    }
    D_80092150 = ret;
    return ret;
}
