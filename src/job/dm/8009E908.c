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

/* The JP entries of D_80086490 are 4 bytes. */
#ifdef VERSION_JP
typedef struct {
    u8 unk0[4];
} S8;
#else
typedef struct {
    u8 unk0[8];
} S8;
#endif

extern s16 D_8008A952;
extern s32 D_8008A950;
extern s32 D_8008A948;
extern s32 D_800C2708[];
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern s32 D_800C2548;
extern s32 D_800C2650;
extern s32 D_80092138[];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s16 D_8008A756;
#ifdef VERSION_JP
extern u8 D_800AFE08[][3];
#else
extern u8 D_800AFE08[];
#endif
extern u8 D_800AFDD0[];
extern u8 D_800884C0;
extern s32 D_8008A780;
extern s32 D_800AFCAC;
extern s32 D_800AFCB0;
extern s32 D_800AFCB4;
extern S8 D_80086490[];
extern S8 D_80088690;
extern Sprite D_80092170[];
extern Sprite D_80092248;
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];

void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001A840(s32 mode, s16 id, s32 unused, s32 arg3);
void func_8001A938(void);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A7F0(s32);
void func_8001A6DC(s32);
void func_8009F30C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x8009E908 (JOB/DM.X) */
#ifdef VERSION_JP
/* JP 0x8009CFF4: an older menu. It has no D_800C2650 and no D_8008A948,
   eight choices, and a third fixed box that is drawn from the table. */
void func_8009E908(void) {
    s32 i;
    s32 sel;
    u8 *p;
    Sprite *spr;

    if (D_8008A952 != 0) {
        for (i = 9; i >= 0; i--) {
            D_800C2708[i] = 0;
        }
        for (i = 3; i >= 0; i--) {
            D_800C25A0[i] = 0;
        }
        func_8001AE4C(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        func_8001AE4C(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
        func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        func_8001A840(1, 0, 0x10E, 0x1E);
        func_8001A938();
        D_8008A952 = 0;
    }
    D_800C2548++;
    if (D_800C2548 >= 14) {
        D_800C2548 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        D_800C2708[0] = D_80092138[1];
        D_800C2708[1] = D_80092138[2];
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
        goto wait;
    case 2:
        D_800C25A0[1]++;
    case 3:
        if (D_8008A938 & 0x820) {
            func_8001A7F0(0);
            func_8001A6DC(1);
            func_80014A68(0x10001, 0x20, 0x60000000, 0);
            D_800C25A0[1]++;
        } else if ((D_8008A940 & 0x8000) && D_800C2708[0] > 0) {
            func_8001A6DC(0);
            D_800C2708[0]--;
        } else if ((D_8008A940 & 0x2000) && D_800C2708[0] < 2) {
            func_8001A6DC(0);
            D_800C2708[0]++;
        } else if (D_8008A940 & 0x1000) {
            sel = D_800AFE08[D_800C2708[1]][D_800C2708[0]];
            if (sel == 2 || sel == 3) {
                func_8001A6DC(0);
                D_800C2708[0] = 1;
                D_800C2708[1] = 1;
            } else if (D_800C2708[1] > 0) {
                func_8001A6DC(0);
                D_800C2708[1]--;
            }
        } else if (D_8008A940 & 0x4000) {
            sel = D_800AFE08[D_800C2708[1]][D_800C2708[0]];
            if (sel == 2 || sel == 3) {
                func_8001A6DC(0);
                D_800C2708[0] = 1;
                D_800C2708[1] = 2;
            } else if (D_800C2708[1] < 3) {
                func_8001A6DC(0);
                D_800C2708[1]++;
            }
        }
        break;
    case 4:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 1:
    case 5:
    wait:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    default:
        sel = D_800AFE08[D_800C2708[1]][D_800C2708[0]];
        D_80092138[1] = D_800C2708[0];
        D_80092138[2] = D_800C2708[1];
        D_80092138[0] = sel;
        switch (sel) {
        case 0:
            D_8008A950 = 0x10008;
            break;
        case 1:
            D_8008A950 = 0x10009;
            break;
        case 2:
            D_80088690 = D_80086490[1];
            D_800884C0 = 1;
            D_8008A780 = D_800AFCAC;
            break;
        case 3:
            D_80088690 = D_80086490[1];
            D_800884C0 = 1;
            D_8008A780 = D_800AFCB0;
            break;
        case 4:
            D_800884C0 = 1;
            D_8008A780 = D_800AFCB4;
            break;
        case 5:
            D_8008A950 = 0x1000A;
            break;
        case 6:
            D_8008A950 = 0x1000D;
            break;
        case 7:
            D_8008A950 = 0x1000B;
            break;
        default:
            D_8008A950 = 0x1000C;
            break;
        }
        break;
    }
    i = 0;
    spr = D_80092170;
    p = D_800AFDD0;
    sel = D_800AFE08[D_800C2708[1]][D_800C2708[0]];
loop:
    if (i == sel) {
        func_8009F30C(1, p[0], p[1], p[6]);
    } else {
        func_8009F30C(0, p[0], p[1], p[6]);
    }
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, p[0], p[1], p[2], p[3], p[4], p[5], 0x3A0, 0x1E0);
    if (i == sel) {
        spr[6].unk16 = 0xA0;
        spr[6].unk15 = 0xA0;
        spr[6].unk14 = 0xA0;
    } else {
        spr[6].unk16 = 0x30;
        spr[6].unk15 = 0x30;
        spr[6].unk14 = 0x30;
    }
    func_80035610(&D_80092248, &D_8008A7B0[D_800972FC], 0);
    /* REFACTOR(count): two steps give p one more reference, so it outranks i in global allocation */
    p += 4;
    p += 4;
    i++;
    if (i < 6) {
        goto loop;
    }
    func_8001AE4C(6, 0, 0x340, 0, 0, D_800AFDD0[0x20], D_800AFDD0[0x21], D_800AFDD0[0x22], D_800AFDD0[0x23], D_800AFDD0[0x24], D_800AFDD0[0x25], 0x3A0, 0x1E0);
    D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x40;
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, D_800AFDD0[0x28], D_800AFDD0[0x29], D_800AFDD0[0x2A], D_800AFDD0[0x2B], D_800AFDD0[0x2C], D_800AFDD0[0x2D], 0x3A0, 0x1E0);
    D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x40;
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8009F30C(0, D_800AFDD0[0x30], D_800AFDD0[0x31], D_800AFDD0[0x36]);
    func_8001AE4C(6, 0, 0x340, 0, 0, D_800AFDD0[0x30], D_800AFDD0[0x31], D_800AFDD0[0x32], D_800AFDD0[0x33], D_800AFDD0[0x34], D_800AFDD0[0x35], 0x3A0, 0x1E0);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_80035610(&D_80092170[9], &D_8008A7D8[D_800972FC], 1);
}
#else
void func_8009E908(void) {
    s32 i;
    s32 sel;
    u8 *p;
    Sprite *spr;
    s32 c;

    if (D_8008A952 != 0) {
        for (i = 9; i >= 0; i--) {
            D_800C2708[i] = 0;
        }
        for (i = 3; i >= 0; i--) {
            D_800C25A0[i] = 0;
        }
        func_8001AE4C(7, 1, 0x240, 0, 0x51000000, 0x20, 0x6C, 0x100, 0x1C, 0, 0x34, 0x2C0, 0x1F7);
        func_8001AE4C(8, 1, 0x240, 0, 0x51000000, 0x20, 0x38, 0x100, 0x34, 0, 0, 0x2C0, 0x1F7);
        func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        func_8001A840(1, 0, 0x10E, 0x1E);
        func_8001A938();
        D_800C2650 = 0;
        D_8008A948 = 5;
        D_8008A952 = 0;
    }
    D_800C2548++;
    if (D_800C2548 >= 14) {
        D_800C2548 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        D_800C2708[0] = D_80092138[1];
        D_800C2708[1] = D_80092138[2];
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
        goto wait;
    case 2:
        D_800C25A0[1]++;
    case 3:
        if (D_8008A938 & 0x840) {
            func_8001A7F0(0);
            func_8001A6DC(1);
            func_80014A68(0x10001, 0x20, 0x60000000, 0);
            D_800C2650 = 0;
            D_800C25A0[1]++;
        } else if (D_8008A938 & 0x10) {
            D_800C2650 = 1;
            D_800C25A0[1]++;
        } else if ((D_8008A940 & 0x8000) && D_800C2708[0] > 0) {
            func_8001A6DC(0);
            D_800C2708[0]--;
        } else if ((D_8008A940 & 0x2000) && D_800C2708[0] < 2) {
            func_8001A6DC(0);
            D_800C2708[0]++;
        } else if (D_8008A940 & 0x1000) {
            sel = D_800AFE08[D_800C2708[0] + D_800C2708[1] * 3];
            if (sel == 2 || sel == 3) {
                func_8001A6DC(0);
                D_800C2708[0] = 1;
                D_800C2708[1] = 1;
            } else if (D_800C2708[1] > 0) {
                func_8001A6DC(0);
                D_800C2708[1]--;
            }
        } else if (D_8008A940 & 0x4000) {
            sel = D_800AFE08[D_800C2708[0] + D_800C2708[1] * 3];
            if (sel == 2 || sel == 3) {
                func_8001A6DC(0);
                D_800C2708[0] = 1;
                D_800C2708[1] = 2;
            } else if (D_800C2708[1] < 3) {
                func_8001A6DC(0);
                D_800C2708[1]++;
            }
        }
        break;
    case 4:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 1:
    case 5:
    wait:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    default:
        sel = 100;
        if (D_800C2650 == 0) {
            sel = D_800AFE08[D_800C2708[0] + D_800C2708[1] * 3];
            D_80092138[1] = D_800C2708[0];
            D_80092138[2] = D_800C2708[1];
            D_80092138[0] = sel;
        }
        switch (sel) {
        case 0:
            D_8008A948 = 1;
            D_8008A950 = 0x10008;
            break;
        case 1:
            D_8008A948 = 1;
            D_8008A950 = 0x10009;
            break;
        case 2:
            D_8008A948 = 2;
            D_80088690 = D_80086490[1];
            D_800884C0 = 1;
            D_8008A780 = D_800AFCAC;
            break;
        case 3:
            D_8008A948 = 3;
            D_80088690 = D_80086490[1];
            D_800884C0 = 1;
            D_8008A780 = D_800AFCB0;
            break;
        case 4:
            D_8008A948 = 4;
            D_800884C0 = 1;
            D_8008A780 = D_800AFCB4;
            break;
        case 5:
            D_8008A948 = 6;
            D_8008A950 = 0x1000A;
            break;
        case 6:
            D_8008A948 = 0;
            D_8008A950 = 0x1000D;
            break;
        case 7:
            D_8008A948 = 0;
            D_8008A950 = 0x1000B;
            break;
        case 8:
            D_8008A948 = 0;
            D_8008A950 = 0x1000C;
            break;
        default:
            D_8008A948 = 0;
            D_8008A950 = 0x10006;
            break;
        }
        break;
    }
    i = 0;
    spr = D_80092170;
    p = D_800AFDD0;
    sel = D_800AFE08[D_800C2708[0] + D_800C2708[1] * 3];
loop:
    if (i == sel) {
        func_8009F30C(1, p[0], p[1], p[6]);
    } else {
        func_8009F30C(0, p[0], p[1], p[6]);
    }
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, p[0], p[1], p[2], p[3], p[4], p[5], 0x3A0, 0x1E0);
    if (i == sel) {
        spr[6].unk16 = 0xA0;
        spr[6].unk15 = 0xA0;
        spr[6].unk14 = 0xA0;
    } else {
        spr[6].unk16 = 0x30;
        spr[6].unk15 = 0x30;
        spr[6].unk14 = 0x30;
    }
    func_80035610(&D_80092248, &D_8008A7B0[D_800972FC], 0);
    /* REFACTOR(count): two steps give p one more reference, so it outranks i in global allocation */
    p += 4;
    p += 4;
    i++;
    if (i < 6) {
        goto loop;
    }
    func_8001AE4C(6, 0, 0x340, 0, 0, D_800AFDD0[0x20], D_800AFDD0[0x21], D_800AFDD0[0x22], D_800AFDD0[0x23], D_800AFDD0[0x24], D_800AFDD0[0x25], 0x3A0, 0x1E0);
    D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x40;
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, D_800AFDD0[0x28], D_800AFDD0[0x29], D_800AFDD0[0x2A], D_800AFDD0[0x2B], D_800AFDD0[0x2C], D_800AFDD0[0x2D], 0x3A0, 0x1E0);
    D_80092170[6].unk14 = D_80092170[6].unk15 = D_80092170[6].unk16 = 0x40;
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, 0x28, 0xD0, 0x38, 0x10, 0, 0xB0, 0x3A0, 0x1EB);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(6, 0, 0x340, 0, 0, 0xE0, 0xB8, 0x48, 0x28, 0x50, 0x98, 0x3A0, 0x1EB);
    func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
    func_80035610(&D_80092170[9], &D_8008A7D8[D_800972FC], 1);
}
#endif
