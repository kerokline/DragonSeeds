#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

void func_800BF980(void);
u8 func_800D39C8(s32 arg0, s32 arg1, s32 arg2);
void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8010DAA8;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern u8 D_80100CDD;
extern u8 D_80100BD0;
extern u8 D_80100BD1;
extern u8 D_80100BD8;
extern s32 D_80100BD4;
extern s16 D_80100BDC;
extern u16 D_80084F94;
extern u8 D_8010D388[];
extern void *D_801014E8[];
extern void *D_8010DAF0;
extern Unk24 D_80092170[];
extern s32 D_8010D128[];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s32 D_8010D140;

/* US 0x800CBDB8 */
void func_800CBDB8(void) {
    s32 ok = 0;
    u32 t;

    if (D_8010DAA8 < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        D_8010DAA8 &= 0x7FFFFFFF;
        D_80100CDD = 0;
        D_80100BD0 = 0;
        D_80100BD4 = 0;
        t = D_80084F94 >> 15;
        D_8010D388[2] = t;
        D_8010DAF0 = D_801014E8[t];
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_80100BD0 < 16) {
        D_80100BD0++;
    }
    if (D_80092170[7].unk4 > 0 && D_80092170[6].unk14 == 0x80 &&
        D_80100BDC == 0x240) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
    if (D_80100CDD != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80) {
        if (D_8010D128[6] != 0) {
            if (!(D_80084F94 >> 15)) {
                ok = func_800D39C8(D_80100BD8, 0, 2);
            } else {
                func_800D6E60();
            }
        } else if (D_8010D128[7] != 0) {
            func_800D6E60();
        }
    }
#ifdef VERSION_JP
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    D_8010DAA8 = D_80100BD8 + 0x80000001;
                    func_8001A6DC(1);
                    D_80100BD8 = 0;
                    func_800BF980();
                }
            } else {
                func_8001A6DC(3);
                D_8010DAA8 = 0x80000001;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (D_8010D388[2] == 0) {
                if (ok) {
                    func_8001A6DC(4);
                    D_8010DAA8 = 0x80000002;
                    func_800BF980();
                }
            } else {
                func_8001A6DC(3);
                D_8010DAA8 = 0x80000001;
            }
        }
#else
    if (D_8008A938 & 0x40) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D388[2] == 0 && ok) {
            D_8010DAA8 = D_80100BD8 + 0x80000001;
            func_8001A6DC(1);
            D_80100BD8 = 0;
            func_800BF980();
        }
    } else if (D_8008A938 & 0x10) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D388[2] == 0 && ok) {
            func_8001A6DC(4);
            D_8010DAA8 = 0x80000002;
            func_800BF980();
        }
    } else if (D_8008A938 & 0x80) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && D_8010D388[2] != 0) {
            func_8001A6DC(3);
            D_8010DAA8 = 0x80000001;
        }
#endif
    } else if (D_8008A940 & 0x5000) {
        if (D_8010D388[2] == 0 && ok && D_8010D140 != 0) {
            func_8001A6DC(0);
            D_80100BD8 ^= 1;
        }
    }
}
