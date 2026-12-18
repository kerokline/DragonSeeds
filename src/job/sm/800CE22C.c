#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_80018CC4(s32 arg0);
void func_80018E8C(void);
void func_8001A6DC(s32 arg0);
void func_8001A938(void);

void func_800D49EC(s32 arg0);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8010DAAC;
extern s16 D_8008A750[];
extern u8 D_80100BD0;
extern u8 D_80100BDA;
extern u8 D_8010D38F;
extern u16 D_8010D390;
extern u16 D_80100BE6;
extern u8 D_8009225C;
extern s32 D_800937C0;
extern s32 D_8005ACA8;
extern Unk24 D_80092170[];

/* US steps the counters only when D_8005ACA8 is 0. JP always steps them. */
#ifdef VERSION_JP
#define STEP_ON 1
#else
#define STEP_ON (D_8005ACA8 == 0)
#endif

/* US 0x800CE22C */
void func_800CE22C(void) {
    u32 v;
    s16 t;

    if (D_8010DAAC < 0 && D_8008A750[3] == 0) {
        D_8010DAAC &= 0x7FFFFFFF;
        D_80100BD0 = 0;
        D_80100BDA = 0;
        func_8001A938();
        D_8010D38F = 0;
        D_8010D390 = D_80100BE6;
        v = (D_80100BE6 >> 4) & 0xF0;
        D_80100BE6 = (D_80100BE6 & 0xF) | v;
        if (func_800149F4(4) > 0) {
            t = (s16)(D_80100BE6 - 2) + func_800149F4(5);
            D_80100BE6 = t;
            if (t < 0) {
                D_80100BE6 = t + 0x100;
            } else if (t >= 0x100) {
                D_80100BE6 = t - 0x100;
            }
        }
    }
    func_80018E8C();
    if (D_8009225C == 0x10) {
        if (D_8010D38F <= 60) {
            if (D_8010D38F == 60) {
                func_8001A938();
                func_80018CC4(((D_8010D390 & 0xF00) << 8) | 2);
            }
            if (STEP_ON) {
                D_8010D38F++;
            }
        } else if (D_800937C0 == 1) {
            if (D_8010D38F < 90) {
                if (D_8010D38F == 61) {
                    func_8001A938();
                    func_8001A6DC(((u8)D_8010D390 >> 4) + 20);
                }
                if (STEP_ON) {
                    D_8010D38F++;
                }
            } else if (D_8010D38F == 90) {
                func_8001A938();
                func_80018CC4(((D_8010D390 & 0xF) << 16) | 3);
                if (STEP_ON) {
                    D_8010D38F++;
                }
            } else if (D_8010D38F == 91) {
                func_8001A938();
                if (STEP_ON) {
                    D_8010D38F++;
                }
            }
        }
    }
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        if (D_80092170[6].unk14 == 0x10) {
            func_800D49EC(1);
        }
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        if (D_80092170[7].unk4 < 0x100) {
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(1, D_80100BD0);
        } else if (D_80092170[7].unk4 == 0x100 && D_80092170[6].unk14 > 0x10) {
            if (STEP_ON) {
                D_80092170[6].unk14 -= 8;
            }
            D_80092170[6].unk15 = D_80092170[6].unk16 = D_80092170[6].unk14;
            if (D_80092170[6].unk14 == 0x10) {
                func_8001A6DC(5);
                func_8001A6DC(6);
            }
        }
    }
}
