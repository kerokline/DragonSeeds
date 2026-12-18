#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);

s16 func_800D7080(s32 arg0, s32 arg1);
void func_800D6E60(void);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

/* The field names are the US offsets. On JP, the fields from unk320 on are
 * 0x10 lower, and those from unkBC2 on are 0x120 or 0x130 lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x791];
    /* 0xAA2 */ u8 unkBC2;
    /* 0xAA3 */ u8 unkBC3[0x13];
    /* 0xAB6 */ s16 unkBE6;
    /* 0xAB8 */ u8 unkBE8[0x5C];
    /* 0xB14 */ u16 unkC44;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x8A1];
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3[0x23];
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[0x5C];
    /* 0xC44 */ u16 unkC44;
#endif
} Unk84350;

extern s32 D_8010DAB0;
extern s16 D_8008A750[];
extern Unk84350 D_80084350;
extern void *D_8010DAF0;
extern u8 D_80109B40[];
extern u8 D_801098E0[];
extern u8 D_8010A028[];
extern u8 D_80109F1C[];
extern u8 D_80109DA0[];
extern u8 D_80109D08[];
extern u8 D_80109C70[];
extern u8 D_80109BD8[];
extern u8 D_80100CDD;
extern u8 D_8010D3D0;
extern u8 D_80100BD0;
extern s16 D_80100BDC;
extern Unk24 D_80092170[];
extern UnkD128 D_8010D128;
extern s32 D_8008A938;
extern s32 D_8010D140;

/* US 0x800CF620 */
void func_800CF620(void) {
    if (D_8010DAB0 < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        D_8010DAB0 &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            func_80014A68(0x10000, 0x30, 0x60000000, 0);
        }
        if ((D_80084350.unkC44 >> 13) & 1) {
            D_8010DAF0 = D_80109B40;
            D_80100CDD = 0;
            D_8010D3D0 = 0;
        } else {
            D_8010DAF0 = D_801098E0;
            D_80100CDD = 0;
            D_8010D3D0 = 1;
            D_80084350.unkC44 |= 0x2000;
        }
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
        if (D_8010D128.unk18 != 0 || D_8010D128.unk1C != 0) {
            func_800D6E60();
        }
        if ((D_8008A938 & SM_PAD_CLOSE) && D_8010D140 != 0) {
            if (D_8010D3D0 == 0) {
                func_8001A6DC(3);
                if (D_80084350.unk320 == 0) {
                    if (D_80084350.unkBC2 == 0) {
                        D_8010DAF0 = D_8010A028;
                    } else if (D_80084350.unkBE6 == 0) {
                        D_8010DAF0 = D_80109F1C;
                    } else {
                        D_8010DAF0 = D_80109DA0;
                    }
                } else if (D_80084350.unkBC2 == 0) {
                    D_8010DAF0 = D_80109D08;
                } else if (D_80084350.unkBE6 == 0) {
                    D_8010DAF0 = D_80109C70;
                } else {
                    D_8010DAF0 = D_80109BD8;
                }
                D_80100CDD = 0;
                D_8010D3D0 = 1;
            } else {
                func_8001A6DC(3);
                D_8010DAB0 = 0x80000001;
            }
        }
    }
}
