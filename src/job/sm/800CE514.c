#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_8001A6DC(s32 arg0);
void func_8001A760(s32 arg0);

void func_800BF980(void);
u8 func_800D39C8(s32 arg0, s32 arg1, s32 arg2);
void func_800D3F18(void);
void func_800D49EC(s32 arg0);
void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8010DAAC;
extern s16 D_8008A756;
extern s16 D_8008A750[];
extern void *D_8010DAF0;
extern u8 D_80103698[];
extern void *D_80104040[];
extern u8 D_80100CDD;
extern s32 D_8010D394;
extern u8 D_80100BD0;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern s16 D_80100BE6;
extern u8 D_8010DAA0;
extern s16 D_8010DAFC;
extern Unk24 D_8010DAF8;
extern Unk24 D_80092170[];
extern s32 D_8010D128[];
extern s32 D_8005ACA8;
extern s32 D_8010D140;
extern u8 D_8009225C;
extern s32 D_8008A938;
extern s32 D_8008A940;

/* US 0x800CE514 */
void func_800CE514(void) {
    s32 ok = 0;
    s32 n;

    if (D_8010DAAC < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        D_8010DAAC &= 0x7FFFFFFF;
        D_8010DAF0 = D_80103698;
        D_80100CDD = 0;
        D_8010D394 = 0;
        D_80100BD0 = 0;
        func_8001A760(8);
        D_80100BD4 = 0;
    }
    if (D_8008A750[3] != 0) {
        return;
    }
    if (D_8008A750[0] == 0) {
        if (D_80100CDD != 0 && D_80092170[7].unk4 == 0 &&
            D_80092170[6].unk14 == 0x80) {
            if (D_8010D128[6] != 0) {
                if (D_8010D394 == 1) {
                    ok = func_800D39C8(D_80100BD8, 0, 2);
                } else {
                    func_800D6E60();
                }
            } else if (D_8010D128[7] != 0) {
                func_800D6E60();
            }
        }
#ifdef VERSION_JP
        if (D_80092170[6].unk14 < 0x80) {
            D_80092170[6].unk15 = D_80092170[6].unk16 = D_80092170[6].unk14 += 8;
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
        } else if (D_80092170[6].unk14 == 0x80) {
#else
        if ((s8)D_80092170[6].unk14 >= 0) {
            if (D_8005ACA8 == 0) {
                D_80092170[6].unk14 += 8;
            }
            D_8010DAA0 = 0;
            D_8010DAFC = -0x154;
            D_80092170[6].unk15 = D_80092170[6].unk16 = D_80092170[6].unk14;
        } else if (D_80092170[6].unk14 == 0x80) {
#endif
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            if (D_80092170[7].unk4 > 0) {
                D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                    func_800D7080(0, D_80100BD0);
            }
            if (D_8010DAF8.unk4 < -0x90) {
                D_8010DAA0++;
                n = D_8010DAA0;
                D_8010DAF8.unk4 = -n * n + n * 28 - 0x154;
            }
            func_800D3F18();
        }
        func_800D49EC(0);
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_8010D140 == 0 || D_8009225C != 0x80) {
        return;
    }
#ifdef VERSION_JP
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D394 != 0) {
            if (ok) {
                if (D_80100BD8 == 0) {
                    D_8010DAAC = 0x80000006;
                } else {
                    D_8010DAAC = 0x80000002;
                    D_80100BE6 = 0;
                }
                func_8001A6DC(1);
                D_80100BD8 = 0;
            }
        } else {
            func_8001A6DC(3);
            D_8010DAF0 = D_80104040[func_800149F4(4)];
            D_80100CDD = 0;
            D_8010D394 = 1;
            func_800BF980();
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D394 == 0) {
            func_8001A6DC(3);
            D_8010DAF0 = D_80104040[func_800149F4(4)];
            D_80100CDD = 0;
            D_8010D394 = 1;
            func_800BF980();
        } else if (ok && D_8010D394 == 1) {
            func_8001A6DC(4);
            D_8010DAAC = 0x80000002;
            D_80100BE6 = 0;
            D_80100BD8 = 0;
        }
#else
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D394 != 0 && ok) {
            if (D_80100BD8 == 0) {
                D_8010DAAC = 0x80000006;
            } else {
                D_8010DAAC = 0x80000002;
                D_80100BE6 = 0;
            }
            func_8001A6DC(1);
            D_80100BD8 = 0;
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D394 != 0 && ok && D_8010D394 == 1) {
            func_8001A6DC(4);
            D_8010DAAC = 0x80000002;
            D_80100BE6 = 0;
            D_80100BD8 = 0;
        }
    } else if (D_8008A938 & SM_PAD_CLOSE) {
        if (D_8010D394 == 0) {
            func_8001A6DC(3);
            D_8010DAF0 = D_80104040[func_800149F4(4)];
            D_80100CDD = 0;
            D_8010D394 = 1;
            func_800BF980();
        }
#endif
    } else if (D_8008A940 & 0x5000) {
        if (ok && D_8010D394 != 0) {
            func_8001A6DC(0);
            D_80100BD8 ^= 1;
        }
    }
}
