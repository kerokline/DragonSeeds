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
    s32 v[8];
} MenuState;

void func_8001E1E8(s32 idx, GsSPRITE *sp, s32 trans, s32 rate);
void func_80035E30(GsSPRITE *sp, GsOT *ot, s32 pri);
void func_8001A6DC(s32 se);
void func_8001A7B8(s32 arg);
void func_80019060(void);
void func_8001AA58(void);
void func_8001A7F0(s32 arg);
void func_8001A938(void);
void func_8001A9A0(void);
extern MenuState D_80093880;
extern s32 D_800938B0;
extern const SpriteRect D_80011B98[];
extern const SpriteRect D_80011C28[];
extern const SpriteRect D_80011C40[];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A4;
extern u32 D_800938A8;
extern s32 D_80093874;
extern s32 D_80093878;
extern u8 D_8008A718[];

/* JP 0x8001BCA8 draws eight sprites first, not twelve, has three menu
 * lines, not four, and reads other buttons. */
#ifdef VERSION_JP
#define D990_ROW 2
#define D990_LAST 5
/* The Cygnus compiler adds the offset of v[2] to the base before the index
 * only when the C does it first. */
#define D990_V2(i) (&D_80093880.v[2])[i]
#define D990_V3(i) (&D_80093880.v[3])[i]
#else
#define D990_ROW 3
#define D990_LAST 6
#define D990_V2(i) D_80093880.v[(i) + 2]
#define D990_V3(i) D_80093880.v[(i) + 3]
#endif

/* US 0x8001D990 */
void func_8001D990(void) {
    s32 i;
    s32 j;

    if (D_80093880.v[1] < 0) {
        D_80093880.v[1] &= 0x7FFFFFFF;
        D_80093880.v[2] = 0;
        D_80093880.v[3] = D_8008A718[1];
        D_80093880.v[4] = D_8008A718[2];
        if (D_80093878 > 0) {
            if (D_80093878 < 3) {
                func_8001A7B8(0);
            } else if (D_80093878 < D990_LAST) {
                func_80019060();
            }
        }
    }
    for (i = 0; i < 8; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_80011B98[i].x;
        D_80092170[i].y = D_80011B98[i].y;
        D_80092170[i].w = D_80011B98[i].w;
        D_80092170[i].h = D_80011B98[i].h;
        D_80092170[i].u = D_80011B98[i].u;
        D_80092170[i].v = D_80011B98[i].v;
#ifdef VERSION_JP
        if (i == 0) {
#else
        if (i < 2) {
#endif
            D_80092170[i].cy++;
        }
        func_80035E30(&D_80092170[i], &D_8005AC58[D_800972FC], 2);
    }
#ifndef VERSION_JP
    for (i = 8; i < 12; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[9], 0, 0);
        D_80092170[9].x = D_80011B98[i].x;
        D_80092170[9].y = D_80011B98[i].y;
        D_80092170[9].w = D_80011B98[i].w;
        D_80092170[9].h = D_80011B98[i].h;
        D_80092170[9].u = D_80011B98[i].u;
        D_80092170[9].v = D_80011B98[i].v;
        D_80092170[9].cy += 2;
        func_80035E30(&D_80092170[9], &D_8005AC58[D_800972FC], 2);
    }
#endif
    if (D_800938A8 & 0x10001000) {
        D_80093880.v[2]--;
        func_8001A6DC(0);
#ifdef VERSION_JP
        if (D_80093880.v[2] < 0) {
            D_80093880.v[2] = 2;
        }
#else
        D_80093880.v[2] &= 3;
#endif
    }
    if (D_800938A8 & 0x40004000) {
        D_80093880.v[2]++;
        func_8001A6DC(0);
#ifdef VERSION_JP
        if (D_80093880.v[2] >= 3) {
            D_80093880.v[2] = 0;
        }
#else
        D_80093880.v[2] &= 3;
#endif
    }
    switch (D_80093880.v[2]) {
    case 0:
        D_80092170[D990_ROW - 1].cy++;
        func_80035E30(&D_80092170[D990_ROW - 1], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0xA000A000) {
            D_8008A718[3] ^= 1;
            func_8001AA58();
            func_8001A6DC(1);
        }
        break;
    case 1:
    case 2:
#ifdef VERSION_JP
        /* REFACTOR(layout): a shift, not "* 2", keeps the two shifts of
         * the Cygnus multiply by 72 */
        D_80092170[D_80093880.v[2] << 1].cy++;
        j = D_80093880.v[2] << 1;
        func_80035E30(&D_80092170[j], &D_8005AC58[D_800972FC], 1);
#else
        D_80092170[D_80093880.v[2] * 2 + 1].cy++;
        j = D_80093880.v[2] * 2;
        func_80035E30(&D_80092170[j + 1], &D_8005AC58[D_800972FC], 1);
#endif
        if (D_800938A4 & 0x80008000) {
            D990_V2(D_80093880.v[2])--;
            if (D990_V2(D_80093880.v[2]) < 0) {
                D990_V2(D_80093880.v[2]) = 0;
            }
        }
        if (D_800938A4 & 0x20002000) {
            D990_V2(D_80093880.v[2])++;
            if (D990_V2(D_80093880.v[2]) >= 0x80) {
                D990_V2(D_80093880.v[2]) = 0x7F;
            }
        }
        if (D_800938A4 & 0x40004) {
            D990_V2(D_80093880.v[2]) -= 2;
            if (D990_V2(D_80093880.v[2]) < 0) {
                D990_V2(D_80093880.v[2]) = 0;
            }
        }
        if (D_800938A4 & 0x80008) {
            D990_V2(D_80093880.v[2]) += 2;
            if (D990_V2(D_80093880.v[2]) >= 0x80) {
                D990_V2(D_80093880.v[2]) = 0x7F;
            }
        }
        break;
#ifndef VERSION_JP
    case 3:
        D_80092170[7].cy++;
        func_80035E30(&D_80092170[7], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            func_8001A6DC(1);
            D_80093874 = 1;
            if (D_80093878 > 0) {
                if (D_80093878 < 3) {
                    func_8001A7F0(0);
                } else if (D_80093878 < 5) {
                    func_8001A938();
                }
            }
        }
        break;
#endif
    }
    i = 0;
    D_8008A718[1] = D_80093880.v[3];
    D_8008A718[2] = D_80093880.v[4];
    func_8001A9A0();
    func_8001E1E8(D_800938B0, &D_80092170[5], 0, 0);
    D_80092170[5].x = D_80011C28[D_8008A718[3]].x;
    D_80092170[5].y = D_80011C28[D_8008A718[3]].y;
    D_80092170[5].w = D_80011C28[D_8008A718[3]].w;
    D_80092170[5].h = D_80011C28[D_8008A718[3]].h;
    D_80092170[5].u = D_80011C28[D_8008A718[3]].u;
    D_80092170[5].v = D_80011C28[D_8008A718[3]].v;
    func_80035E30(&D_80092170[5], &D_8005AC58[D_800972FC], 1);
    for (j = 6; i < 2; i++, j++) {
        func_8001E1E8(D_800938B0, &D_80092170[j], 0, 0);
        D_80092170[j].x = D_80011C40[i].x;
        D_80092170[j].y = D_80011C40[i].y;
        D_80092170[j].w = D990_V3(i) + 8;
        D_80092170[j].h = D_80011C40[i].h;
        D_80092170[j].u = D_80011C40[i].u;
        D_80092170[j].v = D_80011C40[i].v;
        func_80035E30(&D_80092170[j], &D_8005AC58[D_800972FC], 1);
    }
    if (D_800938A8 & 0x200020) {
        func_8001A6DC(1);
    }
#ifdef VERSION_JP
    if (D_800938A8 & 0x08000800) {
        func_8001A6DC(4);
        D_80093874 = 4;
    }
    if (D_800938A8 & 0x400040) {
#else
    if (D_800938A8 & 0x100010) {
#endif
        D_80093880.v[1] = 0x80000000;
        func_8001A6DC(4);
        if (D_80093878 > 0) {
            if (D_80093878 < 3) {
                func_8001A7F0(0);
            } else if (D_80093878 < 5) {
                func_8001A938();
            }
        }
    }
}
