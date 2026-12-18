#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);

u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);

extern s32 D_8010DAB0;
extern s32 D_8010DAA4;
extern s32 D_8010DAA8;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern void *D_8010DAF0;
extern u8 D_8010A0C0[];
extern u8 D_8010A158[];
extern u8 D_80100C0C[];
extern u8 D_80100CDD;
extern u8 D_8010DAF4;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern Unk24 D_80092170[];
extern s16 D_8010D3D2;
extern s32 D_8010D140;
extern s32 D_8005ACA8;
extern s32 D_8008A938;
extern s32 D_8008A940;

/* US 0x800CF904 */
void func_800CF904(void) {
    if (D_8010DAB0 < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        D_8010DAB0 &= 0x7FFFFFFF;
        D_8010DAF0 = D_8010A0C0;
        D_80100CDD = 0;
        D_8010DAF4 = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_80092170[2].unk1E = D_80092170[3].unk1E = 0;
        D_8010D3D2 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_8010D3D2 == 0 && D_8010D140 != 0) {
        D_80100BD1 = func_800D360C(D_80100C0C, 3, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
        if (D_8010DAF4 < 11) {
            D_8010DAF4++;
        }
#else
        if (D_8010DAF4 < 11 && D_8005ACA8 == 0) {
            D_8010DAF4++;
        }
        if (D_80100BD1 != 0) {
            func_800D70C4(3);
        }
#endif
    }
#ifdef VERSION_JP
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D3D2 == 0) {
                func_8001A6DC(1);
                if (D_80100BD2 == 0) {
                    D_8010DAB0 = 0x80000002;
                } else if (D_80100BD2 == 1) {
                    D_8010D3D2 = 1;
                    D_8010DAF0 = D_8010A158;
                    D_80100CDD = 0;
                } else if (D_80100BD2 == 2) {
                    D_8010DAB0 = 0x80000003;
                }
            } else {
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
                D_8010DAA4 = 0x80000001;
                D_8010DAA8 = 0x80000002;
                D_80100BD2 = 1;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D3D2 != 0) {
                func_80014A68(0x10001, 0x30, 0x60000000, 0);
                D_8010DAA4 = 0x80000001;
                D_8010DAA8 = 0x80000002;
                D_80100BD2 = 1;
            } else {
                D_8010D3D2 = 1;
                func_8001A6DC(4);
                D_8010DAF0 = D_8010A158;
                D_80100CDD = 0;
            }
        }
    } else if (D_8008A940 & 0x1000) {
        if (D_8010D140 != 0) {
            func_8001A6DC(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (D_8008A940 & 0x4000) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            func_8001A6DC(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
#else
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            func_8001A6DC(1);
            if (D_80100BD2 == 0) {
                D_8010DAB0 = 0x80000002;
            } else if (D_80100BD2 == 1) {
                D_8010D3D2 = 1;
                D_8010DAF0 = D_8010A158;
                D_80100CDD = 0;
            } else if (D_80100BD2 == 2) {
                D_8010DAB0 = 0x80000003;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            D_8010D3D2 = 1;
            func_8001A6DC(4);
            D_8010DAF0 = D_8010A158;
            D_80100CDD = 0;
        }
    } else if (D_8008A938 & SM_PAD_CLOSE) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3D2 != 0) {
            func_80014A68(0x10001, 0x30, 0x60000000, 0);
            D_8010DAA4 = 0x80000001;
            D_8010DAA8 = 0x80000002;
            D_80100BD2 = 1;
        }
    } else if (D_8008A940 & 0x1000) {
        if (D_8010D140 != 0 && D_8010D3D2 == 0) {
            func_8001A6DC(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        }
    } else if (D_8008A940 & 0x4000) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D3D2 == 0) {
            func_8001A6DC(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
#endif
}
