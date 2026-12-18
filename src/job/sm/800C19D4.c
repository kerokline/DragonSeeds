#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D6E60(void);
void func_800D70C4(s32 arg0);

extern s32 D_8010D31C;
extern void *D_8010DAF0;
extern u8 D_800FA604[];
extern u8 D_800F89C4[];
extern void *D_800FAFD0[];
extern u8 D_80100CDD;
extern u8 D_8010D29A;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern u8 D_8010DAF4;
extern s16 D_80092270;
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern s32 D_8005ACA8;
extern s32 D_8008A938;
extern s32 D_8008A940;

/* US 0x800C19D4 */
void func_800C19D4(void) {
    if (D_8010D31C < 0) {
        D_8010D31C &= 0x7FFFFFFF;
        D_8010DAF0 = D_800FA604;
        D_80100CDD = 0;
        D_8010D29A = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_8010DAF4 = 0;
    }
    if (D_80100CDD != 0 && D_80092270 == 0 &&
        (D_8010D128[6] != 0 || D_8010D128[7] != 0) && D_8010D29A != 0) {
        func_800D6E60();
    }
#ifdef VERSION_JP
    D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
    if (D_8010DAF4 < 12) {
        D_8010DAF4++;
    }
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D29A == 0) {
                if (D_80092270 == 0) {
                    func_8001A6DC(1);
                    D_80100CDD = 0;
                    D_8010D29A = 1;
                    D_8010DAF0 = D_800FAFD0[D_80100BD2];
                }
            } else {
                func_8001A6DC(3);
                D_80100BD2 = 2;
                D_8010D31C = 0x80000002;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D29A == 0) {
                func_8001A6DC(4);
            } else {
                func_8001A6DC(3);
                D_80100BD2 = 2;
            }
            D_8010D31C = 0x80000002;
        }
    } else if (D_8008A940 & 0x5000) {
        if (D_8010D140 != 0 && D_8010D29A == 0) {
            func_8001A6DC(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
#else
    if (D_8010D140 != 0 || D_8010DAF0 != D_800FA604) {
        D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
        if (D_8010DAF4 < 12 && D_8005ACA8 == 0) {
            D_8010DAF4++;
        }
    }
    if (D_80100BD1 != 0 && D_8010DAF0 == D_800FA604 && D_8010D140 != 0) {
        func_800D70C4(3);
    }
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_80100CDD != 0 &&
            D_8010D29A == 0 && D_80092270 == 0) {
            func_8001A6DC(1);
            D_8010D29A = 1;
            D_80100CDD = 0;
            D_8010DAF0 = D_800FAFD0[D_80100BD2];
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_80100CDD != 0 &&
            D_8010D29A == 0) {
            func_8001A6DC(4);
            D_8010D31C = 0x80000002;
        }
    } else if (D_8008A938 & SM_PAD_CLOSE) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D29A != 0 &&
            D_80100CDD != 0) {
            func_8001A6DC(3);
            D_80100BD2 = 2;
            D_8010D31C = 0x80000002;
        }
    } else if (D_8008A940 & 0x5000) {
        if (D_8010D140 != 0 && D_8010D29A == 0 && D_80100CDD != 0) {
            func_8001A6DC(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
#endif
}
