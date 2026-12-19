#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

void func_800C4228(s32 arg0);
void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x11];
    /* 0x239 */ u8 unk239[0x64];
    /* 0x29D */ u8 unk29D[0xF2];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

extern s32 D_8010D31C;
extern u8 D_800F874D;
extern Unk84350 D_80084350;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];
extern u8 D_8010D34C;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern void *D_8010DAF0;
extern u8 D_800FA2E0[];
extern u8 D_800FA3EC[];
extern u8 D_80100CDD;
extern s16 D_8010DAE4;
extern u8 D_80100BD0;
extern Unk24 D_80092170[];
extern s16 D_80092270;
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern s32 D_8008A938;

/* US 0x800C37BC */
void func_800C37BC(void) {
    s32 idx;

    if (D_8010D31C < 0) {
        D_8010D31C &= 0x7FFFFFFF;
        switch ((D_800F874D >> 1) & 1) {
        case 0:
            switch (D_800F874D & 1) {
            case 0:
                if (D_80084350.unk239[(D_8009E0DC[D_8010D34C] +
                                       D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2] >= 200) {
                    D_8010DAF0 = D_800FA3EC;
                    D_80084350.unk224 +=
                        D_800F7EDC[idx = (D_8009E0DC[D_8010D34C] +
                                          D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2][0];
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
                    }
                    func_8001A6DC(9);
                } else {
                    D_80084350.unk239[(D_8009E0DC[D_8010D34C] +
                                       D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2]++;
                    D_8010DAF0 = D_800FA2E0;
                }
                break;
            case 1:
                if (D_80084350.unk29D[(D_8009E0E0[D_8010D34C] +
                                       D_800F8768[D_8010D34C][D_8010D323] - 5) * 2] >= 200) {
                    D_8010DAF0 = D_800FA3EC;
                    D_80084350.unk224 +=
                        D_800F8398[idx = (D_8009E0E0[D_8010D34C] +
                                          D_800F8768[D_8010D34C][D_8010D323] - 5) * 2][0];
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
                    }
                    func_8001A6DC(9);
                } else {
                    D_80084350.unk29D[(D_8009E0E0[D_8010D34C] +
                                       D_800F8768[D_8010D34C][D_8010D323] - 5) * 2]++;
                    D_8010DAF0 = D_800FA2E0;
                }
                break;
            }
            break;
        case 1:
            switch (D_800F874D & 1) {
            case 0:
                D_80084350.unk239[D_80084350.unk38F]++;
                D_8010DAF0 = D_800FA2E0;
                D_80084350.unk38F = (D_8009E0DC[D_8010D34C] +
                                     D_800F8750[D_8010D34C][D_8010D323] - 0x2C) * 2;
                break;
            case 1:
                D_80084350.unk29D[D_80084350.unk395]++;
                D_8010DAF0 = D_800FA2E0;
                D_80084350.unk395 = (D_8009E0E0[D_8010D34C] +
                                     D_800F8768[D_8010D34C][D_8010D323] - 5) * 2;
                break;
            }
            break;
        }
        D_80100CDD = 0;
    }
    if (D_8010DAE4 < 0x128 && D_8010D322 < 16) {
        D_8010D322++;
        func_800C4228(1);
    } else if (D_80092170[7].unk4 > 0) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
        D_80100CDD = 0;
    }
    if (D_80100CDD != 0 && D_80092270 == 0 && (D_8010D128[6] != 0 || D_8010D128[7] != 0)) {
        func_800D6E60();
    }
    if (D_8010D140 != 0 && D_80092270 == 0 && (D_8008A938 & 0x80)) {
        func_8001A6DC(3);
        D_8010D31C = 0x80000002;
    }
}
