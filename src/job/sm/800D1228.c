#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800139F8(void);
s32 func_800149F4(s32 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);
void func_8001B034(void);
void func_8001B06C(s32 arg0, s32 arg1, s32 arg2);

void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

/* The field names are the US offsets. The JP offsets are lower: the record
 * at 0x320 (US) is 0x10 shorter on JP, and the fields before it are 0x10
 * lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x791];
    /* 0xAA2 */ u8 unkBC2;
    /* 0xAA3 */ u8 unkBC3;
    /* 0xAA4 */ u8 unkBC4[0x12];
    /* 0xAB6 */ s16 unkBE6;
    /* 0xAB8 */ u8 unkBE8[2];
    /* 0xABA */ u8 unkBEA;
    /* 0xABB */ u8 unkBEB;
    /* 0xABC */ u8 unkBEC[0x58];
    /* 0xB14 */ u16 unkC44;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x8A1];
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3;
    /* 0xBC4 */ u8 unkBC4[0x22];
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[2];
    /* 0xBEA */ u8 unkBEA;
    /* 0xBEB */ u8 unkBEB;
    /* 0xBEC */ u8 unkBEC[0x58];
    /* 0xC44 */ u16 unkC44;
#endif
} Unk84350;

extern s32 D_8010DAB4;
extern s16 D_8008A750[];
extern Unk84350 D_80084350;
extern s16 D_8010D3DC;
extern void *D_8010DAF0;
extern u8 D_801085D8[];
extern u8 D_80108540[];
extern u8 D_80108670[];
extern void *D_80108E08[];
extern u8 D_80109658[];
extern u8 D_80108434[];
extern u8 D_80108244[];
extern u8 D_80108054[];
extern u8 D_80100C2C[][6];
extern u8 D_80100CDD;
extern u8 D_80100BD0;
extern s16 D_80100BDC;
extern Unk24 D_80092170[];
extern s32 D_8010D128[];
extern s32 D_8008A938;
extern s32 D_8010D140;

/* US 0x800D1228 */
void func_800D1228(void) {
    if (D_8010DAB4 < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        D_8010DAB4 &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            func_80014A68(0x10000, 0x30, 0x60000000, 0);
        }
        D_8010D3DC = 0;
        if (D_80084350.unk320 == 0) {
            if (D_80084350.unkBC2 == 0) {
                D_8010DAF0 = D_801085D8;
            } else if (D_80084350.unkBE6 == 0) {
                D_8010DAF0 = D_80108540;
            } else {
                if (D_80084350.unkBE6 < 4) {
                    switch ((D_80084350.unkC44 >> 11) & 1) {
                    case 0:
                        D_8010DAF0 = D_80108670;
                        break;
                    case 1:
                        D_8010DAF0 = D_80108E08[func_800149F4(4)];
                        break;
                    }
                    D_8010D3DC = 1;
                } else {
                    D_8010DAF0 = D_80109658;
                    D_8010D3DC = 1;
                }
                func_800139F8();
                func_8001B06C(0, D_80084350.unkBC3,
                              D_80100C2C[D_80084350.unkBEB][D_80084350.unkBEA]);
                func_8001B034();
            }
        } else {
            if (D_80084350.unkBC2 == 0) {
                D_8010DAF0 = D_80108434;
            } else if (D_80084350.unkBE6 == 0) {
                D_8010DAF0 = D_80108244;
            } else {
                D_8010DAF0 = D_80108054;
            }
        }
        D_80100CDD = 0;
        D_80100BD0 = 0;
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
        if (D_8010D128[6] != 0 || D_8010D128[7] != 0) {
            func_800D6E60();
        }
    }
    if ((D_8008A938 & SM_PAD_CLOSE) && D_8010D140 != 0) {
        func_8001A6DC(3);
        switch (D_8010D3DC) {
        case 0:
            D_8010DAB4 = 0x80000001;
            break;
        case 1:
            D_8010DAB4 = 0x80000003;
            break;
        }
    }
}
