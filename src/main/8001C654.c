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
    s16 x, y;
    u16 w, h;
    u8 u, pad9;
    u8 v, padB;
} SpriteRect;

typedef struct {
    s32 unk0;
    s32 flags;
    s32 cursor;
    s32 sel;
} MenuState;

void func_8001E1E8(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void func_80035E30(GsSPRITE *sp, GsOT *ot, s32 pri);
void func_8001A6DC(s32 se);
extern MenuState D_80093880;
extern s32 D_800938B0;
extern const SpriteRect D_80011838[];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A8;
extern s32 D_80093874;

/* JP 0x8001B2A4 draws five items, not seven, at another place, and reads
 * other buttons. */
#ifdef VERSION_JP
#define C654_X0 -12
#define C654_ITEMS 5
#define C654_CURSOR 2
#else
#define C654_X0 -40
#define C654_ITEMS 7
#define C654_CURSOR 3
#endif

/* US 0x8001C654 */
void func_8001C654(void) {
    s32 i;
    s32 j;

    if (D_80093880.flags < 0) {
        D_80093880.flags &= 0x7FFFFFFF;
        D_80093880.cursor = 1;
    }
    func_8001E1E8(D_800938B0, &D_80092170[0], 0, 0);
    D_80092170[0].x = C654_X0;
    D_80092170[0].y = -56;
    D_80092170[0].w = 24;
    D_80092170[0].h = 16;
    D_80092170[0].u = 0xD0;
    D_80092170[0].v = 16;
    D_80092170[0].cy++;
    if (D_80093880.sel != 0) {
        D_80092170[0].u = 0xE8;
    }
    func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
    for (i = 0, j = 1; i < C654_ITEMS; i++, j++) {
        func_8001E1E8(D_800938B0, &D_80092170[j], 0, 0);
        D_80092170[j].x = D_80011838[i].x;
        D_80092170[j].y = D_80011838[i].y;
        D_80092170[j].w = D_80011838[i].w;
        D_80092170[j].h = D_80011838[i].h;
        D_80092170[j].u = D_80011838[i].u;
        D_80092170[j].v = D_80011838[i].v;
#ifndef VERSION_JP
        if (i >= 4) {
            D_80092170[j].cy += 2;
        }
#endif
        func_80035E30(&D_80092170[j], &D_8005AC58[D_800972FC], 2);
    }
    D_80092170[D_80093880.cursor + C654_CURSOR].cy += 1;
    func_80035E30(&D_80092170[D_80093880.cursor + C654_CURSOR], &D_8005AC58[D_800972FC], 1);
    if (D_800938A8 & ((0x1000 << D_80093880.sel) | (0x4000 << D_80093880.sel))) {
        func_8001A6DC(0);
        D_80093880.cursor ^= 1;
    }
#ifdef VERSION_JP
    if (D_800938A8 & (0x20 << D_80093880.sel)) {
        if (D_80093880.cursor == 0) {
            D_80093874 = 2;
            if (D_80093880.sel > 0) {
                D_80093874 = 3;
            }
        } else {
            D_80093880.flags = 0x80000000;
            func_8001A6DC(4);
        }
    }
    if (D_800938A8 & (0x800 << D_80093880.sel)) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
    if (D_800938A8 & (0x40 << D_80093880.sel)) {
        func_8001A6DC(4);
        D_80093880.flags = 0x80000000;
    }
#else
    if (D_800938A8 & (0x40 << D_80093880.sel)) {
        func_8001A6DC(1);
        if (D_80093880.cursor == 0) {
            D_80093874 = 2;
            if (D_80093880.sel > 0) {
                D_80093874 = 3;
            }
        } else {
            D_80093874 = 1;
        }
    }
    if (D_800938A8 & (0x10 << D_80093880.sel)) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
#endif
}
