#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_80019130(s32 arg0);
void func_8001ACC4(s32 arg0);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB,
                   s32 argC);
void func_8001B3FC(void);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800BF980(void);

void func_800D6FCC(Unk24 *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

extern Unk24 D_80092170[];
extern Unk24 D_8010DB20;
extern Unk24 D_8010D328;
extern Unk24 D_8010DAF8;
extern Unk24 D_8010DB48;
extern s32 D_8010DAE0;
extern u8 D_8010DAF4;
extern u8 D_8010D322;
extern u8 D_80100BD0;
extern s32 D_8010DB44;
extern u8 D_80100BD1;
extern u8 D_80100BD2;
extern u8 D_8010D323;
extern u8 D_8010D34C;
extern s16 D_8010D2C8[];
extern s16 D_8010D2D0[];
extern u8 D_8008A766[];
extern u8 D_8008A730[];
extern u8 D_8008A728[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_80100BD8;
extern u8 D_800F874D;
extern u8 D_800F874C;
extern s32 D_8010D31C;

/* US 0x800C010C */
void func_800C010C(void) {
    s16 i = 0;
    s16 j;
    s16 k;
    s16 ok = 0;
    s16 v;

    func_800D6FCC(&D_80092170[7], 0x1000000, 0x17, 0, 0, 0x2C0, 0x1F2);
    D_80092170[7].unk8 = 0xB0;
    D_80092170[7].unkA = 0xE0;
    D_80092170[7].unk4 = 0x100;
    D_80092170[7].unk6 = -0x68;
    func_800D6FCC(&D_80092170[8], 0x1000000, 0x19, 0, 0, 0x2C0, 0x1F2);
    D_80092170[8].unk8 = 0x80;
    D_80092170[8].unkA = 0x20;
    D_80092170[8].unk6 = -0x30;
    D_80092170[8].unk4 = 0x100;
    func_800D6FCC(&D_80092170[9], 0x1000000, 0x19, 0, 0x20, 0x2C0, 0x1F2);
    D_80092170[9].unkA = 0x20;
    D_80092170[9].unk8 = 0x80;
    D_80092170[9].unk4 = 0x100;
    D_80092170[9].unk6 = -0x10;
    func_8001AE4C(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
    func_8001AE4C(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
    D_80092170[2].unk1A = 8;
    D_80092170[3].unk1A = 0xC;
    D_80092170[3].unk1E = 0;
    D_80092170[2].unk1E = 0;
    func_800D6FCC(&D_8010DB20, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    D_8010DB20.unk4 = -8;
    D_8010DB20.unk6 = 0x58;
    D_8010DB20.unk8 = 0x10;
    D_8010DB20.unkA = 0x10;
    func_800D6FCC(&D_8010D328, 0x1000000, 0xA, 0, 0, 0x2C0, 0x1F8);
    D_8010D328.unk8 = 0x68;
    D_8010D328.unkA = 0x68;
    D_8010D328.unk4 = 0x128;
    D_8010D328.unk6 = -0x48;
    func_800D6FCC(&D_8010DAF8, 0, 0x1E, 0xB0, 0x38, 0x390, 0x1E5);
    D_8010DAF8.unk4 = -0x168;
    D_8010DAF8.unk8 = 0x50;
    D_8010DAF8.unkA = 0x10;
    D_8010DAF8.unk6 = -0x60;
    func_800D6FCC(&D_8010DB48, 0, 0x1B, 0, 0x70, 0x380, 0x1E9);
    D_8010DB48.unk8 = 0x40;
    D_8010DB48.unkA = 0x18;
    D_8010DB48.unk4 = 0x30;
    D_8010DAE0 = 0x40000000;
    func_8001ACC4(4);
    func_80019130(0);
    D_80092170[8].unk6 = -0x30;
    D_80092170[9].unkA = 0x20;
    D_80092170[7].unk4 = 0x100;
    D_80092170[8].unk4 = 0x100;
    D_80092170[9].unk4 = 0x100;
    D_80092170[9].unk6 = -0x10;
    func_8001B3FC();
    D_8010DAF4 = 0;
    D_8010D322 = 0;
    D_80100BD0 = 0;
    D_8010DB44 = 0;
    D_80100BD1 = 1;
    D_80100BD2 = 0;
    D_8010D323 = 0;
    D_8010D34C = 0;
    for (; i < 3; i++) {
        D_8010D2C8[i] = 0;
        D_8010D2D0[i] = 0;
    }
    if (D_8008A766[0] == 0) {
        for (i = 0; i < 6; i++) {
            if (D_8008A730[i] < 13) {
                D_800F8750[0][D_8010D2C8[0] + 2] = D_8008A730[i];
                D_8010D2C8[0]++;
            } else if (D_8008A730[i] < 26) {
                D_800F8750[1][D_8010D2C8[1] + 2] = D_8008A730[i] - 13;
                D_8010D2C8[1]++;
            } else {
                D_800F8750[2][D_8010D2C8[2] + 2] = D_8008A730[i] - 26;
                D_8010D2C8[2]++;
            }
        }
    } else {
        D_8008A766[0] = 0;
        for (i = 0; i < 3;) {
            v = func_800149F4(0x15);
            if (v < 7) {
                for (j = 0; j < D_8010D2C8[0] + 2; j++) {
                    ok = 0;
                    if (v == D_800F8750[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[0][D_8010D2C8[0] + 2] = v;
                    i++;
                    D_8010D2C8[0]++;
                }
            } else if (v < 14) {
                for (j = 0; j < D_8010D2C8[1] + 2; j++) {
                    ok = 0;
                    if (v - 7 == D_800F8750[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[1][D_8010D2C8[1] + 2] = v - 7;
                    i++;
                    D_8010D2C8[1]++;
                }
            } else {
                for (j = 0; j < D_8010D2C8[2] + 2; j++) {
                    ok = 0;
                    if (v - 14 == D_800F8750[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[2][D_8010D2C8[2] + 2] = v - 14;
                    i++;
                    D_8010D2C8[2]++;
                }
            }
        }
        for (i = 0; i < 3;) {
            v = func_800149F4(0x14);
            if (v < 6) {
                for (j = 0; j < D_8010D2C8[0] + 2; j++) {
                    ok = 0;
                    if (v + 7 == D_800F8750[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[0][D_8010D2C8[0] + 2] = v + 7;
                    i++;
                    D_8010D2C8[0]++;
                }
            } else if (v < 12) {
                for (j = 0; j < D_8010D2C8[1] + 2; j++) {
                    ok = 0;
                    if (v + 1 == D_800F8750[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[1][D_8010D2C8[1] + 2] = v + 1;
                    i++;
                    D_8010D2C8[1]++;
                }
            } else {
                for (j = 0; j < D_8010D2C8[2] + 2; j++) {
                    ok = 0;
                    if (v - 5 == D_800F8750[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8750[2][D_8010D2C8[2] + 2] = v - 5;
                    i++;
                    D_8010D2C8[2]++;
                }
            }
        }
        k = 0;
        for (i = 0; i < 3; i++) {
            for (j = 2; j < D_8010D2C8[i] + 2; j++) {
                D_8008A730[k] = D_800F8750[i][j] + i * 13;
                k++;
            }
        }
    }
    if (D_8008A766[1] < 2) {
        for (i = 0; i < 7; i++) {
            if (D_8008A728[i] < 8) {
                D_800F8768[0][D_8010D2D0[0] + 1] = D_8008A728[i];
                D_8010D2D0[0]++;
            } else if (D_8008A728[i] < 18) {
                D_800F8768[1][D_8010D2D0[1] + 1] = D_8008A728[i] - 8;
                D_8010D2D0[1]++;
            } else {
                D_800F8768[2][D_8010D2D0[2] + 1] = D_8008A728[i] - 18;
                D_8010D2D0[2]++;
            }
        }
    } else {
        D_8008A766[1] = 0;
        for (i = 0; i < 7;) {
            v = func_800149F4(0x1E);
            if (v < 8) {
                for (j = 0; j < D_8010D2D0[0] + 1; j++) {
                    ok = 0;
                    if (v == D_800F8768[0][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8768[0][D_8010D2D0[0] + 1] = v;
                    i++;
                    D_8010D2D0[0]++;
                }
            } else if (v < 18) {
                for (j = 0; j < D_8010D2D0[1] + 1; j++) {
                    ok = 0;
                    if (v - 8 == D_800F8768[1][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8768[1][D_8010D2D0[1] + 1] = v - 8;
                    i++;
                    D_8010D2D0[1]++;
                }
            } else {
                for (j = 0; j < D_8010D2D0[2] + 1; j++) {
                    ok = 0;
                    if (v - 18 == D_800F8768[2][j]) break;
                    ok = 1;
                }
                if (ok) {
                    D_800F8768[2][D_8010D2D0[2] + 1] = v - 18;
                    i++;
                    D_8010D2D0[2]++;
                }
            }
        }
        k = 0;
        for (i = 0; i < 3; i++) {
            for (j = 1; j < D_8010D2D0[i] + 1; j++) {
                if (i == 2) {
#ifdef VERSION_JP
                    /* JP indexes the row with i, not with the constant 2. */
                    D_8008A728[k] = D_800F8768[i][j] + 18;
#else
                    D_8008A728[k] = D_800F8768[2][j] + 18;
#endif
                } else {
                    D_8008A728[k] = D_800F8768[i][j] + i * 8;
                }
                k++;
            }
        }
    }
    func_800BF980();
    D_80100BD8 = 0;
    D_800F874D = 0;
    D_800F874C = 0;
    D_8010D31C = 0x80000001;
    func_80014A68(0x10000, 0x20, 0x50000000, 0);
}
