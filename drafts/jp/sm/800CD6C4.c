/* JP 0x800CAE80 (US 0x800CD6C4): about 30 ideas, 3 diffs left. First difference at JP 0x800CB4FC: retail adds (i % 2) * 16 and i * 64 into v0 (tied to the i % 2 term, i * 64 computed first) and stores unk4 at once; ours puts the sum in a1 and stores it after unk8. Everything else matches. Twin checked by its writes to D_8010DAAC, D_80100BE8, D_80100BE6, D_80100BD9 and its calls to func_800D39C8 and func_800D5E0C. JP-only names used here: D_8009C878_jp, D_8009C924_jp, D_800F9EE0_jp, D_800F6094_jp, D_800F9F62_jp. Round 7: seven more orders of the unk4 sum, none better. */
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
void func_800BF980(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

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

extern s32 gPadPaused;
extern s16 D_8008A750[];
extern s16 D_8008A756;
extern u8 D_8008A7D8[][20];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern s16 D_8009E13C[][5];
extern s16 D_8009C878_jp[];
extern s16 D_8009C924_jp[];
extern s16 D_800F9EE0_jp[][13];
extern u8 D_800F6094_jp[];
extern u8 D_800F9F62_jp;
extern s16 D_8009E2BC[];
extern s16 D_8009E2C0[][5];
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
extern s32 gDlgTextDone;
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
    Unk24 spr;

    if (D_8010DAAC < 0) {
        if (D_8008A756 != 0) {
            return;
        }
        D_8010DAAC &= 0x7FFFFFFF;
        D_8010DAF0 = D_80103484;
        D_80100CDD = 0;
        D_80100BD9 = 0;
        D_80100BE8 = 0;
        D_800F9F62_jp = 1;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_80100CDD != 0 && gDlgTextDone != 0) {
        if (D_8010DB44 & 8) {
            D_8010DB20.unk8 = 8;
            D_8010DB20.unkA = 8;
            D_8010DB20.unkE = 0xD8;
            for (; i < 2; i++) {
                D_8010DB20.unkF = i * 8 - 0x70;
                D_8010DB20.unk6 = i * 40 - 0x38;
                D_8010DB20.unk4 = D_80100BD9 * 64 - 0x74;
                if (!((D_80100BE8 >> 9) & 1)) {
                    func_80035610(&D_8010DB20, D_8008A7D8[D_800972FC], 1);
                }
            }
        }
    }
    if (!((D_80100BE8 >> 9) & 1)) {
        func_8001B834(0, 0xFF, 0xD7, 0, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 2; i++) {
            for (x = 0; x < 12; x++) {
                func_8001B490(D_800F9EE0_jp[i][x], x * 12 + 8, i * 16 + 0x88, 0);
            }
        }
        func_800D6FCC(&spr, 0, 0x1C, 0xF0, 0xB0, 0x380, 0x1E4);
        spr.unkA = spr.unk8 = 0x10;
        spr.unk4 = -0x68;
        spr.unk6 = 0x20;
        func_80035610(&spr, D_8008A7D8[D_800972FC], 1);
    }
    x = 0;
    k = (D_80100BE6 >> 8) & 0xF;
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; D_8009E13C[k][i] != 0; i++) {
        if (k == 15) {
            func_8001B490(D_8009E13C[k][i], x + 0x10, 0x50, 0);
            x += 0x10;
        } else if (k == 0 || k == 4 || k == 6 || k == 9 || k == 10 || k == 11 || k == 12) {
            func_8001B490(D_8009E13C[k][i], 0x28, 0x50, 0);
        } else {
            func_8001B490(D_8009E13C[k][i], x + 0x18, 0x50, 0);
            x += 0x20;
        }
    }
    k = (D_80100BE6 >> 4) & 0xF;
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    func_8001B490(D_8009C878_jp[k], 0x68, 0x50, 0);
    x = 0;
    k = D_80100BE6 & 0xF;
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; D_8009E2C0[k][i] != 0; i++) {
        if (k == 8 || k == 9) {
            func_8001B490(D_8009E2C0[k][i], 0xA8, 0x50, 0);
        } else if (k == 0 || k == 2 || k == 3 || k == 5 || k == 7 || k == 10 || k == 12) {
            func_8001B490(D_8009E2C0[k][i], x + 0x98, 0x50, 0);
            x += 0x20;
        } else {
            func_8001B490(D_8009E2C0[k][i], x + 0x94, 0x50, 0);
            x += 0x14;
        }
    }
    D_8010DAE0.unk0 = 0x40000000;
    for (i = 0; i < 3; i++) {
        if (D_80100BD9 == i) {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = D_80100BE8;
        } else {
            D_8010DAE0.unkC = D_8010DAE0.unkD = D_8010DAE0.unkE = 0;
        }
        D_8010DAE0.unk4 = i * 64 - 0x90 + (s16)(i % 2) * 16;
        D_8010DAE0.unk6 = -0x28;
        D_8010DAE0.unk8 = 0x40 - (s16)(i % 2) * 32;
        D_8010DAE0.unkA = 0x10;
        func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 0);
    }
    if (D_80100CDD != 0 && gDlgTextDone != 0 && !((D_80100BE8 >> 9) & 1)) {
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
    } else {
        D_80100BE8 &= 0xF00;
    }
    func_800D5E0C();
    if (D_80100CDD != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80 && gDlgTextDone != 0 &&
        ((D_80100BE8 >> 9) & 1)) {
        ok = func_800D39C8(D_80100BD8, 0, 2);
    }
    if (D_8008A938 & SM_PAD_OK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
            if (!((D_80100BE8 >> 9) & 1)) {
                D_800F9F62_jp = 1;
                for (i = 0; i < 0x16D; i++) {
                    if (D_80100BE6 == D_8009C924_jp[i]) {
                        func_800BF980();
                        D_80100BE8 = 0;
                        D_80100BD9 = 0;
                        D_800F9F62_jp = 0;
                        break;
                    }
                }
                switch (D_800F9F62_jp) {
                case 0:
                    func_8001A6DC(4);
                    D_8010DAF0 = D_80103600;
                    break;
                case 1:
                    func_8001A6DC(1);
                    D_80100BE8 |= 0x200;
                    D_8010DAF0 = D_800F6094_jp;
                    break;
                }
                D_80100CDD = 0;
            } else if (!((D_80100BE8 >> 10) & 1) && ok) {
                func_8001A6DC(1);
                if (D_80100BD8 == 0) {
                    D_80100BE8 |= 0x400;
                } else {
                    D_8010DAAC = 0x80000003;
                }
            }
            if ((D_80100BE8 >> 10) & 1) {
                t = D_80100BE0 & 7;
                while (t >= 2) {
                    t -= 2;
                }
                D_8010DAAC = 0x80000004;
            }
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && D_80100BD1 != 0) {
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
        if (gDlgTextDone != 0) {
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
        if (gDlgTextDone != 0) {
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
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            func_8001A6DC(0);
            if (D_80100BD9 != 0) {
                D_80100BD9--;
            } else {
                D_80100BD9 = 2;
            }
        }
    } else if (D_8008A940 & 0x2000) {
        if (!((D_80100BE8 >> 9) & 1) && gDlgTextDone != 0) {
            func_8001A6DC(0);
            if (D_80100BD9 < 2) {
                D_80100BD9++;
            } else if (D_80100BD9 == 2) {
                D_80100BD9 = 0;
            }
        }
    }
}
