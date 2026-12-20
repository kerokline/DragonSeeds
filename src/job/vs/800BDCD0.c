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
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x14];
    s32 unk34;
    s32 unk38;
} Struct_8008A998;

typedef struct {
    s32 unk0;
    u8 pad4[0x1C];
    s32 unk20;
} Struct_800EEDF8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

typedef struct {
    s16 unk0;
    u16 unk2;
} Struct_800EDBE0;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_800EDBA8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

/* JP: the table has two rows (0x18 bytes) less before this sprite. */
typedef struct {
#ifdef VERSION_JP
    u8 pad0[0x30];
#else
    u8 pad0[0x48];
#endif
    u16 unk48;
    u16 unk4A;
    u16 unk4C;
    u16 unk4E;
    u16 unk50;
    u16 unk52;
} Struct_8009E404;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x4C];
    s32 unk70;
    u8 pad74[0xEC];
    s32 unk160;
    u8 pad164[0x4C];
    s32 unk1B0;
} Struct_80091DF8;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80018CC4(s32 arg0);
void func_8001A938();
void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void func_800C4680(s32 arg0, s32 arg1);

extern s32 D_8008D610[];
extern Struct_8008A998 D_8008A998;
extern Struct_800EEDF8 D_800EEDF8[];
extern s32 D_800EF0E8;
extern s32 D_800EDB40;
extern s32 D_800EDB88[];
extern Struct_800EDBE0 D_800EDBE0;
extern GsSPRITE D_80092170[];
extern Struct_800EE5B8 D_800EE5B8[];
extern const Struct_8009E404 D_8009E404;
extern Struct_80091DF8 D_80091DF8;
extern Struct_8005AC58 D_8005AC58[];
extern s16 D_800972FC;
extern s32 gPadPressed;
extern s32 D_8008A89C;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BDCD0_SKIP_PAD (D_8008A89C & 0x08000800)
#else
#define BDCD0_SKIP_PAD (gPadPressed & 0x08400840)
#endif
extern s32 D_800EDC00;
extern s16 D_8008A756;
extern s32 D_8008D660;
extern s16 D_80084344;
extern Struct_800EDBA8 D_800EDBA8[];
extern s16 D_800EC0C8[][2];
extern s16 D_800EDB7C[];
extern s16 D_800EDB7E;
#ifdef VERSION_JP
extern u8 D_800C8F14[][11];
#else
extern u8 D_800C8F14[];
#endif
extern u16 D_800C8F84[];
extern s32 D_800EF890[];
extern s32 D_800C8E5C[];
extern s32 D_800EDB1C;
extern Struct_800EDBB8 D_800EDBB8[];

/* US 0x800BDCD0 */
void func_800BDCD0(void) {
    s32 i;
    s32 j;
    s32 k;
    Struct_800EE5B8 *e;
    s32 hb;

    hb = 0x80000000;
    if (D_8008D610[21] < 0) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[22] = 0;
        D_8008D610[20] = 0;
        D_8008A998.unk18 = 2;
        D_8008A998.unk1C = 2;
        D_8008A998.unk34 = D_800EEDF8[0].unk0;
        D_8008A998.unk38 = D_800EEDF8[1].unk0;
    }
    j = D_8008D610[22] & 0xFFFF;
    switch (j) {
    case 0:
        if (!(D_8008D610[22] & hb)) {
            if (D_800EEDF8[0].unk0 > 0) {
                D_8008D610[22] = 1;
            } else {
                D_8008D610[22] |= hb;
                D_8008D610[23] = 0;
                if (D_800EEDF8[0].unk20 < D_800EEDF8[1].unk20) {
                    D_8008D610[23] = 1;
                    D_800EDB7E = -1;
                    for (i = 5; i >= 0; i--) {
                        D_800EC0C8[i][1] = 0;
                    }
                } else {
                    D_800EDB7C[0] = -1;
                    for (i = 5; i >= 0; i--) {
                        D_800EC0C8[i][0] = 0;
                    }
                }
                D_800EDB40 = 0;
#ifdef VERSION_JP
                D_800EF0E8 = D_800C8F14[D_800EE5B8[D_8008D610[23]].unk38][D_800EE5B8[D_8008D610[23]].unk3C] + D_8008D610[23];
#else
                D_800EF0E8 = D_800C8F14[D_800EE5B8[D_8008D610[23]].unk3C + D_800EE5B8[D_8008D610[23]].unk38 * 11] + D_8008D610[23];
#endif
                D_800EDBE0.unk0 = 0xC0;
                D_800EDBE0.unk2 = D_800C8F84[D_8008D610[23]];
                func_800C4680(D_8008D610[23], 8);
                D_800EF890[D_8008D610[23]] = D_800C8E5C[D_8008D610[23]];
            }
        }
        if (D_8008D610[20] >= 5 && BDCD0_SKIP_PAD) {
            func_800C4680(D_8008D610[23] ^ 1, 8);
            D_8008D610[22] = 1;
            D_800EDB1C = -1;
            D_800EDB7C[0] = -1;
            D_800EDB7C[1] = -1;
            D_800EDBA8[0].unk0 = -1;
            D_800EDBA8[1].unk0 = -1;
            D_800EDBB8[0].unk4 = D_800EDBB8[0].unk8 - 1;
            D_800EDBB8[1].unk4 = D_800EDBB8[1].unk8 - 1;
            D_800EDC00 |= 0x2000000;
            for (j = 0; j < 6; j++) {
                D_800EC0C8[j][0] = 0;
                D_800EC0C8[j][1] = 0;
            }
        }
        if (D_8008D610[20] >= D_800EDBB8[D_8008D610[23]].unk8 + 40) {
            D_8008D610[22] = 1;
            func_800C4680(D_8008D610[23] ^ 1, 8);
            D_800EDBB8[D_8008D610[23] ^ 1].unk4 = D_800EDBB8[D_8008D610[23] ^ 1].unk8 - 1;
        }
        break;
    case 1:
        if (!(D_8008D610[22] & hb)) {
            D_8008D610[22] |= hb;
            D_800EF0E8 = 7;
            D_800EDB40 = 0;
            D_8008D610[20] = 0;
            D_800EDB88[0] = 5000;
            D_800EDBE0.unk0 = 0x78;
            D_800EDBE0.unk2 = 0x400;
            func_8001E1E8(3, &D_80092170[9], 0, 0);
            D_800EE5B8[0].unk34 = -1;
            D_800EE5B8[1].unk34 = -1;
            D_80092170[9].x = D_8009E404.unk48;
            D_80092170[9].y = D_8009E404.unk4A;
            D_80092170[9].w = D_8009E404.unk4C;
            D_80092170[9].h = D_8009E404.unk4E;
            D_80092170[9].u += D_8009E404.unk50;
            D_80092170[9].v += D_8009E404.unk52;
            D_80091DF8.unk20 -= D_80091DF8.unk160;
            D_80091DF8.unk70 += D_80091DF8.unk1B0;
            func_8001A938();
            func_80018CC4(0x40001);
        }
        func_80035E30(&D_80092170[9], &D_8005AC58[D_800972FC], 1);
        if ((D_8008D610[20] >= 5 && BDCD0_SKIP_PAD) || D_8008D610[20] >= 301) {
            func_80014A68(0x10001, 0x20, 0x60000000, 0);
            D_800EDC00 |= 0x80000;
        }
        if (((D_800EDC00 & 0x80000) && D_8008A756 == 0) || D_8008D660 >= 0x137) {
            D_800EDC00 &= ~0x80000;
            D_80084344 = -1;
            func_8001A938();
            D_800EDBA8[0].unk0 = -1;
            D_800EDBA8[1].unk0 = -1;
        }
        break;
    }
    D_8008D610[20]++;
}
