#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);

u8 func_800D39C8(s32 arg0, s32 arg1, s32 arg2);
void func_800D5E0C(void);
void func_800D6E60(void);
void func_800D70C4(s32 arg0);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

extern s32 D_8005ACA8;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern u8 D_8008A7D8[][20];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern s16 D_8009E13C[][12];
extern s16 D_8009E2BC[];
extern s16 D_8009E2C0[][10];
extern u8 D_80100BD1;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern u8 D_80100BD9;
extern s32 D_80100BE0;
extern s16 D_80100BE6;
extern s16 D_80100BE8;
extern u8 D_80100CDD;
extern u8 D_80103484[];
extern u8 D_80103600[];
extern u16 D_8010ADF4[];
extern u16 D_8010ADFC[];
extern s16 D_8010AE08[];
extern s32 D_8010D140;
extern s32 D_8010D144;
extern s32 D_8010DAAC;
extern UnkDAE0 D_8010DAE0;
extern void *D_8010DAF0;
extern Unk24 D_8010DB20;
extern s32 D_8010DB44;

/* US 0x800CD6C4 */
void func_800CD6C4(void) {
    s16 i = 0;
    s32 ok = 0;
    s16 x;
    s16 k;
    u8 t;

    if (D_8010DAAC < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        D_8010DAAC &= 0x7FFFFFFF;
        D_8010DAF0 = D_80103484;
        D_80100CDD = 0;
        D_80100BD9 = 0;
        D_80100BE8 = 0;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_80100CDD != 0 && D_8010D140 != 0) {
        if (D_8010DB44 & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 40 - 0x38;
                D_8010DB20.unk4 = D_80100BD9 * 60 - 0x70;
                if (!((D_80100BE8 >> 9) & 1)) {
                    func_80035610(&D_8010DB20, D_8008A7D8[D_800972FC], 1);
                }
            }
        }
        if (D_80100BD1 != 0 && !((D_80100BE8 >> 9) & 1)) {
            func_800D70C4(3);
        }
    }
    x = 0;
    k = (D_80100BE6 >> 8) & 0xF;
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; D_8009E13C[k][i] != 0; i++) {
        func_8001B490(D_8009E13C[k][i], x + 8, 0x50, 0);
        x += 8;
    }
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        func_8001B490(D_8009E2BC[i], i * 8 + 0x6C, 0x50, 0);
    }
    x = 0;
    k = D_80100BE6 & 0xF;
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; D_8009E2C0[k][i] != 0; i++) {
        func_8001B490(D_8009E2C0[k][i], x + 0x88, 0x50, 0);
        x += 8;
    }
    D_8010DAE0.unk0 = 0x40000000;
    for (i = 0; i < 3; i++) {
        if (D_80100BD9 == i) {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = D_80100BE8;
        } else {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
        }
        switch (i) {
        case 0:
            D_8010DAE0.unk4 = -0x98;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x58;
            D_8010DAE0.unkA = 0x10;
            break;
        case 1:
            D_8010DAE0.unk4 = -0x34;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x10;
            D_8010DAE0.unkA = 0x10;
            break;
        case 2:
            D_8010DAE0.unk4 = -0x18;
            D_8010DAE0.unk6 = -0x28;
            D_8010DAE0.unk8 = 0x48;
            D_8010DAE0.unkA = 0x10;
            break;
        }
        func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    }
    if (D_80100CDD != 0 && D_8010D140 != 0 && !((D_80100BE8 >> 9) & 1)) {
        if (D_8005ACA8 == 0) {
            if (!((D_80100BE8 >> 8) & 1)) {
                D_80100BE8 += 0x10;
                if ((D_80100BE8 & 0xFF) == 0xF0) {
                    D_80100BE8 += 0x100;
                }
            } else {
                D_80100BE8 -= 0x10;
                if (!(D_80100BE8 & 0xFF)) {
                    D_80100BE8 &= 0xE00;
                }
            }
        }
    } else {
        D_80100BE8 &= 0xF00;
    }
    func_800D5E0C();
    if (D_80100CDD != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80 && D_8010D140 != 0 &&
        ((D_80100BE8 >> 9) & 1)) {
        ok = func_800D39C8(D_80100BD8, 0, 2);
    }
    if (D_8010DAF0 == D_80103484 && D_8010D144 != 0) {
        func_800D6E60();
    }
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                func_8001A6DC(1);
                D_8010DAF0 = D_80103600;
                D_80100CDD = 0;
                D_80100BE8 |= 0x200;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                func_8001A6DC(1);
                if (D_80100BD8 == 0) {
                    D_80100BE8 |= 0x400;
                } else {
                    D_8010DAAC = 0x80000003;
                }
            }
            if ((D_80100BE8 >> 10) & 1) {
                /* Retail keeps this loop, but nothing reads its result. */
                t = D_80100BE0 & 7;
                while (t >= 2) {
                    t -= 2;
                }
                D_8010DAAC = 0x80000004;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                func_8001A6DC(4);
                D_80100BE6 = 0;
                D_8010DAAC = 0x80000002;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                func_8001A6DC(4);
                D_8010DAAC = 0x80000003;
            }
        }
    } else if (D_8008A940 & 0x1000) {
        if (D_8010D140 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if ((D_80100BE6 >> (8 - D_80100BD9 * 4)) & 0xF) {
                    if (!((D_80100BE8 >> (11 - D_80100BD9)) & 1)) {
                        func_8001A6DC(0);
                        D_80100BE6 -= D_8010ADF4[D_80100BD9];
                    }
                } else if (!((D_80100BE8 >> (11 - D_80100BD9)) & 1)) {
                    func_8001A6DC(0);
                    D_80100BE6 &= D_8010ADFC[D_80100BD9];
                    D_80100BE6 |= D_8010ADFC[D_80100BD9 + 3];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                func_8001A6DC(0);
                D_80100BD8 ^= 1;
            }
        }
    } else if (D_8008A940 & 0x4000) {
        if (D_8010D140 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                if (((D_80100BE6 >> (8 - D_80100BD9 * 4)) & 0xF) !=
                    D_8010AE08[D_80100BD9]) {
                    if (!((D_80100BE8 >> (11 - D_80100BD9)) & 1)) {
                        func_8001A6DC(0);
                        D_80100BE6 += D_8010ADF4[D_80100BD9];
                    }
                } else if (!((D_80100BE8 >> (11 - D_80100BD9)) & 1)) {
                    func_8001A6DC(0);
                    D_80100BE6 &= D_8010ADFC[D_80100BD9];
                }
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                func_8001A6DC(0);
                D_80100BD8 ^= 1;
            }
        }
    } else if (D_8008A940 & 0x8000) {
        if (!((D_80100BE8 >> 9) & 1) && D_8010D140 != 0) {
            func_8001A6DC(0);
            if (D_80100BD9 != 0) {
                D_80100BD9 = 0;
            } else {
                D_80100BD9 = 2;
            }
        }
    } else if (D_8008A940 & 0x2000) {
        if (!((D_80100BE8 >> 9) & 1) && D_8010D140 != 0) {
            func_8001A6DC(0);
            if (D_80100BD9 < 2) {
                D_80100BD9 = 2;
            } else if (D_80100BD9 == 2) {
                D_80100BD9 = 0;
            }
        }
    }
}
