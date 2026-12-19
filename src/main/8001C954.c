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
extern MenuState D_80093880;
extern s32 D_800938B0;
extern const SpriteRect D_8001188C[];
extern const SpriteRect D_8001191C[][6];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern GsOT D_8005AC58[];
extern u32 D_800938A8;
extern s32 D_80093874;
extern s32 D_80093878;
extern u8 D_80088690[];

/* JP 0x8001B5B8 draws eight sprites in the first loop, not twelve, has
 * four menu lines, not five, and reads other buttons. */
#ifdef VERSION_JP
#define C954_FIRST 8
#define C954_SP 8
#define C954_ROW 3
/* The Cygnus compiler adds the offset of v[3] and v[4] to the base before
 * the index only when the C does it first. */
#define C954_V3(i) (&D_80093880.v[3])[i]
#define C954_V4(i) (&D_80093880.v[4])[i]
#else
#define C954_FIRST 9
#define C954_SP 9
#define C954_ROW 4
#define C954_V3(i) D_80093880.v[(i) + 3]
#define C954_V4(i) D_80093880.v[(i) + 4]
#endif

/* US 0x8001C954 */
void func_8001C954(void) {
    s32 i;

    if (D_80093880.v[1] < 0) {
        D_80093880.v[1] &= 0x7FFFFFFF;
        D_80093880.v[2] = 0;
        D_80093880.v[3] = D_80088690[0] & 1;
        D_80093880.v[4] = (D_80088690[0] >> 4) & 1;
        D_80093880.v[5] = D_80088690[1];
        D_80093880.v[6] = D_80088690[2];
        D_80093880.v[7] = D_80088690[3];
    }
    for (i = 0; i < C954_FIRST; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[i], 0, 0);
        D_80092170[i].x = D_8001188C[i].x;
        D_80092170[i].y = D_8001188C[i].y;
        D_80092170[i].w = D_8001188C[i].w;
        D_80092170[i].h = D_8001188C[i].h;
        D_80092170[i].u = D_8001188C[i].u;
        D_80092170[i].v = D_8001188C[i].v;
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
    for (i = 9; i < 12; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[9], 0, 0);
        D_80092170[9].x = D_8001188C[i].x;
        D_80092170[9].y = D_8001188C[i].y;
        D_80092170[9].w = D_8001188C[i].w;
        D_80092170[9].h = D_8001188C[i].h;
        D_80092170[9].u = D_8001188C[i].u;
        D_80092170[9].v = D_8001188C[i].v;
        D_80092170[9].cy += 2;
        func_80035E30(&D_80092170[9], &D_8005AC58[D_800972FC], 2);
    }
#endif
    if (D_800938A8 & 0x10001000) {
        D_80093880.v[2]--;
        func_8001A6DC(0);
#ifdef VERSION_JP
        if (D_80093878 == 2 && D_80093880.v[2] == 2) {
#else
        if ((D_80093878 == 2 || D_80093878 == 5) && D_80093880.v[2] == 2) {
#endif
            D_80093880.v[2] = 1;
        }
        if (D_80093880.v[2] < 0) {
            D_80093880.v[2] = C954_ROW;
        }
    }
    if (D_800938A8 & 0x40004000) {
        D_80093880.v[2]++;
        func_8001A6DC(0);
#ifdef VERSION_JP
        if (D_80093878 == 2 && D_80093880.v[2] == 2) {
#else
        if ((D_80093878 == 2 || D_80093878 == 5) && D_80093880.v[2] == 2) {
#endif
            D_80093880.v[2] = 3;
        }
        if (D_80093880.v[2] > C954_ROW) {
            D_80093880.v[2] = 0;
        }
    }
    switch (D_80093880.v[2]) {
    case 0:
        D_80092170[C954_ROW - 2].cy++;
        func_80035E30(&D_80092170[C954_ROW - 2], &D_8005AC58[D_800972FC], 1);
        D_80092170[C954_ROW - 1].cy++;
        func_80035E30(&D_80092170[C954_ROW - 1], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0xA000) {
            D_80093880.v[3] ^= 1;
            func_8001A6DC(1);
        }
        if (D_80093878 == 1 || D_80093878 == 4) {
            D_80092170[C954_ROW].cy++;
            func_80035E30(&D_80092170[C954_ROW], &D_8005AC58[D_800972FC], 1);
            if (D_800938A8 & 0xA0000000) {
                D_80093880.v[4] ^= 1;
                func_8001A6DC(1);
            }
        }
        break;
    case 1:
    case 2:
        D_80092170[D_80093880.v[2] + C954_ROW].cy++;
        func_80035E30(&D_80092170[D_80093880.v[2] + C954_ROW], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0x80008000) {
            C954_V4(D_80093880.v[2])--;
            C954_V4(D_80093880.v[2]) &= 3;
            func_8001A6DC(1);
        }
        if (D_800938A8 & 0x20002000) {
            C954_V4(D_80093880.v[2])++;
            C954_V4(D_80093880.v[2]) &= 3;
            func_8001A6DC(1);
        }
        break;
    case 3:
        D_80092170[7].cy++;
        func_80035E30(&D_80092170[7], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0xA000A000) {
            D_80093880.v[7] ^= 1;
            func_8001A6DC(1);
        }
        break;
#ifndef VERSION_JP
    case 4:
        D_80092170[8].cy++;
        func_80035E30(&D_80092170[8], &D_8005AC58[D_800972FC], 1);
        if (D_800938A8 & 0x400040) {
            func_8001A6DC(1);
            D_80093874 = 1;
        }
        break;
#endif
    }
    for (i = 0; i < 5; i++) {
        func_8001E1E8(D_800938B0, &D_80092170[C954_SP], 0, 0);
        D_80092170[C954_SP].x = D_8001191C[i][C954_V3(i)].x;
        D_80092170[C954_SP].y = D_8001191C[i][0].y;
        D_80092170[C954_SP].w = D_8001191C[i][C954_V3(i)].w;
        D_80092170[C954_SP].h = D_8001191C[i][0].h;
        D_80092170[C954_SP].u = D_8001191C[i][C954_V3(i)].u;
        D_80092170[C954_SP].v = D_8001191C[i][C954_V3(i)].v;
        func_80035E30(&D_80092170[C954_SP], &D_8005AC58[D_800972FC], 1);
    }
    {
    u8 t = D_80093880.v[3] | (D_80093880.v[4] << 4);
    D_80088690[0] = t;
    }
    D_80088690[1] = D_80093880.v[5];
    D_80088690[2] = D_80093880.v[6];
    D_80088690[3] = D_80093880.v[7];
#ifdef VERSION_JP
    if (D_800938A8 & 0x08000800) {
        func_8001A6DC(4);
        D_80093874 = 1;
    }
    if (D_800938A8 & 0x400040) {
#else
    if (D_800938A8 & 0x100010) {
#endif
        D_80093880.v[1] = 0x80000000;
        func_8001A6DC(4);
    }
}
