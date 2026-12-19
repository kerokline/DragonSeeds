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
#ifdef VERSION_JP
extern const SpriteRect D_800117C0[2][6];
#else
extern const SpriteRect D_800117C0[];
#endif
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A8;
extern s32 D_80093874;
extern s32 D_80093878;

#ifdef VERSION_JP
/* JP 0x8001AF44: a different main menu. It has 3 items (2 when
   D_80093878 < 3), other flag values and other buttons. */
void func_8001C25C(void) {
    s32 i;
    s32 row;

    i = 0;
    row = 0;
    if (D_80093878 < 3) {
        i = 2;
        row = 1;
    }
    for (; i < 6; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_800117C0[row][i].x;
        D_80092170[i].y = D_800117C0[row][i].y;
        D_80092170[i].w = D_800117C0[row][i].w;
        D_80092170[i].h = D_800117C0[row][i].h;
        D_80092170[i].u = D_800117C0[row][i].u;
        D_80092170[i].v = D_800117C0[row][i].v;
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 2);
    }
    if (D_800938A8 & 0x10001000) {
        D_80093880.unk0--;
        func_8001A6DC(0);
        if (D_80093880.unk0 < 0) {
            D_80093880.unk0 = 2;
        }
        if (D_80093878 < 3 && D_80093880.unk0 == 0) {
            D_80093880.unk0 = 2;
        }
    }
    if (D_800938A8 & 0x40004000) {
        D_80093880.unk0++;
        func_8001A6DC(0);
        if (D_80093880.unk0 >= 3) {
            D_80093880.unk0 = 0;
        }
        if (D_80093878 < 3 && D_80093880.unk0 == 0) {
            D_80093880.unk0 = 1;
        }
    }
    D_80092170[D_80093880.unk0 + 1].cy += 1;
    func_80035E30(&D_80092170[D_80093880.unk0 + 1], &D_8005AC58[D_800972FC], 1);
    if (D_800938A8 & 0x200020) {
        func_8001A6DC(1);
        switch (D_80093880.unk0) {
        case 0:
            D_80093880.flags = 0x80000001;
            D_80093880.sel = 0;
            if (D_800938A8 == 0x200000) {
                D_80093880.sel = 0x10;
            }
            break;
        case 1:
            D_80093880.flags = 0x80000002;
            break;
        case 2:
            D_80093880.flags = 0x80000003;
            break;
        }
    }
    if (D_800938A8 & 0x8400840) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
}
#else
/* US 0x8001C25C */
void func_8001C25C(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_800117C0[i].x;
        D_80092170[i].y = D_800117C0[i].y;
        D_80092170[i].w = D_800117C0[i].w;
        D_80092170[i].h = D_800117C0[i].h;
        D_80092170[i].u = D_800117C0[i].u;
        D_80092170[i].v = D_800117C0[i].v;
        if (i >= 7) {
            D_80092170[i].cy += 2;
        }
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 2);
    }
    if (D_800938A8 & 0x10001000) {
        D_80093880.unk0--;
        func_8001A6DC(0);
        D_80093880.unk0 &= 3;
    }
    if (D_800938A8 & 0x40004000) {
        D_80093880.unk0++;
        func_8001A6DC(0);
        D_80093880.unk0 &= 3;
    }
    i = D_80093880.unk0;
    switch (i) {
    case 0:
        D_80092170[1].cy += 1;
        func_80035E30(&D_80092170[1], &D_8005AC58[D_800972FC], 1);
        if (D_80093878 < 3) {
            D_80092170[0].cy += 1;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        }
        break;
    case 1:
    case 2:
        i *= 2;
        D_80092170[i].cy += 1;
        D_80092170[i + 1].cy += 1;
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 1);
        func_80035E30(&D_80092170[i + 1], &D_8005AC58[D_800972FC], 1);
        break;
    case 3:
        D_80092170[6].cy += 1;
        func_80035E30(&D_80092170[6], &D_8005AC58[D_800972FC], 1);
        break;
    }
    if (D_800938A8 & 0x400040) {
        func_8001A6DC(1);
        switch (D_80093880.unk0) {
        case 0:
            if (D_80093878 == 1) {
                D_80093880.flags = 0x80000003;
            } else {
                D_80093880.cursor = 0;
                D_80093880.flags = 0x80000004;
                D_80093880.sel = 0;
            }
            break;
        case 1:
            D_80093880.flags = 0x80000002;
            break;
        case 2:
            D_80093880.flags = 0x80000005;
            break;
        case 3:
            D_80093874 = 1;
            break;
        }
    }
    if (D_800938A8 & 0x100010) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
}
#endif
