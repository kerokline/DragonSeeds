#include "common.h"

void func_8001A938();
void func_80014E48(s32 arg0);
void func_8001BF7C(s32 arg0, s32 arg1, s32 arg2);
void func_80019060();

extern s32 D_800F0518;
extern s32 D_800EDC00;
extern s16 D_80084342;
extern s32 D_800FBA08;
extern s32 D_8008D65C;
extern s32 D_80093874;

#ifdef VERSION_JP
extern u8 D_80095D28_jp[];
extern s32 D_800EB690_jp[];

/* JP 0x800BCB08 (US 0x800BE954). The JP body is mostly different: JP
   copies four bytes of D_80095D28_jp into D_800EB690_jp, sets flags of
   D_800EDC00 from them, and has no early return. D_80093874 = 0 is in
   both branches: one store after them gives a new `lui`. */
void func_800BE954(void) {
    s32 flag = 1;
    s32 mode = 3;
    u32 a;

    if (D_80084342 == 2) {
        mode = 4;
    }
    if (D_800F0518 < 0) {
        flag = 0x80000001;
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDC00 &= ~1;
        D_800EDC00 &= ~2;
        func_8001A938();
    }
    func_8001BF7C(flag, mode, 0);
    a = D_80095D28_jp[0];
    D_800EB690_jp[0] = a & 1;
    D_800EB690_jp[1] = (a >> 4) & 1;
    D_800EB690_jp[2] = D_80095D28_jp[1];
    D_800EB690_jp[3] = D_80095D28_jp[2];
    D_800EB690_jp[4] = D_80095D28_jp[3];
    D_800EDC00 &= 0xFF7FDF87;
    if (D_800EB690_jp[0] == 1) {
        D_800EDC00 |= 0x20;
    }
    if (D_800EB690_jp[1] == 1) {
        D_800EDC00 |= 0x40;
    }
    if (D_800EB690_jp[3] > 0) {
        D_800EDC00 |= 8;
    }
    if (D_800EB690_jp[3] > 1) {
        D_800EDC00 |= 0x10;
    }
    if (D_800EB690_jp[3] > 2) {
        D_800EDC00 |= 0x2000;
    }
    if (D_800EB690_jp[4] == 1) {
        D_800EDC00 |= 0x800000;
    }
    if (D_80093874 != 0) {
        D_800EDC00 |= 3;
        if (D_80093874 != 4) {
            func_80019060();
        }
        if (D_80093874 == 1 || D_80093874 == 4) {
            D_800F0518 = 3;
            D_80093874 = 0;
        } else {
            D_800F0518 = 0x80000006;
            D_800EDC00 &= ~0x4000;
            if (D_80093874 == 3) {
                D_800EDC00 |= 0x4000;
            }
            D_80093874 = 0;
        }
    }
}
#else
/* US 0x800BE954. Retail keeps the store of t, and a plain store is deleted
   as dead (the next store goes to the same address). The volatile store
   keeps it. */
void func_800BE954(void) {
    s32 flag = 1;
    s32 t;

    if (D_800F0518 < 0) {
        flag = 0x80000001;
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDC00 &= ~1;
        D_800EDC00 &= ~2;
        if (D_80084342 != 0) {
            func_8001A938();
        }
    }
    if (D_80084342 == 0) {
        func_80014E48(0);
        D_800FBA08 = 3;
        D_800F0518 = 0x80000008;
        return;
    }
    func_8001BF7C(flag, D_8008D65C, 0);
    if (D_80093874 == 1) {
        D_800F0518 = 3;
        D_80093874 = 0;
        D_800EDC00 |= 3;
        func_80019060();
    } else if (D_80093874 > 0) {
        if (D_80093874 < 4) {
            D_800F0518 = 0x80000006;
            t = D_800EDC00 | 3;
            *(volatile s32 *)&D_800EDC00 = t;
            D_800EDC00 = t & ~0x4000;
            if (D_80093874 == 3) {
                D_800EDC00 |= 0x4000;
            }
            D_80093874 = 0;
        }
    }
}
#endif
