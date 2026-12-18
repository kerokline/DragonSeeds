#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

void func_800BF980(void);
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
    /* 0x311 */ u8 unk321[2];
    /* 0x313 */ u8 unk323;
    /* 0x314 */ u8 unk324[0x78E];
    /* 0xAA2 */ u8 unkBC2;
    /* 0xAA3 */ u8 unkBC3[0x13];
    /* 0xAB6 */ s16 unkBE6;
    /* 0xAB8 */ u8 unkBE8[0x5C];
    /* 0xB14 */ u16 unkC44;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
    /* 0x324 */ u8 unk324[0x89E];
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3[0x23];
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[0x5C];
    /* 0xC44 */ u16 unkC44;
#endif
} Unk84350;

extern s32 D_8010DAA8;
extern s16 D_8008A750[];
extern Unk84350 D_80084350;
extern u8 D_80100CDD;
extern void *D_8010DAF0;
extern u8 D_80100ED0[];
extern u8 D_801019B8[];
extern u8 D_801018AC[];
extern u8 D_801017A0[];
extern u8 D_80101B80[];
extern u8 D_80101708[];
extern u8 D_801015FC[];
extern u8 D_801014F0[];
extern Unk24 D_80092170[];
extern UnkD128 D_8010D128;
extern s32 D_8008A938;
extern s32 D_8010D140;
extern u8 D_80100BD1;

/* US 0x800CC11C */
void func_800CC11C(void) {
    if (D_8010DAA8 < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        D_8010DAA8 &= 0x7FFFFFFF;
        switch (D_80084350.unkC44 >> 15) {
        case 0:
            D_8010DAF0 = D_80100ED0;
            break;
        case 1:
            if (D_80084350.unk320 == 0) {
                if (D_80084350.unkBC2 == 0) {
                    D_8010DAF0 = D_801019B8;
                } else if (D_80084350.unkBE6 == 0) {
                    D_8010DAF0 = D_801018AC;
                } else {
                    D_8010DAF0 = D_801017A0;
                }
            } else if (D_80084350.unkBC2 == 0) {
                if (D_80084350.unk323 == 0) {
                    D_8010DAF0 = D_80101B80;
                } else {
                    D_8010DAF0 = D_80101708;
                }
            } else if (D_80084350.unkBE6 == 0) {
                D_8010DAF0 = D_801015FC;
            } else {
                D_8010DAF0 = D_801014F0;
            }
            break;
        }
        D_80100CDD = 0;
    }
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        if (D_80100CDD != 0 && D_80092170[7].unk4 == 0 &&
            D_80092170[6].unk14 == 0x80 &&
            (D_8010D128.unk18 != 0 || D_8010D128.unk1C != 0)) {
            func_800D6E60();
        }
        if ((D_8008A938 & SM_PAD_CLOSE) && D_8010D140 != 0 && D_80100BD1 != 0) {
            func_8001A6DC(3);
            D_8010DAA8 = 0x80000002;
            func_800BF980();
        }
    }
}
