#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001ACC4(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_800C5A7C(void *arg0);
void func_800C5CC8(s32 arg0);
void func_800C6288(void);

extern s32 D_8005ACA8;
extern s16 D_8008A756;
extern s32 gPadPressed;
extern u8 D_800F8926;
extern u8 D_800F8928[];
extern u8 D_800F8958[];
extern u8 D_8010D2C4;
extern u8 D_8010D2C5;
extern s16 D_8010D320;

/* US 0x800C566C */
s32 func_800C566C(s32 arg0) {
    /* A copy of arg0. It puts arg0 in s1 and done in s2, as in retail. */
    s32 a = arg0;
    s32 done = 0;

#ifdef VERSION_JP
    /* JP has no skip request (D_8010D2C5), no D_8005ACA8 tests, and the
     * text runs to 0x90, not 0xD0. */
    switch (D_800F8926) {
    case 0:
        func_8001ACC4(0);
        func_8001AD7C(5, 0x240, 0x100, 0x2C0, 0x1F8);
        func_800C6288();
        D_8010D320 = 0x100;
        D_8010D2C4 = 0;
        if (a != 0) {
            func_800C5CC8(D_8010D2C4);
            func_8001ACC4(1);
            D_800F8926 = 4;
        } else {
            func_8001AD7C(2, 0x280, 0, 0x3A0, 0x1E0);
            func_8001AD7C(3, 0x2C0, 0, 0x3A0, 0x1E0);
            func_8001AD7C(4, 0x300, 0, 0x3A0, 0x1E0);
            D_800F8926++;
        }
        break;
    case 1:
        if (D_8008A756 == 0 && func_800C5A7C(D_800F8928) != 0) {
            func_80014A68(0x10001, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        break;
    case 2:
        if (D_8008A756 == 0) {
            func_8001ACC4(1);
            func_800C6288();
            func_80014A68(0x10000, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        break;
    case 3:
        if (D_8008A756 == 0 && func_800C5A7C(D_800F8958) != 0) {
            D_800F8926++;
        }
        break;
    case 4:
        if (D_8010D320 > 0) {
            D_8010D320 -= 0x10;
        } else if (D_8010D2C4 < 0x90) {
            D_8010D2C4++;
        } else if (gPadPressed & SM_PAD_OK) {
            func_80014A68(0x10001, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        func_800C5CC8(D_8010D2C4);
        break;
    case 5:
        func_800C5CC8(D_8010D2C4);
        if (D_8008A756 == 0) {
            done = 1;
        }
        break;
    }
    return done;
#else
    switch (D_800F8926) {
    case 0:
        func_8001ACC4(0);
        func_8001AD7C(5, 0x240, 0x100, 0x2C0, 0x1F8);
        func_800C6288();
        D_8010D320 = 0x100;
        D_8010D2C4 = 0;
        if (a != 0 || D_8010D2C5 == 1) {
            func_80014A68(0x10000, 0x20, 0x50000000, 0);
            func_800C5CC8(D_8010D2C4);
            func_8001ACC4(1);
            D_800F8926 = 4;
        } else {
            func_8001AD7C(2, 0x280, 0, 0x3A0, 0x1E0);
            func_8001AD7C(3, 0x2C0, 0, 0x3A0, 0x1E0);
            func_8001AD7C(4, 0x300, 0, 0x3A0, 0x1E0);
            D_800F8926++;
        }
        D_8010D2C5 = 0;
        break;
    case 1:
        if (D_8008A756 == 0 && func_800C5A7C(D_800F8928) != 0) {
            func_80014A68(0x10001, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        break;
    case 2:
        if (D_8008A756 == 0) {
            func_8001ACC4(1);
            func_800C6288();
            func_80014A68(0x10000, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        break;
    case 3:
        if (D_8008A756 == 0 && func_800C5A7C(D_800F8958) != 0) {
            D_800F8926++;
        }
        break;
    case 4:
        if (D_8010D320 > 0 && D_8005ACA8 == 0) {
            D_8010D320 -= 0x10;
        } else if (D_8010D2C4 < 0xD0 && D_8005ACA8 == 0) {
            D_8010D2C4++;
            if (gPadPressed & 0x40) {
                D_8010D2C4 = 0xD0;
            }
        } else if (gPadPressed & 0x40) {
            func_80014A68(0x10001, 0x20, 0x50000000, 0);
            D_800F8926++;
        }
        func_800C5CC8(D_8010D2C4);
        break;
    case 5:
        func_800C5CC8(D_8010D2C4);
        if (D_8008A756 == 0) {
            done = 1;
        }
        break;
    }
    if ((gPadPressed & 0x40) && D_800F8926 < 4) {
        func_80014A68(0x10001, 0x20, 0x50000000, 0);
        D_8010D2C5 = 1;
    } else if (gPadPressed & 0x800) {
        func_80014A68(0x10001, 0x20, 0x50000000, 0);
        if (D_800F8926 == 4) {
            D_800F8926 = 5;
        } else {
            D_8010D2C5 = 2;
            D_800F8926 = 10;
        }
    }
    if (D_8010D2C5 == 1 && D_8008A756 == 0) {
        D_800F8926 = 0;
        return done;
    }
    if (D_8010D2C5 == 2 && D_8008A756 == 0) {
        done = 1;
    }
    return done;
#endif
}
