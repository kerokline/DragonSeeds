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

typedef struct {
    u8 data[16];
} Obj16;

void func_8001E1E8(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void func_80035E30(GsSPRITE *sp, GsOT *ot, s32 pri);
void func_8001A6DC(s32 se);
void func_8001AF50(s32 ot, s32 code, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b);
void func_80035360(Obj16 *obj, GsOT *ot, s32 pri);
extern MenuState D_80093880;
extern s32 D_80093870;
extern s32 D_80093874;
extern s32 D_80093878;
extern void (*D_800938A0)(void);
extern u32 D_800938A4;
extern u32 D_800938A8;
extern s32 D_800938B0;
extern s32 D_800938B4;
extern u32 D_8008A938;
extern u32 D_8008A89C;
extern void (*D_80052388[])(void);
extern Obj16 D_800931F8[];
extern const SpriteRect D_800116D0[];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];

#ifdef VERSION_JP
/* JP 0x8001ACAC: a different menu. It keeps no second texture index, and
   it masks other buttons for each kind. It draws 16 sprites in a lower
   box, and it does not test the cancel buttons. */
void func_8001BF7C(s32 mode, s32 kind, s32 tex) {
    s32 i;

    D_80093870 = mode;
    D_80093878 = kind;
    D_800938B0 = tex;
    if (mode & 0x80000000) {
        D_80093870 = mode & 0xFF;
        D_80093874 = 0;
        D_80093880.unk0 = 0;
        if (D_80093878 < 3) {
            D_80093880.unk0 = 1;
        }
        D_80093880.flags = 0x80000000;
        func_8001A6DC(2);
    }
    D_800938A8 = D_8008A938;
    D_800938A4 = D_8008A89C;
    if (D_80093870 == 0) {
        D_800938A8 = 0;
        D_800938A4 = 0;
    }
    switch (D_80093878) {
    case 0:
    case 2:
        D_800938A8 &= 0xF7FF;
        D_800938A4 &= 0xF7FF;
        break;
    case 1:
        D_800938A8 &= 0xF7FFF7FF;
        D_800938A4 &= 0xF7FFF7FF;
        break;
    case 3:
        D_800938A8 = (u16)D_800938A8;
        D_800938A4 = (u16)D_800938A4;
        break;
    }
    func_8001AF50(D_800972FC, 0x60000000, -0x6F, -0x41, 0xDE, 0x8A, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], 3);
    for (i = 0; i < 16; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[0], 0, 0);
        D_80092170[0].x = D_800116D0[i].x;
        D_80092170[0].y = D_800116D0[i].y;
        D_80092170[0].w = D_800116D0[i].w;
        D_80092170[0].h = D_800116D0[i].h;
        D_80092170[0].u = D_800116D0[i].u;
        D_80092170[0].v = D_800116D0[i].v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
    }
    D_800938A0 = D_80052388[D_80093880.flags & 0xF];
    D_800938A0();
}
#else
/* US 0x8001BF7C */
void func_8001BF7C(s32 mode, s32 kind, s32 tex) {
    s32 i;

    D_80093870 = mode;
    D_80093878 = kind;
    D_800938B0 = tex;
    D_800938B4 = tex + 1;
    if (mode & 0x80000000) {
        D_80093870 = mode & 0xFF;
        D_80093874 = 0;
        D_80093880.unk0 = 0;
        D_80093880.flags = 0x80000000;
        func_8001A6DC(2);
        if (D_80093878 == 3) {
            D_80093880.sel = 0;
            D_80093880.flags = 0x80000001;
        }
        if (D_80093878 == 4) {
            D_80093880.sel = 0x10;
            D_80093880.flags = 0x80000001;
        }
    }
    D_800938A8 = D_8008A938;
    D_800938A4 = D_8008A89C;
    if (D_80093870 == 0) {
        D_800938A8 = 0;
        D_800938A4 = 0;
    }
    switch (D_80093878) {
    case 0:
    case 2:
    case 3:
    case 5:
        D_800938A8 = (u16)D_800938A8;
        D_800938A4 = (u16)D_800938A4;
        break;
    case 4:
        D_800938A8 &= 0xFFFF0000;
        D_800938A4 &= 0xFFFF0000;
        break;
    }
    func_8001AF50(D_800972FC, 0x60000000, -0x6F, -0x41, 0xDE, 0x92, 0x96, 0x32, 0);
    func_80035360(&D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], 3);
    for (i = 0; i < 18; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[0], 0, 0);
        D_80092170[0].x = D_800116D0[i].x;
        D_80092170[0].y = D_800116D0[i].y;
        D_80092170[0].w = D_800116D0[i].w;
        D_80092170[0].h = D_800116D0[i].h;
        D_80092170[0].u = D_800116D0[i].u;
        D_80092170[0].v = D_800116D0[i].v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
    }
    D_800938A0 = D_80052388[D_80093880.flags & 0xF];
    D_800938A0();
    if (D_800938A8 & 0x08000800) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
}
#endif
