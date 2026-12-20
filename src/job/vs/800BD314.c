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
#define BD314_SKIP_PAD (D_8008A89C & 0x800)
#else
#define BD314_SKIP_PAD (gPadPressed & 0x840)
#endif

/*
 * JP draws sprite 9 only. Its D_8009E404 table has two rows less
 * before these sprites, and sprite 9 starts at another x.
 */
#ifdef VERSION_JP
#define BD314_ROW 3
#define BD314_X9 -0x44
#else
#define BD314_ROW 5
#define BD314_X9 -8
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
extern s32 D_8008D610[];
extern s32 D_8008D664;
extern GsSPRITE D_80092170[];
extern s16 D_800972FC;
extern const Struct_8009E404 D_8009E404[];
extern s32 D_800C8E5C;
extern s32 D_800C8E60;
extern u8 D_800C8F14[][11];
extern Struct_800EC0C8 D_800EC0C8[];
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
extern s32 D_800EDBB8[];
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

/* US 0x800BD314 */
void func_800BD314(void) {
    RECT rect;
    s32 i;
    s32 n;
    s32 hi;
    s32 mode;
    s32 flags;

    hi = 0x80000000;
    if (D_8008D610[21] & 0x80000000) {
        D_8008D610[21] &= 0x7FFFFFFF;
        D_8008D610[20] = 0;
        D_8008D610[24] = 0x14A;
        if (D_800EDC00 & 0x4000) {
            if (D_800EEE1C > 0) {
                D_8008D610[21] = hi;
#ifndef VERSION_JP
                D_80092170[8].attribute = hi;
#endif
                D_80092170[9].attribute = hi;
            } else {
                func_800C4680(1, 8);
                D_800EF0E8 = D_800C8F14[D_800EE5B8[1].unk38][D_800EE5B8[1].unk3C] + 1;
                D_800EDBE0.unk0 = 0xC0;
                D_800EDBE0.unk2 = 0x780;
                func_8001E1E8(3, &D_80092170[9], 0, 0);
#ifndef VERSION_JP
                D_80092170[8].attribute = hi;
#endif
                D_80092170[9].attribute = hi;
                D_8008A998.unk18[1] = 1;
                D_800EF894 = D_800C8E60;
                if (D_800EDB68[0][D_800EDB78] != 5) {
                    for (n = 3; n >= 0; n--) {
                        D_800EC0C8[n].unk2 = 0;
                    }
                }
            }
        } else {
#ifndef VERSION_JP
            func_8001E1E8(3, &D_80092170[8], 0, 0);
#endif
            func_8001E1E8(3, &D_80092170[9], 0, 0);
            n = BD314_ROW;
            mode = 0x20001;
            D_80092170[9].x = BD314_X9;
            if (D_800EEDF8[0] > 0) {
                D_800EF0E8 = 8;
                D_8008D610[24] = 0x14A;
                if (D_800EDC00 & 0x8000) {
                    n = BD314_ROW + 2;
#ifdef VERSION_JP
                    D_80092170[9].x = -0x4C;
                    mode = 0x40001;
#else
                    mode = 0x40001;
                    D_80092170[8].attribute = hi;
                    D_80092170[9].x = -0x4C;
#endif
                }
            } else {
                func_800C4680(0, 8);
                D_800EF0E8 = D_800C8F14[D_800EE5B8[0].unk38][D_800EE5B8[0].unk3C];
                D_800EF890 = D_800C8E5C;
            }
            D_800EDBE0.unk0 = 0xC0;
            D_800EDBE0.unk2 = 0x80;
#ifndef VERSION_JP
            if (n == 5) {
                D_80092170[8].x = -0x68;
                D_80092170[8].y = D_8009E404[0].unk2;
                D_80092170[8].w = D_8009E404[0].unk4;
                D_80092170[8].h = D_8009E404[0].unk6;
                D_80092170[8].u += D_8009E404[0].unk8;
                D_80092170[8].v += D_8009E404[0].unkA;
            }
#endif
            D_80092170[9].y = D_8009E404[n].unk2;
            D_80092170[9].w = D_8009E404[n].unk4;
            D_80092170[9].h = D_8009E404[n].unk6;
            D_80092170[9].u += D_8009E404[n].unk8;
            D_80092170[9].v += D_8009E404[n].unkA;
            func_8001A938();
            func_80018CC4(mode);
            D_8008A998.unk18[0] = 1;
            if (D_800EDB68[1][D_800EDB78] != 5) {
                for (n = 3; n >= 0; n--) {
                    D_800EC0C8[n].unk0 = 0;
                }
            }
        }
        D_800EDB40 = 0;
        D_8008A998.unk28 = D_800EEDF8[6];
        D_8008A998.unk2C = D_800EEDF8[3];
        D_8008A998.unk30 = D_800EEDF8[4];
    }
    if (D_80084340[1] == 1) {
#ifndef VERSION_JP
        func_80035E30(&D_80092170[8], &D_8005AC58[D_800972FC], 1);
#endif
        func_80035E30(&D_80092170[9], &D_8005AC58[D_800972FC], 1);
    }
    i = ++D_8008D610[20];
    flags = D_800EDC00;
    if (flags & 0x4000) {
        if (i >= D_800EDBD4 + 40) {
            D_8008D610[21] = 0x80000000;
        }
        if (i >= 10 && BD314_SKIP_PAD) {
            D_800EDC00 = flags | 0x02000000;
            D_800EDB1C = -1;
            D_800EDB7C[0] = -1;
            D_800EDB7C[1] = -1;
            for (n = 0; n < 6; n++) {
                D_800EC0C8[n].unk0 = 0;
                D_800EC0C8[n].unk2 = 0;
            }
            D_8008D664 = 0x80000000;
            D_800EDBB8[6] = D_800EDBB8[7] - 1;
        }
    } else if (D_80084340[1] == 1) {
        if (i >= 10) {
            if (BD314_SKIP_PAD || i >= D_8008D610[24]) {
                D_800EE5B8[0].unk34 = -1;
                D_800EE5B8[1].unk34 = -1;
                func_80014A68(0x10001, 0x20, 0x60000000, 0);
                D_800EDC00 |= 0x80000;
            }
            if (((D_800EDC00 & 0x80000) && D_8008A756 == 0) || D_8008D610[20] >= D_8008D610[24] + 10) {
                D_800EDC00 &= ~0x80000;
                D_80084344 = -1;
                goto end;
            }
        }
    } else if (i >= D_800EDBC0 + 10) {
        D_800EDB40 = 0;
        D_800EF0E8 = 0x11;
        D_800EDBE0.unk0 = 0x20;
        D_800EDBE0.unk2 = 0x780;
        D_800EDC00 = flags & ~0x80;
        D_800EDC00 &= ~2;
        if (i == 0x14A) {
            rect.x = 0;
            rect.y = 0;
            rect.w = 0x140;
            rect.h = 0xF0;
            func_80046FD8(&rect, 0x1C0, 0);
            D_80084340[2] = -1;
        end:
            func_8001A938();
            D_800EDBA8[0].unk0 = -1;
            D_800EDBA8[1].unk0 = -1;
        }
    }
}
