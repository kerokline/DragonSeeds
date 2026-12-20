#include "common.h"

/* A PsyQ GsSPRITE (libgs.h layout). */
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    u8 pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u8 pad9;
    u8 unkA;
    u8 padB;
} Struct_8009E404;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EDBE0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_800EC0C8;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    u8 unk0[0x14];
} Struct_8005AC58;

typedef struct {
    s16 x, y, w, h;
} RECT;

void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80018CC4(s32 arg0);
void func_8001A938(void);
void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void func_80046FD8(RECT *arg0, s32 arg1, s32 arg2);
void func_800C4680(s32 arg0, s32 arg1);

extern Struct_8005AC58 D_8005AC58[];
extern s16 D_80084340[];
extern s16 D_80084344;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern s32 D_8008A89C;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BE254_SKIP_PAD (D_8008A89C & 0x08000800)
#else
#define BE254_SKIP_PAD (gPadPressed & 0x08400840)
#endif

/* The first D_8009E404 row of these sprites. The JP table has two rows less before it. */
#ifdef VERSION_JP
#define BE254_ROW 0
#else
#define BE254_ROW 2
#endif
typedef struct {
    s32 unk0[6];
    s32 unk18[2];
    s32 unk20[2];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_8008A998;

extern Struct_8008A998 D_8008A998;
extern s32 D_8008A9B0;
extern s32 D_8008A9B4;
extern s32 D_8008D610[];
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern const Struct_8009E404 D_8009E404[];
extern s32 D_800C8E5C[];
extern s32 D_800C8E60;
extern u8 D_800C8F14[][11];
extern s16 D_800EC0C8[][2];
extern s32 D_800EDB1C;
extern s32 D_800EDB40;
typedef struct {
    s32 unk0[2];
    s32 unk8[2];
} Struct_800EDB68;

extern s32 D_800EDB68[][2];
extern s32 D_800EDB78;
extern s16 D_800EDB7C[];
extern Struct_800EDBA8 D_800EDBA8[];
extern s32 D_800EDBC0;
extern s32 D_800EDBD4;
extern Struct_800EDBE0 D_800EDBE0;
extern s32 D_800EDC00;
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EEDF8[];
extern s32 D_800EEE1C;
extern s32 D_800EF0E8;
extern s32 D_800EF890;
extern s32 D_800EF894;

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

extern GsCOORDINATE2 D_80091DF8[];
extern s32 D_800C8E6C[];
extern s16 D_800EDBE2;
extern Struct_800EDBB8 D_800EDBB8[];


/* US 0x800BE254 */
void func_800BE254(void) {
    s32 n;
    s32 k;
    GsSPRITE *sp;
    s32 hi;

    hi = 0x80000000;

    if (D_8008D610[21] & hi) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[22] = 0;
        D_8008D610[20] = 0;
    }
    n = D_8008D610[22] & 0xFFFF;

    switch (n) {
    case 0:
        if (!(D_8008D610[22] & hi)) {
            D_8008D610[22] |= 0x80000000;
            if (D_800EDC00 & 0x4000) {
                if (D_800EEE1C > 0) {
                    D_8008D610[22] = 1;
                    D_8008D610[23] = 1;
                } else {
                    func_800C4680(1, 8);
                    D_8008D610[23] = 1;
                    D_800EDBE0.unk0 = 0xC0;
                    D_800EDBE0.unk2 = 0x780;
                    D_800EDB40 = 0;
                    D_800EF894 = D_800C8E60;
                    D_800EF0E8 = D_800C8F14[D_800EE5B8[1].unk38][D_800EE5B8[1].unk3C] + 1;
                }
            } else if (D_800EEDF8[0] > 0) {
                D_8008D610[22] = 1;
                D_8008D610[23] = 0;
            } else {
                func_800C4680(0, 8);
                D_800EDBE0.unk0 = 0xC0;
                D_800EDBE0.unk2 = 0x80;
                D_800EDB40 = 0;
                D_8008D610[23] = 0;
                D_800EF890 = D_800C8E5C[0];
                D_800EF0E8 = D_800C8F14[D_800EE5B8[0].unk38][D_800EE5B8[0].unk3C];
            }
            D_8008A998.unk18[D_8008D610[23]] = 1;
            D_8008A998.unk18[D_8008D610[23] ^ 1] = 0;
            D_8008A998.unk34 = D_800EEDF8[0];
            D_8008A998.unk38 = D_800EEDF8[9];
            if (D_800EDB68[1][D_800EDB78] != 5) {
                for (n = 0; n < 4; n++) {
                    D_800EC0C8[n][D_8008D610[23]] = 0;
                }
            }
        }
        if (D_8008D610[20] >= 10 && BE254_SKIP_PAD) {
            D_8008D610[22] = 1;
            D_800EDB1C = -1;
            D_8008D610[20] = 0;
            D_800EDBB8[D_8008D610[23]].unk4 = D_800EDBB8[D_8008D610[23]].unk8 - 1;
            D_800EDC00 |= 0x02000000;
            D_800EDB7C[0] = -1;
            D_800EDB7C[1] = -1;
            for (n = 0; n < 6; n++) {
                D_800EC0C8[n][0] = 0;
                D_800EC0C8[n][1] = 0;
            }
            D_800EDBA8[0].unk0 = -1;
            D_800EDBA8[1].unk0 = -1;
        }
        if (D_8008D610[20] >= D_800EDBB8[D_8008D610[23]].unk8 + 40) {
            D_8008D610[22] = 1;
            D_8008D610[20] = 0;
            D_800EDBA8[0].unk0 = -1;
            D_800EDBA8[1].unk0 = -1;
        }
        break;
    case 1:
        if (!(D_8008D610[22] & hi)) {
            D_8008D610[22] |= 0x80000000;
            if (D_800EDC00 & 0x4000) {
                func_800C4680(0, 9);
                n = BE254_ROW;
                D_800EF0E8 = 0x10;
                D_800EDB40 = 5;
                D_8008D610[23] = 0;
                D_800EDBE2 = 0x200;
                D_80091DF8[0].t[2] -= D_80091DF8[5].t[2];
            } else {
                func_800C4680(1, 9);
                n = BE254_ROW + 1;
                D_800EF0E8 = 0xF;
                D_800EDB40 = 5;
                D_8008D610[23] = 1;
                D_800EDBE2 = 0x600;
                D_80091DF8[1].t[2] += D_80091DF8[4].t[2];
            }
            D_800EDB7C[n] = -0x7FFD;
            for (k = 8; k < 10; k++) {
                func_8001E1E8(3, &D_80092170[k], 0, 0);
                D_80092170[k].x = D_8009E404[n].unk0;
                D_80092170[k].y = D_8009E404[n].unk2;
                D_80092170[k].w = D_8009E404[n].unk4;
                D_80092170[k].h = D_8009E404[n].unk6;
                D_80092170[k].u += D_8009E404[n].unk8;
                D_80092170[k].v += D_8009E404[n].unkA;
                n = BE254_ROW + 2;
            }
            func_8001A938();
            func_80018CC4(0x10001);
        }
        if (D_800EDBB8[D_8008D610[23]].unk0 == 9 && D_800EDBB8[D_8008D610[23]].unk4 == 0x13) {
            (&D_800EF890)[D_8008D610[23]] = D_800C8E6C[D_8008D610[23]];
        }
        func_80035E30(&D_80092170[8], &D_8005AC58[D_800972FC], 1);
        func_80035E30(&D_80092170[9], &D_8005AC58[D_800972FC], 1);
        if (D_8008D610[20] >= 10) {
            if (BE254_SKIP_PAD || D_8008D610[20] >= 0x1CD) {
                D_800EE5B8[0].unk34 = -1;
                D_800EE5B8[1].unk34 = -1;
                func_80014A68(0x10001, 0x20, 0x60000000, 0);
                D_800EDC00 |= 0x80000;
            }
            if (((D_800EDC00 & 0x80000) && D_8008A756 == 0) || D_8008D610[20] >= 0x1D7) {
                D_800EDC00 &= ~0x80000;
                D_80084344 = -1;
                func_8001A938();
                D_800EDBA8[0].unk0 = -1;
                D_800EDBA8[1].unk0 = -1;
            }
        }
        break;
    }
    D_8008D610[20]++;
}
