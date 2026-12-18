#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A6DC(s32 arg0);

void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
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

extern s32 D_8010DAAC;
extern s32 D_8010DAA4;
extern s32 D_8010DAA8;
extern s16 D_8008A750[];
extern Unk84350 D_80084350;
extern void *D_8010DAF0;
extern u8 D_80101C8C[];
extern u8 D_80102494[];
extern u8 D_801023FC[];
extern u8 D_801022F0[];
extern u8 D_80102258[];
extern u8 D_801020DC[];
extern u8 D_80101FD0[];
extern u8 D_80100CDD;
extern u8 D_80100BD0;
extern u8 D_80100BD2;
extern s16 D_80100BDC;
extern Unk24 D_80092170[];
extern s32 D_8010D128[];
extern u8 D_80084F12;
extern s32 D_8008A938;
extern s32 D_8010D140;
extern s16 D_80092270;

/* US 0x800CCA68 */
void func_800CCA68(void) {
    if (D_8010DAAC < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        D_8010DAAC &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            func_80014A68(0x10000, 0x30, 0x60000000, 0);
        }
        switch ((D_80084350.unkC44 >> 14) & 1) {
        case 0:
            D_8010DAF0 = D_80101C8C;
            D_80084350.unkC44 |= 0x4000;
            break;
        case 1:
            if (D_80084350.unk320 == 0) {
                if (D_80084350.unkBC2 == 0) {
                    D_8010DAF0 = D_80102494;
                } else if (D_80084350.unkBE6 == 0) {
                    D_8010DAF0 = D_801023FC;
                } else {
                    D_8010DAF0 = D_801022F0;
                }
            } else {
                if (D_80084350.unkBC2 == 0) {
                    D_8010DAF0 = D_80102258;
                } else if (D_80084350.unkBE6 == 0) {
                    D_8010DAF0 = D_801020DC;
                } else {
                    D_8010DAF0 = D_80101FD0;
                }
            }
            break;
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
        if ((D_8010D128[6] != 0 && D_80084F12 == 0) || D_8010D128[7] != 0) {
            func_800D6E60();
        }
    }
    if ((D_8008A938 & SM_PAD_CLOSE) && D_8010D140 != 0 && D_80092270 == 0) {
        if (D_80084F12 != 0) {
#ifdef VERSION_JP
            func_8001A6DC(3);
#endif
            func_80014A68(0x10001, 0x30, 0x60000000, 0);
            D_8010DAA4 = 0x80000001;
            D_8010DAA8 = 0x80000002;
            D_80100BD2 = 0;
        } else {
            func_8001A6DC(3);
            D_8010DAAC = 0x80000001;
        }
    }
}
