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
    s32 mode;
} MenuState;

void func_8001E1E8(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void func_80035E30(GsSPRITE *sp, GsOT *ot, s32 pri);
void func_8001A6DC(s32 se);
extern MenuState D_80093880;
extern s32 D_800938B0;
extern const SpriteRect D_80011AFC[];
extern const SpriteRect D_80011B68[];
extern const SpriteRect D_80011B80[];
typedef struct {
    u8 pad[4];
    u8 tex[4];
} Player;

extern Player D_80088690;
extern s32 D_800938B4;
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A8;
extern s32 D_80093874;
extern s32 D_80093878;

/* US 0x8001D454 */
void func_8001D454(void) {
    s32 i;
    s32 sel;
    u32 v;
    s32 m;

    if (D_80093880.flags < 0) {
        D_80093880.flags &= 0x7FFFFFFF;
        D_80093880.mode = 0;
    }
    sel = D_80093880.sel;
    for (i = 0; i < 9; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_80011AFC[i].x;
        D_80092170[i].y = D_80011AFC[i].y;
        D_80092170[i].w = D_80011AFC[i].w;
        D_80092170[i].h = D_80011AFC[i].h;
        D_80092170[i].u = D_80011AFC[i].u;
        D_80092170[i].v = D_80011AFC[i].v;
        if (i < 2) {
            D_80092170[i].cy++;
        }
        if (i >= 6) {
            D_80092170[i].cy += 2;
        }
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 2);
    }
    func_8001E1E8(D_800938B0, &D_80092170[0], 0, 0);
    D_80092170[0].x = D_80011B68[sel].x;
    D_80092170[0].y = D_80011B68[sel].y;
    D_80092170[0].w = D_80011B68[sel].w;
    D_80092170[0].h = D_80011B68[sel].h;
    D_80092170[0].u = D_80011B68[sel].u;
    D_80092170[0].v = D_80011B68[sel].v;
    D_80092170[0].cy++;
    func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
    func_8001E1E8(D_800938B0, &D_80092170[0], 0, 0);
    D_80092170[0].x = -24;
    D_80092170[0].y = -41;
    D_80092170[0].w = 16;
    D_80092170[0].h = 16;
    D_80092170[0].u = D_80088690.tex[sel] << 4;
    D_80092170[0].v = 0xE0;
    func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
    if (D_800938A8 & 0x50005000) {
        func_8001A6DC(0);
        D_80093880.mode ^= 1;
    }
    m = D_80093880.mode;
    switch (m) {
    case 0:
        D_80092170[0].cy += 1;
        D_80092170[2].cy += 1;
        D_80092170[3].cy += 1;
        D_80092170[4].cy += 1;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        func_80035E30(&D_80092170[2], &D_8005AC58[D_800972FC], 1);
        func_80035E30(&D_80092170[3], &D_8005AC58[D_800972FC], 1);
        func_80035E30(&D_80092170[4], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0x80008000) {
            func_8001A6DC(1);
            D_80088690.tex[sel] = (D_80088690.tex[sel] - 1) & 3;
        }
        if (D_800938A8 & 0x20002000) {
            func_8001A6DC(1);
            D_80088690.tex[sel] = (D_80088690.tex[sel] + 1) & 3;
        }
        break;
    case 1:
        D_80092170[5].cy += 1;
        func_80035E30(&D_80092170[5], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            func_8001A6DC(1);
            D_80093874 = m;
        }
        break;
    }
    i = D_80088690.tex[sel] >= 2;
    v = D_80088690.tex[sel] & 1;
    func_8001E1E8(D_800938B4 + i, &D_80092170[0], 0, 0);
    D_80092170[0].x = D_80011B80[v].x;
    D_80092170[0].y = D_80011B80[v].y;
    D_80092170[0].w = D_80011B80[v].w;
    D_80092170[0].h = D_80011B80[v].h;
    D_80092170[0].u += D_80011B80[v].u;
    D_80092170[0].v += D_80011B80[v].v;
    func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
    if (D_800938A8 & 0x100010) {
        func_8001A6DC(4);
        if (D_80093878 == 1) {
            D_80093880.flags = 3;
        } else {
            D_80093880.flags = 0x80000000;
        }
    }
}
