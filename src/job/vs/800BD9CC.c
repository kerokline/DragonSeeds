#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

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
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
    u8 pad38[0x8];
} Struct_800EE5B8;

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
    s32 unk54;
} Struct_8008D610;

typedef struct {
    u8 pad0[0x14];
} Struct_8005AC58;

void func_800C4680(s32 arg0, s32 arg1);
void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_8001A938();
void func_80018CC4(s32 arg0);
void func_80035E30(GsSPRITE *arg0, Struct_8005AC58 *arg1, s32 arg2);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

extern Struct_8008D610 D_8008D610;
extern s16 D_800EDB7C;
extern GsSPRITE D_80092290[];

typedef struct {
    u8 pad0[0x120];
    GsSPRITE spr[2];
} Struct_80092170;

/* The code addresses the sprites from a base 0x120 bytes below D_80092290. */
#define D_80092170 (*(Struct_80092170 *)((u8 *)D_80092290 - 0x120))
extern const s16 D_8009E404[];
extern s32 D_800EF0E8;
extern s32 D_800EDB40;
extern s16 D_800EDBE2;
extern s32 D_8008A9B0;
extern GsCOORDINATE2 D_80091DF8[];
extern Struct_800EDBB8 D_800EDBB8[];
extern s32 D_800EF890[];
extern s32 D_800C8E6C;
extern s16 D_800972FC;
extern Struct_8005AC58 D_8005AC58[];
extern s32 gPadPressed;
extern s32 D_8008A89C;

/* The buttons that skip the screen. */
#ifdef VERSION_JP
#define BD9CC_SKIP_PAD (D_8008A89C & 0x800)
#else
#define BD9CC_SKIP_PAD (gPadPressed & 0x840)
#endif
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDC00;
extern s16 D_8008A756;
extern s32 D_8008D660;
extern s16 D_80084344;
extern s32 D_800EDBA8[];

/* US 0x800BD9CC */
void func_800BD9CC(void) {
    s32 n;

    if (D_8008D610.unk54 < 0) {
        D_8008D610.unk54 &= 0x7FFFFFFF;
        D_8008D610.unk50 = 0;
        func_800C4680(0, 9);
        D_800EDB7C = -0x7FFD;
#ifdef VERSION_JP
        func_8001E1E8(3, &D_80092170.spr[1], 0, 0);
        D_80092170.spr[1].x = -0x30;
        D_80092170.spr[1].y = D_8009E404[13];
        D_80092170.spr[1].w = D_8009E404[14];
        D_80092170.spr[1].h = D_8009E404[15];
        D_80092170.spr[1].u += D_8009E404[16];
        D_80092170.spr[1].v += D_8009E404[17];
#else
        func_8001E1E8(3, &D_80092170.spr[0], 0, 0);
        D_80092170.spr[0].x = -0x60;
        D_80092170.spr[0].y = D_8009E404[1];
        D_80092170.spr[0].w = D_8009E404[2];
        D_80092170.spr[0].h = D_8009E404[3];
        D_80092170.spr[0].u += D_8009E404[4];
        D_80092170.spr[0].v += D_8009E404[5];
        func_8001E1E8(3, &D_80092170.spr[1], 0, 0);
        D_80092170.spr[1].x = 0;
        D_80092170.spr[1].y = D_8009E404[7];
        D_80092170.spr[1].w = D_8009E404[8];
        D_80092170.spr[1].h = D_8009E404[9];
        D_80092170.spr[1].u += D_8009E404[10];
        D_80092170.spr[1].v += D_8009E404[11];
#endif
        func_8001A938();
        func_80018CC4(0x10001);
        D_800EF0E8 = 0x10;
        D_800EDB40 = 5;
        D_800EDBE2 = 0x200;
        D_8008A9B0 = 0;
        D_80091DF8[0].t[2] -= D_80091DF8[5].t[2];
    }
    if (D_800EDBB8[0].unk0 == 9 && D_800EDBB8[0].unk4 == 0x13) {
        D_800EF890[0] = D_800C8E6C;
    }
#ifndef VERSION_JP
    func_80035E30(&D_80092290[0], &D_8005AC58[D_800972FC], 1);
#endif
    func_80035E30(&D_80092290[1], &D_8005AC58[D_800972FC], 1);
    n = ++D_8008D610.unk50;
    if (n >= 10) {
        if (BD9CC_SKIP_PAD || n >= 0x1CC) {
            D_800EE5B8[0].unk34 = -1;
            D_800EE5B8[1].unk34 = -1;
            func_80014A68(0x10001, 0x20, 0x60000000, 0);
            D_800EDC00 |= 0x80000;
        }
        if (((D_800EDC00 & 0x80000) && D_8008A756 == 0) || D_8008D660 >= 0x1D6) {
            D_800EDC00 &= ~0x80000;
            D_80084344 = -1;
            func_8001A938();
            D_800EDBA8[0] = -1;
            D_800EDBA8[2] = -1;
        }
    }
}
