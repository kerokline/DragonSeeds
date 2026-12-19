#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

typedef struct {
    s16 unk0;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Slot;

typedef struct {
    u8 pad0[0x24];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

#ifdef VERSION_JP
/* JP (JP disc) has 4-byte entries here, not 8. */
typedef struct {
    u8 unk0[4];
} S8;

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

extern Mode D_8008A950;
#else
typedef struct {
    u8 unk0[8];
} S8;

extern s16 D_8008A952;
extern s32 D_8008A950;
#endif
extern s32 D_8008A948;
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern s32 D_800C25A8;
extern s32 D_800C2588;
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s16 D_8008A756;
extern u8 D_800884C0;
extern s32 D_8008A780;
extern s32 D_8009385C;
extern s32 D_80093874;
extern S8 D_80086490[];
extern S8 D_80088690;
extern Rect16 D_800AFEFC[];
extern Rect16 D_800AFEE4[];
extern Slot D_8008D830[];
extern Sprite D_800921B8;
extern Sprite D_80092248;
extern Sprite D_800922B4;
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];

void func_80016AE0(s32 src, s32 dst, s32 arg2);
void func_8001AC08(s32 dst, s16 x, s16 y, s16 w, s16 h);
void func_80046C6C(s32);
void func_80037CF0(s32, void *);
void func_80018BBC(s32);
void func_800187F4(s32);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32);
void func_8001BF7C(s32, s32, s32);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(Sprite *, S20 *, s32);

#ifdef VERSION_JP
/* JP (JP disc) loads one image with fixed coordinates, reads other
   button bits, does not set D_8008A948, and draws a shorter menu with no
   extra panels. */
void func_8009F658(void) {
    s32 i;
    s32 sel;
    u8 *base;
    s16 info[16];

    if (D_8008A950.unk2 != 0) {
        base = (u8 *)0x80160000;
        i = ((s32 *)(base + 0x54))[0];
        func_80016AE0(i + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, 0x280, 0x100, 0x280, 0x1C0);
        func_80046C6C(0);
        func_80037CF0(0x80120004, info);
        D_8008D830[0].unk0 = info[0];
        D_8008D830[0].x = 0x280;
        D_8008D830[0].y = 0x100;
        D_8008D830[0].w = 0x280;
        D_8008D830[0].h = 0x1C0;
        D_800C25A0[1] = 0;
        D_800C25A0[2] = 0;
        D_800C2588 = 0;
        func_80018BBC(4);
        func_800187F4(0xB);
        D_8008A950.unk2 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 1:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    case 2:
        D_800C25A0[1]++;
    case 3:
        if (D_8008A938 & 0x20) {
            if (D_800C25A0[2] == 2) {
                func_8001A6DC(1);
            }
            D_800C25A0[1] = D_800C25A0[2] * 2 + 10;
        } else if (D_8008A938 & 0x40) {
            func_8001A6DC(4);
            D_800C25A4 = 14;
        } else if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            if (--D_800C25A0[2] < 0) {
                D_800C25A0[2] = 2;
            }
        } else if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            if (++D_800C25A0[2] >= 3) {
                D_800C25A0[2] = 0;
            }
        }
        break;
    case 10:
        D_80088690 = D_80086490[0];
        func_8001BF7C(0x80000000, 2, 0);
        D_800C25A0[1]++;
    case 11:
        func_8001BF7C(1, 2, 0);
        if (D_80093874 == 1) {
            D_80086490[0] = D_80088690;
            D_800C25A4 = 2;
        }
        break;
    case 12:
        D_80088690 = D_80086490[1];
        func_8001BF7C(0x80000000, 1, 0);
        D_800C25A0[1]++;
    case 13:
        func_8001BF7C(1, 1, 0);
        if (D_80093874 == 1) {
            D_80086490[1] = D_80088690;
            D_800C25A4 = 2;
        }
        break;
    case 14:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 15:
        if (D_8008A756 == 0) {
            D_800884C0 = 1;
            D_800C25A0[1]++;
        }
        break;
    default:
        D_8009385C = 1;
        D_8008A780 = 0x10002;
        *(s32 *)&D_8008A950 = 0;
        break;
    }
    if (D_800C25A0[1] < 4) {
        for (i = 0; i < 3; i++) {
            sel = i == D_800C25A0[2];
            if (i != 2) {
                func_8001AE4C(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, D_800AFEE4[i].x, D_800AFEE4[i].y, 0x280, sel + 0x1C0);
                func_80035610(&D_800921B8, &D_8008A7B0[D_800972FC], 0);
            }
            func_8001AE4C(2, 0, 0x280, 0x100, 0, 0x70, i * 0x30 + 0x40, 0x60, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1C0);
            func_80035610(&D_800921B8, &D_8008A7B0[D_800972FC], 0);
        }
    }
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
#else
/* US 0x8009F658 (JOB/DM.X) */
void func_8009F658(void) {
    s32 i;
    s32 sel;
    u8 *base;
    s32 k;
    s16 info[16];

    if (D_8008A952 != 0) {
        k = 0;
        base = (u8 *)0x80160000;
        for (; k < 3; k++) {
            i = ((s32 *)(base + 0x54))[k];
            func_80016AE0(i + (s32)base, 0x80120000, 0);
            func_8001AC08(0x80120000, D_800AFEFC[k].x, D_800AFEFC[k].y, D_800AFEFC[k].w, D_800AFEFC[k].h);
            func_80046C6C(0);
            func_80037CF0(0x80120004, info);
            D_8008D830[k].unk0 = info[0];
            D_8008D830[k].x = D_800AFEFC[k].x;
            D_8008D830[k].y = D_800AFEFC[k].y;
            D_8008D830[k].w = D_800AFEFC[k].w;
            D_8008D830[k].h = D_800AFEFC[k].h;
        }
        D_800C25A0[1] = 0;
        D_800C25A0[2] = 0;
        D_800C2588 = 0;
        func_80018BBC(4);
        func_800187F4(0xB);
        D_8008A952 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 1:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    case 2:
        D_8008A948 = 6;
        D_800C25A0[1]++;
    case 3:
        if (D_8008A938 & 0x40) {
            if (D_800C25A0[2] == 2) {
                func_8001A6DC(1);
            }
            D_800C25A0[1] = D_800C25A0[2] * 2 + 10;
        } else if (D_8008A938 & 0x10) {
            func_8001A6DC(4);
            D_800C25A4 = 14;
        } else if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            if (--D_800C25A0[2] < 0) {
                D_800C25A0[2] = 2;
            }
        } else if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            if (++D_800C25A0[2] >= 3) {
                D_800C25A0[2] = 0;
            }
        }
        break;
    case 10:
        D_8008A948 = 6;
        D_80088690 = D_80086490[0];
        func_8001BF7C(0x80000000, 2, 0);
        D_800C25A0[1]++;
    case 11:
        func_8001BF7C(1, 2, 0);
        if (D_80093874 == 1) {
            D_80086490[0] = D_80088690;
            D_800C25A4 = 2;
        }
        break;
    case 12:
        D_8008A948 = 7;
        D_80088690 = D_80086490[1];
        func_8001BF7C(0x80000000, 1, 0);
        D_800C25A0[1]++;
    case 13:
        func_8001BF7C(1, 1, 0);
        if (D_80093874 == 1) {
            D_80086490[1] = D_80088690;
            D_800C25A4 = 2;
        }
        break;
    case 14:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 15:
        if (D_8008A756 == 0) {
            D_800884C0 = 1;
            D_800C25A0[1]++;
        }
        break;
    default:
        D_8009385C = 1;
        D_8008A780 = 0x10002;
        D_8008A950 = 0;
        break;
    }
    if (D_800C25A4 < 4 || D_800C25A4 >= 14) {
        for (i = 0; i < 3; i++) {
            sel = i == D_800C25A8;
            if (i != 2) {
                func_8001AE4C(2, 0, 0x280, 0x100, 0, 0x7C, i * 0x30 + 0x30, 0x48, 0x10, D_800AFEE4[i].x, D_800AFEE4[i].y, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &D_8008A7B0[D_800972FC], 0);
                func_8001AE4C(2, 0, 0x280, 0x100, 0, 0x68, i * 0x30 + 0x40, 0x70, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &D_8008A7B0[D_800972FC], 0);
            } else {
                func_8001AE4C(2, 0, 0x280, 0x100, 0, 0x84, 0xA0, 0x38, 0x10, D_800AFEE4[i].w, D_800AFEE4[i].h, 0x280, sel + 0x1FA);
                func_80035610(&D_800921B8, &D_8008A7B0[D_800972FC], 0);
            }
        }
        func_8001AE4C(6, 0, 0x340, 0, 0, 0xE0, 0xAA, 0x38, 0x10, 0, 0xB0, 0x3A0, 0x1EB);
        func_80035610(&D_80092248, &D_8008A7B0[D_800972FC], 0);
        func_8001AE4C(6, 0, 0x340, 0, 0, 0xE0, 0xB8, 0x48, 0x28, 0x50, 0x98, 0x3A0, 0x1EB);
        func_80035610(&D_80092248, &D_8008A7B0[D_800972FC], 0);
    }
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(&D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
#endif
