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
extern const SpriteRect D_80011A9C[];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A8;
extern s32 D_80093874;

/* US 0x8001D180 */
void func_8001D180(void) {
    s32 i;

    if (D_80093880.flags < 0) {
        D_80093880.flags &= 0x7FFFFFFF;
        D_80093880.cursor = 0;
    }
    for (i = 0; i < 8; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_80011A9C[i].x;
        D_80092170[i].y = D_80011A9C[i].y;
        D_80092170[i].w = D_80011A9C[i].w;
        D_80092170[i].h = D_80011A9C[i].h;
        D_80092170[i].u = D_80011A9C[i].u;
        D_80092170[i].v = D_80011A9C[i].v;
        if (i < 2) {
            D_80092170[i].cy++;
        }
        if (i >= 5) {
            D_80092170[i].cy += 2;
        }
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 2);
    }
    D_80092170[D_80093880.cursor + 2].cy += 1;
    func_80035E30(&D_80092170[D_80093880.cursor + 2], &D_8005AC58[D_800972FC], 1);
    if (D_800938A8 & 0x400040) {
        func_8001A6DC(1);
        switch (D_80093880.cursor) {
        case 0:
        case 1:
            D_80093880.sel = D_80093880.cursor;
            D_80093880.flags = 0x80000004;
            break;
        case 2:
            D_80093874 = 1;
            break;
        }
    }
    if (D_800938A8 & 0x10001000) {
        D_80093880.cursor--;
        func_8001A6DC(0);
        if (D_80093880.cursor < 0) {
            D_80093880.cursor = 2;
        }
    }
    if (D_800938A8 & 0x40004000) {
        D_80093880.cursor++;
        func_8001A6DC(0);
        if (D_80093880.cursor >= 3) {
            D_80093880.cursor = 0;
        }
    }
    if (D_800938A8 & 0x100010) {
        D_80093880.flags = 0x80000000;
        func_8001A6DC(4);
    }
}
