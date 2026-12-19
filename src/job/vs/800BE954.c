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
