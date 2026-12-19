#include "common.h"

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

extern s16 D_8008A952;
extern s32 D_8008A950;
extern s32 D_800C2708[];
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern u8 D_800884C0;
extern s32 D_80092138[];
extern s32 D_80092140;
extern u8 D_80084350[];
extern s32 D_80093858[];
extern u8 D_80093854;
extern s32 D_8008A948;
extern s32 D_8008A938;
extern s16 D_8008A756;
extern s32 D_8008A774;
extern Sprite D_80092170[];
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];

void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001AF98(void *, s32);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 mode, s16 id, s32 unused, s32 arg3);
void func_8001A938(void);
void func_8001A6DC(s32);
void func_8001A6A8(void);
s32 func_80017F34(s32);
void func_8001A9A0(void);
void func_8001A8E4(s32);
void func_80035610(Sprite *, S20 *, s32);

/* JP (JP disc) draws the title in two parts, places some parts at other
   points, waits 960 frames, not 900, and has a D_80084350 element of 0xD80
   bytes, not 0x1000. */
#ifdef VERSION_JP
#define FIGHTER_SIZE 0xD80
#define TITLE_WAIT 960
#define TITLE_Y0 0xA0
#define TITLE_V0 0x1E0
#define TITLE_Y1 0xB8
#else
#define FIGHTER_SIZE 0x1000
#define TITLE_WAIT 900
#define TITLE_Y0 0x98
#define TITLE_V0 0x1EA
#define TITLE_Y1 0xB0
#endif

/* US 0x8009E3A4 (JOB/DM.X) */
void func_8009E3A4(void) {
    s32 r;
    s32 t;
    s32 c;

    if (D_8008A952 != 0) {
        for (r = 9; r >= 0; r--) {
            D_800C2708[r] = 0;
        }
        for (r = 3; r >= 0; r--) {
            D_800C25A0[r] = 0;
        }
        D_800884C0 = 0;
#ifdef VERSION_JP
        func_8001AE4C(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        func_8001AE4C(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
#else
        func_8001AE4C(8, 1, 0x240, 0, 0x51000000, 0x20, 0x50, 0x100, 0x28, 0, 0, 0x2C0, 0x1F7);
#endif
        func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        D_80092138[0] = 0;
        D_80092138[1] = 1;
        D_80092138[2] = 1;
        func_8001AF98(D_80084350, FIGHTER_SIZE);
        func_8001AF98(D_80084350 + FIGHTER_SIZE, FIGHTER_SIZE);
        func_80014A68(0x10000, 0x20, 0x60000000, 3);
        func_8001A840(1, 0, 0x10E, 0x1E);
        func_8001A938();
        D_80093858[0] = 0;
        D_80093858[1] = 0;
#ifndef VERSION_JP
        /* JP does not clear D_8008A948. */
        D_8008A948 = 0;
#endif
        D_8008A952 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        D_800C2708[0] = 0;
        D_800C25A0[1]++;
    case 1:
        D_800C2708[0]++;
        if (D_8008A938 & 0x800) {
            func_8001A6DC(1);
            D_800C25A0[1]++;
        } else if (D_800C2708[0] >= TITLE_WAIT) {
            D_800C25A4 = 6;
        }
        break;
    case 2:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        func_8001A6A8();
        D_800C25A0[1]++;
    case 3:
        r = func_80017F34(0);
        if (D_8008A756 == 0 && r != 0) {
            if (r == 4) {
                D_80092140 = 0;
            } else {
                D_80092140 = 1;
            }
            D_800C25A4 = 100;
        }
        break;
    case 6:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 7:
        if (D_8008A756 == 0) {
            D_80093854 = (D_80093854 + 1) & 1;
            if (D_80093854 == 0) {
                D_800884C0 = 1;
                D_8008A950 = 0x10002;
                func_8001A9A0();
                func_8001A8E4(0);
            } else {
                D_800884C0 = 1;
                D_8008A950 = 0x10003;
            }
        }
        break;
    default:
        D_8008A950 = 0x10007;
        break;
    }
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x74, TITLE_Y0, 0x58, 0x18, 0, 0x80, 0x3A0, TITLE_V0);
    t = (D_8008A774 * 8) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    D_80092170[6].unk14 = c;
    D_80092170[6].unk15 = c;
    D_80092170[6].unk16 = c;
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0xC0, 0, 0x50, TITLE_Y1, 0xA0, 0x18, 0, 0xC0, 0x3B0, 0x1EF);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
#ifdef VERSION_JP
    func_80035610(&D_80092170[7], &D_8008A7D8[D_800972FC], 1);
#endif
    t = (D_8008A774 * 4) & 0xFF;
    if (t & 0x80) {
        c = 0x11F - t;
    } else {
        c = t + 0x20;
    }
    D_80092170[8].unk14 = c;
    D_80092170[8].unk15 = c;
    D_80092170[8].unk16 = c;
    func_80035610(&D_80092170[8], &D_8008A7D8[D_800972FC], 1);
    func_80035610(&D_80092170[9], &D_8008A7D8[D_800972FC], 1);
}
